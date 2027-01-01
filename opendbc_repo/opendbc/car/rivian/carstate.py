import copy
from opendbc.can import CANParser
from opendbc.car import Bus, structs
from opendbc.car.interfaces import CarStateBase, V_CRUISE_MAX
from opendbc.car.rivian.torque_rt import refused_torque_parser
from opendbc.car.rivian.values import DBC, GEAR_MAP, RivianFlags
from opendbc.car.common.conversions import Conversions as CV
from opendbc.sunnypilot.car.rivian.carstate_ext import CarStateExt
from opendbc.sunnypilot.car.rivian.speed_limit import CameraSpeedLimit

GearShifter = structs.CarState.GearShifter

# EPAS torque-overlay fault (ToiFlt) held this long while the angle channel is not steering: the EPAS is ignoring our
# torque requests. Debounced so a single-frame glitch does not drop lateral, and so a latch the controller clears
# (within a few frames) does not flash the warning.
TOI_FAULT_FRAMES = 30  # 0.3 s at 100 Hz


class CarState(CarStateBase, CarStateExt):
  def __init__(self, CP, CP_SP):
    CarStateBase.__init__(self, CP, CP_SP)
    CarStateExt.__init__(self, CP, CP_SP)
    self.last_speed = V_CRUISE_MAX

    self.acm_lka_hba_cmd: dict | None = None
    self.sccm_wheel_touch: dict | None = None
    self.vdm_adas_status: list[dict] | None = None
    self.hands_on_level = 0
    self.eac_status = 0
    self.eac_error_code = 0
    self.toi_fault_frames = 0
    # not 0 while the ACM is not ready to take ACC (e.g. the first ~60 s after the truck wakes), see carcontroller
    self.acm_fault_supervisor_state = 0
    # EPAS torque-overlay fault as reported this frame; the controller releases the TOI request to clear it
    self.toi_fault = False
    # the panda refused a torque frame this update (its echo comes back on bus 192)
    self.torque_tx_refused = False
    # EPAS taking torque (ToiActive); the controller releases the TOI request when it stops without a ToiFlt
    self.toi_active = False
    # set by the controller: the EPAS has been ignoring our torque and releasing the request did not bring it back
    self.toi_dropout_warn = False
    # the speed limit the truck's camera shows on the dash, held through blanks (see speed_limit.py)
    self.camera_speed_limit = CameraSpeedLimit()

  def update(self, can_parsers) -> tuple[structs.CarState, structs.CarStateSP]:
    cp = can_parsers[Bus.pt]
    cp_cam = can_parsers[Bus.cam]
    cp_adas = can_parsers[Bus.adas]
    cp_refused = can_parsers[Bus.main]
    ret = structs.CarState()
    ret_sp = structs.CarStateSP()

    # Vehicle speed
    ret.vEgoRaw = cp.vl["ESP_Status"]["ESP_Vehicle_Speed"] * CV.KPH_TO_MS
    ret.vEgo, ret.aEgo = self.update_speed_kf(ret.vEgoRaw)
    ret.standstill = abs(ret.vEgoRaw) < 0.01
    conversion = CV.KPH_TO_MS if cp_adas.vl["Cluster"]["Cluster_Unit"] == 0 else CV.MPH_TO_MS
    ret.vEgoCluster = cp_adas.vl["Cluster"]["Cluster_VehicleSpeed"] * conversion

    # Gas pedal
    ret.gasPressed = cp.vl["VDM_PropStatus"]["VDM_AcceleratorPedalPosition"] > 0

    # Brake pedal
    ret.brakePressed = cp.vl["iBESP2"]["iBESP2_BrakePedalApplied"] == 1

    # Steering wheel
    ret.steeringAngleDeg = cp.vl["EPAS_AdasStatus"]["EPAS_InternalSas"]
    ret.steeringRateDeg = cp.vl["EPAS_AdasStatus"]["EPAS_SteeringAngleSpeed"]
    ret.steeringTorque = cp.vl["EPAS_SystemStatus"]["EPAS_TorsionBarTorque"]
    ret.steeringPressed = self.update_steering_pressed(abs(ret.steeringTorque) > 1.0, 5)

    # EPAS_HandsOnLevel: 1 = normal/hands-on; any other value is a car-reported hands-off fault
    hands_on_level = cp.vl["EPAS_SystemStatus"]["EPAS_HandsOnLevel"]
    self.toi_fault = cp.vl["EPAS_SystemStatus"]["H_CAN_EPSS_ToiFlt"] != 0
    # Report a latched ToiFlt only once it persists, and with the angle harness not while the angle channel is steering
    # (the torque overlay is not in use then). It was silent on the harness before: the EPAS ignored every torque
    # request for ~20 s with no alert (route 4440a486580ed7c6/00000112 seg 15-16).
    toi_fault = self.toi_fault
    if self.CP.flags & RivianFlags.ANGLE_HARNESS:
      toi_fault = toi_fault and cp.vl["EPAS_AdasStatus"]["EPAS_EacStatus"] != 2
    self.toi_fault_frames = self.toi_fault_frames + 1 if toi_fault else 0
    toi_fault_persists = self.toi_fault_frames > TOI_FAULT_FRAMES or self.toi_dropout_warn
    self.toi_active = cp.vl["EPAS_SystemStatus"]["H_CAN_EPSS_ToiActive"] != 0
    ret.steerFaultTemporary = toi_fault_persists or hands_on_level != 1

    if self.CP.flags & RivianFlags.ANGLE_HARNESS:
      # angle-harness EAC fault semantics (xnor rx-dev): the stock ACM shows EAC errors while
      # inactive, so only fault while the EAC is actively steering. Gated on the harness flag
      # pending validation that stock trucks never report EacStatus 4 / error 12.
      eac_status = cp.vl["EPAS_AdasStatus"]["EPAS_EacStatus"]
      ret.steerFaultPermanent = eac_status == 4
      ret.steerFaultTemporary = (eac_status == 2 and cp.vl["EPAS_AdasStatus"]["EPAS_EacErrorCode"] != 0) or toi_fault_persists
      # EPAS reports a dedicated error when the driver overrides the angle steering request
      ret.steeringDisengage = eac_status == 2 and cp.vl["EPAS_AdasStatus"]["EPAS_EacErrorCode"] == 12  # EPAS_Hands_On_Detn_Err

    # Cruise state
    ret.cruiseState.enabled = cp_cam.vl["ACM_Status"]["ACM_FeatureStatus"] == 1
    # TODO: find cruise set speed on CAN
    ret.cruiseState.speed = self.last_speed * CV.KPH_TO_MS
    if not self.CP.openpilotLongitudinalControl:
      ret.cruiseState.speed = -1
    ret.cruiseState.available = True  # cp.vl["VDM_AdasSts"]["VDM_AdasInterfaceStatus"] == 1
    ret.cruiseState.standstill = cp.vl["VDM_AdasSts"]["VDM_AdasVehicleHoldStatus"] == 1

    # ACM_Status->ACM_FaultSupervisorState normally 1, appears to go to 3 when either:
    # 1. car in park/not in drive (normal)
    # 2. something (message from another ECU) ACM relies on is faulty
    #  * ACM_FaultStatus will stay 0 since ACM itself isn't faulted
    # TODO: ACM_FaultStatus hasn't been seen high yet, but log anyway
    ret.accFaulted = (cp_cam.vl["ACM_Status"]["ACM_FaultStatus"] == 1 or
                      # VDM_AdasFaultStatus=Brk_Intv is the default for some reason
                      # VDM_AdasFaultStatus=Cntr_Fault isn't fully understood, but we've seen it in the wild
                      # VDM_AdasFaultStatus=Imps_Cmd was seen when sending it rapidly changing ACC enable commands, or when ACC command drops out
                      cp.vl["VDM_AdasSts"]["VDM_AdasFaultStatus"] in (2, 3))  # 2=Cntr_Fault, 3=Imps_Cmd

    # Gear
    ret.gearShifter = GEAR_MAP.get(int(cp.vl["VDM_PropStatus"]["VDM_Prndl_Status"]), GearShifter.unknown)

    # Doors and seatbelt
    # GEN2 has no CAN signal for these, but stock ACC already handles disengaging
    # door locks prevent opening while driving
    # on standstill, stock ACC disengages when a door is opened or seatbelt is unbuckled
    if not (self.CP.flags & RivianFlags.GEN2):
      ret.doorOpen = any(cp_adas.vl["IndicatorLights"][door] != 2 for door in ("RearDriverDoor", "FrontPassengerDoor", "DriverDoor", "RearPassengerDoor"))
      ret.seatbeltUnlatched = cp.vl["RCM_Status"]["RCM_Status_IND_WARN_BELT_DRIVER"] != 0

    # Blinkers
    ret.leftBlinker = cp_adas.vl["IndicatorLights"]["TurnLightLeft"] in (1, 2)
    ret.rightBlinker = cp_adas.vl["IndicatorLights"]["TurnLightRight"] in (1, 2)

    # Blindspot
    # ret.leftBlindspot = False
    # ret.rightBlindspot = False

    # AEB
    ret.stockAeb = cp_cam.vl["ACM_AebRequest"]["ACM_EnableRequest"] != 0

    # Messages needed by carcontroller
    self.acm_fault_supervisor_state = int(cp_cam.vl["ACM_Status"]["ACM_FaultSupervisorState"])
    self.acm_lka_hba_cmd = copy.copy(cp_cam.vl["ACM_lkaHbaCmd"])
    if not (self.CP.flags & RivianFlags.GEN2):
      self.sccm_wheel_touch = copy.copy(cp.vl["SCCM_WheelTouch"])
    # This message can lag and send two messages at once, make sure we forward all of them
    adas_status_msgs = cp.vl_all["VDM_AdasSts"]
    self.vdm_adas_status = [dict(zip(adas_status_msgs, vals, strict=True)) for vals in zip(*adas_status_msgs.values(), strict=True)]
    self.eac_error_code = int(cp.vl["EPAS_AdasStatus"]["EPAS_EacErrorCode"])
    self.eac_status = int(cp.vl["EPAS_AdasStatus"]["EPAS_EacStatus"])
    self.hands_on_level = int(cp.vl["EPAS_SystemStatus"]["EPAS_HandsOnLevel"])
    self.torque_tx_refused = len(cp_refused.vl_all["ACM_lkaHbaCmd"]["ACM_lkaStrToqReq"]) > 0

    # Speed limit read by the truck's camera, the "car" source for the speed limit settings
    tsr = cp_adas.vl["ACM_tsrCmd"]
    ret_sp.speedLimit = self.camera_speed_limit.update(tsr["ACM_tsrSpdDisClsMain"], tsr["ACM_tsrStatus"], conversion, ret.vEgo,
                                                       ret.gearShifter == GearShifter.park, ret.steeringAngleDeg)

    CarStateExt.update_ext(self, ret, can_parsers)

    return ret, ret_sp

  @staticmethod
  def get_can_parsers(CP, CP_SP):
    return {
      Bus.pt: CANParser(DBC[CP.carFingerprint][Bus.pt], [], 0),
      # ACM_tsrCmd (camera speed limit) is optional: NaN frequency, so a truck that does not send it keeps canValid
      Bus.adas: CANParser(DBC[CP.carFingerprint][Bus.pt], [("ACM_tsrCmd", float('nan'))], 1),
      Bus.cam: CANParser(DBC[CP.carFingerprint][Bus.pt], [], 2),
      Bus.main: refused_torque_parser(DBC[CP.carFingerprint][Bus.pt]),
      **CarStateExt.get_parser(CP, CP_SP),
    }

"""FROZEN COPY of upcoming/dev's Rivian CarController (dev c4e7940cd, the unification baseline).

Vendored for tests/test_torque_equivalence.py, which drives this and the unified CarController
with the same frames on a base-harness CarParams and asserts the emitted CAN is byte-identical:
on a truck with no 0x1310 the unified build must behave the way dev does today.

Do NOT update this file when the live carcontroller changes - that is the point of it. The only
edits from dev's original:
- riviancan imports: create_lka_steering changed signature on the unified branch (the TOI request
  moved into the `active` argument), so dev's version is vendored below as _create_lka_steering.
  create_longitudinal, create_wheel_touch and create_adas_status are byte-identical between dev
  and the unified tree (verified) and are imported live.
- that one call site uses _create_lka_steering.
"""
import numpy as np
from opendbc.can import CANPacker
from opendbc.car import Bus, structs
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.lateral import apply_driver_steer_torque_limits, common_fault_avoidance
from opendbc.car.interfaces import CarControllerBase
from opendbc.car.rivian.riviancan import create_longitudinal, create_wheel_touch, create_adas_status
from opendbc.car.rivian.standstill_hold import StandstillHold
from opendbc.car.rivian.torque_rt import TorqueRtLimiter
from opendbc.car.rivian.values import CarControllerParams, RivianFlags

from opendbc.sunnypilot.car.rivian.mads import MadsCarController

GearShifter = structs.CarState.GearShifter

MAX_ANGLE_DEG = 90
MAX_ANGLE_FRAMES = 89
BLIP_FRAMES = 2
# Right turns require more torque to achieve equivalent lateral acceleration (measured asymmetry on R1T/R1S 2023)
# Above this wheel angle the rack is saturated >75% of the time (route data); cap output so the
# controller can recover from saturation faster when geometry eases
HIGH_ANGLE_THRESHOLD_DEG = 90
HIGH_ANGLE_CAP_FRAC = 0.95

# A latched EPAS ToiFlt does not time out: the EPAS ignored torque for 59 s and 75 s on route
# 2bba20cd6136cc27/0000007a--9d80d483b8 while openpilot showed engaged. It clears ~20 ms after any frame with the
# TOI request low (5 of 5 times on that route), so release the request for a blip once it has latched. Not while the
# panda is still refusing torque frames: the EPAS loses 0x120 again and the fault comes straight back.
TOI_CLEAR_LATCH_FRAMES = 3       # ToiFlt seen this many frames in a row before releasing
TOI_CLEAR_QUIET_FRAMES = 5       # and no panda refusal for this many frames
TOI_CLEAR_RETRY_FRAMES = 50      # at most one release every 0.5 s while it stays latched
# A release is itself a blip. Two blips inside one 250 ms panda interval leave its real-time reference older than
# TorqueRtLimiter allows for, and the resume is refused, so keep every release at least this far from any other blip.
TOI_CLEAR_BLIP_GAP_FRAMES = 30
# The EPAS can also stop taking torque with no ToiFlt: when the driver overpowers it (EPAS_HandsOnLevel 2) it drops
# ToiActive and ignores torque until the request is released and sent again (231 s on route
# 2bba20cd6136cc27/000000ea--8e6d69adcc), so the same release re-arms it.
TOI_DROPOUT_FRAMES = 30          # rack not taking torque this long, after it had taken it on this torque stint
TOI_START_FRAMES = 150           # the EPAS takes up to 1.1 s to start after a fresh request (route data): wait longer
TOI_DROPOUT_WARN_FRAMES = 70     # still not taking torque this long after the release point: warn the driver
TOI_DROPOUT_WARN_HOLD_FRAMES = 300  # keep the warning up at least this long: it turns lateral off, which ends the torque
                                    # stint and would clear it the next frame (route 4440a486580ed7c6/00000038, 20 ms)
# The stock ACM answers an ACC stalk press within ~30 ms when it takes it. If it hasn't after this long, it declined.
ACM_ENGAGE_TIMEOUT_FRAMES = 50  # 0.5 s
# The stock ACM refuses ACC below this speed unless it has a lead
ACM_MIN_ENGAGE_SPEED = 20 * CV.MPH_TO_MS


# ---- vendored from dev's riviancan.py (the live create_lka_steering changed signature) ----
def _create_lka_steering(packer, frame, acm_lka_hba_cmd, apply_torque, enabled, active, mads, lka_act_toi):
  # forward auto high beam and speed limit status and nothing else
  values = {s: acm_lka_hba_cmd[s] for s in (
    "ACM_hbaSysState",
    "ACM_hbaLamp",
    "ACM_hbaOnOffState",
    "ACM_slifOnOffState",
  )}

  values |= {
    "ACM_lkaHbaCmd_Counter": frame % 15,  # 0-14 counter (15 states), so % 15 is correct despite the 4-bit field
    "ACM_lkaStrToqReq": apply_torque,
    "ACM_lkaActToi": lka_act_toi,

    "ACM_lkaLaneRecogState": 3 if mads.lka_icon_states else 0,
    "ACM_lkaSymbolState": 3 if mads.lka_icon_states else 0,

    # static values
    "ACM_lkaElkRequest": 0,
    "ACM_ldwlkaOnOffState": 2,  # 2=LKAS+LDW on
    "ACM_elkOnOffState": 1,  # 1=LKAS on
    # TODO: what are these used for?
    "ACM_ldwWarnTypeState": 2,  # always 2
    "ACM_ldwWarnTimingState": 1,  # always 1
    #"ACM_lkaHandsoffDisplayWarning": 1,  # TODO: we can send this when openpilot wants you to pay attention
  }

  return packer.make_can_msg("ACM_lkaHbaCmd", 0, values)


class CarController(CarControllerBase, MadsCarController):
  def __init__(self, dbc_names, CP, CP_SP):
    CarControllerBase.__init__(self, dbc_names, CP, CP_SP)
    MadsCarController.__init__(self)
    self.apply_torque_last = 0
    self.packer = CANPacker(dbc_names[Bus.pt])
    # set by card: False while selfdrived has a NO_ENTRY event (openpilot would refuse to engage)
    self.openpilot_engageable = True
    # set here when a driver ACC engage request was hidden from the ACM; card reads and clears it
    self.engage_request_blocked = False
    self.engage_request_prev = False
    # set here when the ACM declined a driver ACC engage press that openpilot passed on; card reads and clears it.
    # 'notReady': the ACM was not ready (ACM_FaultSupervisorState != 0), 'lowSpeed': below its minimum speed, no lead
    self.engage_request_refused = None
    self.engage_press_frames = 0
    self.engage_press_not_ready = False
    self.engage_press_low_speed = False
    self.angle_limit_counter = 0
    self.cancel_frames = 0
    self.rt_limiter = TorqueRtLimiter()  # keeps torque requests inside the panda's real-time check
    self.standstill_hold = StandstillHold(CP.stopAccel)  # keeps the brake on at a stop until a real move-off
    # releasing the TOI request to clear a latched EPAS ToiFlt
    self.toi_fault_frames = 0
    self.frames_since_refusal = TOI_CLEAR_QUIET_FRAMES
    self.toi_clear_frames = 0    # release frames still to send
    self.toi_clear_cooldown = 0
    # re-arming an EPAS that stopped taking torque without a ToiFlt
    self.toi_act_sent = False    # the TOI request as sent last frame
    self.toi_seen_active = False  # the EPAS has taken torque since lateral came on
    self.toi_inactive_frames = 0
    self.toi_dropout_warn = False  # releases have not brought it back: carstate reports a steering fault
    self.toi_dropout_warn_hold = 0

  def _update_toi_dropout(self, CS) -> bool:
    """True once the EPAS has not been taking the torque we request for long enough to release the request."""
    rack_active = getattr(CS, "toi_active", True)
    self.toi_seen_active = self.toi_seen_active or rack_active
    if rack_active:
      self.toi_inactive_frames = 0
    elif self.toi_act_sent:
      # counts only frames that followed a sent request; our own release frames hold the count
      self.toi_inactive_frames += 1
    limit = TOI_DROPOUT_FRAMES if self.toi_seen_active else TOI_START_FRAMES
    if self.toi_inactive_frames >= limit + TOI_DROPOUT_WARN_FRAMES:
      self.toi_dropout_warn_hold = TOI_DROPOUT_WARN_HOLD_FRAMES
    elif rack_active:
      self.toi_dropout_warn_hold = 0
    self._count_down_toi_dropout_warn()
    return self.toi_inactive_frames >= limit

  def _count_down_toi_dropout_warn(self):
    # the warning outlives the lateral stint it was raised in, and clears early only once the EPAS takes torque again
    self.toi_dropout_warn = self.toi_dropout_warn_hold > 0
    self.toi_dropout_warn_hold = max(self.toi_dropout_warn_hold - 1, 0)

  def _toi_clear_release(self, CS, lka_act_toi: bool) -> bool:
    """True on the frames where the TOI request must be released to clear a latched EPAS ToiFlt, or to re-arm an EPAS
    that stopped taking torque without one. The release goes out as a blip (torque 0, request low), which the panda accepts at any time: it is not a steer_req mismatch."""
    if not self.mads.lat_active:
      self.toi_fault_frames = 0
      self.toi_clear_frames = 0
      self.toi_clear_cooldown = 0
      self.toi_seen_active = False
      self.toi_inactive_frames = 0
      self._count_down_toi_dropout_warn()
      return False
    self.toi_fault_frames = self.toi_fault_frames + 1 if getattr(CS, "toi_fault", False) else 0
    self.toi_clear_cooldown = max(self.toi_clear_cooldown - 1, 0)
    dropout = self._update_toi_dropout(CS)
    if (self.toi_clear_frames == 0 and self.toi_clear_cooldown == 0 and (self.toi_fault_frames >= TOI_CLEAR_LATCH_FRAMES or dropout) and
        self.frames_since_refusal >= TOI_CLEAR_QUIET_FRAMES and lka_act_toi and
        self.rt_limiter.frames_since_blip >= TOI_CLEAR_BLIP_GAP_FRAMES):
      self.toi_clear_frames = BLIP_FRAMES
      self.toi_clear_cooldown = TOI_CLEAR_RETRY_FRAMES
      # the release also serves the high-angle blip, so restart that count: the next one is a full interval away
      self.angle_limit_counter = 0
    if self.toi_clear_frames > 0:
      self.toi_clear_frames -= 1
      return True
    return False

  def update(self, CC, CC_SP, CS, now_nanos):
    MadsCarController.update_mads(self, CC, CC_SP, CS)
    actuators = CC.actuators
    can_sends = []

    if getattr(CS, "torque_tx_refused", False):
      # the panda refused a torque frame: it has zeroed its torque memory, so restart from zero
      self.apply_torque_last = 0
      self.rt_limiter.refused()
      self.frames_since_refusal = 0
    else:
      self.frames_since_refusal = min(self.frames_since_refusal + 1, TOI_CLEAR_QUIET_FRAMES)

    apply_torque = 0
    steer_max = round(float(np.interp(CS.out.vEgoRaw, CarControllerParams.STEER_MAX_LOOKUP[0],
                                      CarControllerParams.STEER_MAX_LOOKUP[1])))
    if self.mads.lat_active:
      new_torque = int(round(CC.actuators.torque * steer_max))
      apply_torque = apply_driver_steer_torque_limits(new_torque, self.apply_torque_last,
                                                      CS.out.steeringTorque, CarControllerParams, steer_max)
      if abs(CS.out.steeringAngleDeg) > HIGH_ANGLE_THRESHOLD_DEG:
        cap = int(round(steer_max * HIGH_ANGLE_CAP_FRAC))
        apply_torque = max(-cap, min(cap, apply_torque))
      apply_torque = self.rt_limiter.limit(apply_torque)
    else:
      self.rt_limiter.reset()

    self.angle_limit_counter, lka_act_toi = common_fault_avoidance(
      abs(CS.out.steeringAngleDeg) >= MAX_ANGLE_DEG,
      self.mads.lat_active,
      self.angle_limit_counter,
      MAX_ANGLE_FRAMES,
      BLIP_FRAMES,
    )
    if self._toi_clear_release(CS, lka_act_toi):
      lka_act_toi = False
    self.toi_act_sent = lka_act_toi
    # the EPAS is ignoring our torque and releasing the request has not brought it back: carstate reports it next frame
    CS.toi_dropout_warn = self.toi_dropout_warn

    blip = self.mads.lat_active and not lka_act_toi
    send_torque = 0 if blip else apply_torque
    if not blip:
      self.apply_torque_last = apply_torque
      if self.mads.lat_active:
        self.rt_limiter.sent(apply_torque)
    else:
      self.rt_limiter.blip()

    can_sends.append(_create_lka_steering(self.packer, self.frame, CS.acm_lka_hba_cmd, send_torque, CC.enabled, CC.latActive, self.mads, lka_act_toi))

    if self.frame % 5 == 0 and not (self.CP.flags & RivianFlags.GEN2):
      can_sends.append(create_wheel_touch(self.packer, CS.sccm_wheel_touch, self.mads.lat_active))

    # Stock ACC cancel: openpilot declined (noEntry) or dropped (soft/immediate disable) an engagement while the ACM is
    # in ACC. Tell the ACM the driver cancelled so it exits ACC cleanly; under openpilot long it would otherwise sit in
    # ACC with nothing accepting its long request and latch an ACC fault. The ACM needs to see "available" before it
    # will accept "unavailable"; send "available" right away as the VDM itself takes a few frames to acknowledge.
    interface_status = None
    if CC.cruiseControl.cancel:
      interface_status = 1 if self.cancel_frames < 5 else 0
      self.cancel_frames += 1
    else:
      self.cancel_frames = 0

    # Longitudinal control
    if self.CP.openpilotLongitudinalControl:
      # Keep the acceleration request at exactly zero whenever the panda would refuse it. The panda
      # drops longitudinal permission the moment it sees the driver's brake, the driver's gas, or the
      # stock ACM clearing its feature status, and from then on it rejects every 0x160 whose request
      # is not exactly zero. It reads all three straight off the bus, a frame or two before carControl
      # can react, so the frames openpilot keeps sending in the meantime never reach the VDM at all.
      # The VDM puts up with roughly 30 ms of missing request; past about 40 ms it reports an
      # implausible command, and the ACM can then shut itself down for the rest of the ignition cycle,
      # leaving the truck with no cruise control until it is restarted. Mirroring the panda's own
      # condition here, against this frame's CarState, gets the request to zero in time so the stream
      # never breaks. Nothing about the safety checks changes; openpilot just agrees with them sooner.
      long_allowed = CC.longActive and CS.out.cruiseState.enabled and not CS.out.gasPressed and not CS.out.brakePressed
      # At a stop, hold the brake until openpilot clearly asks to move off, so a plan that hovers on the stop/go
      # threshold does not nudge the truck forward. See standstill_hold.py.
      long_accel = self.standstill_hold.update(actuators.accel, actuators.longControlState, CS.out.standstill,
                                               CS.out.vEgo, long_allowed)
      if long_allowed:
        # Cancel the VDM's uncompensated regen/creep drag so the truck delivers the accel we ask for
        # (less over-braking, more willing accel). Speed-scheduled, ramps from 0 at standstill so we
        # still hold the brake at a stop. See CarControllerParams.ACCEL_FF_DRAG_*.
        accel = long_accel + float(np.interp(CS.out.vEgo, CarControllerParams.ACCEL_FF_DRAG_BP, CarControllerParams.ACCEL_FF_DRAG_V))
        accel = float(np.clip(accel, CarControllerParams.ACCEL_MIN, CarControllerParams.ACCEL_MAX))
      else:
        accel = 0.0
      # Record what we asked for next to what the car answered, for the ACC fault snapshot.
      # getattr because the car-level tests drive this controller with a stand-in CarState.
      recorder = getattr(CS, "acc_fault_recorder", None)
      if recorder is not None:
        recorder.record_command(accel, CC.enabled, long_allowed)
      can_sends.append(create_longitudinal(self.packer, self.frame, accel, CC.enabled))

      # Forward VDM_AdasSts to the ACM. If openpilot would refuse to engage (NO_ENTRY), hide the driver's ACC-on stalk
      # request so the ACM never enters ACC: once it is in ACC with nothing accepting its long request, it latches an
      # ACC fault that only clears when the car sleeps (a spoofed cancel does not prevent it). Cancels pass through.
      block_engage = not self.openpilot_engageable and not CS.out.cruiseState.enabled
      if CS.vdm_adas_status:
        engage_request = any(msg["VDM_UserAdasRequest"] in (3, 4) for msg in CS.vdm_adas_status)
        # VDM_UserAdasRequest: 0=IDLE, 1=UP_1, 2=UP_2, 3=DOWN_1, 4=DOWN_2. The ACC stalk is also the gear selector, so
        # only a stalk-down while already in Drive is an ACC press; a stalk-down out of R/N/P is a gear change.
        in_drive = CS.out.gearShifter == GearShifter.drive
        # rising edge of a blocked request: card surfaces it so selfdrived shows the noEntry reason
        if block_engage and engage_request and in_drive and not self.engage_request_prev:
          self.engage_request_blocked = True

        # an ACC-on press (stalk down in Drive) that openpilot passes to the ACM: watch whether the ACM takes it
        if engage_request and in_drive and not self.engage_request_prev and not block_engage and not CS.out.cruiseState.enabled:
          self.engage_press_frames = 1
          self.engage_press_not_ready = False
          self.engage_press_low_speed = CS.out.vEgo < ACM_MIN_ENGAGE_SPEED
        self.engage_request_prev = engage_request

      # the ACM declined the press: tell the driver the likely reason, the truck only says ACC is not available
      if self.engage_press_frames > 0:
        if CS.out.cruiseState.enabled:
          self.engage_press_frames = 0
        else:
          self.engage_press_not_ready |= CS.acm_fault_supervisor_state != 0
          self.engage_press_frames += 1
          if self.engage_press_frames > ACM_ENGAGE_TIMEOUT_FRAMES:
            self.engage_press_frames = 0
            if self.engage_press_not_ready:
              self.engage_request_refused = 'notReady'
            elif self.engage_press_low_speed:
              self.engage_request_refused = 'lowSpeed'
      for msg in CS.vdm_adas_status:
        can_sends.append(create_adas_status(self.packer, msg, interface_status, block_engage, cancel_request=True))
    else:
      for msg in CS.vdm_adas_status:
        can_sends.append(create_adas_status(self.packer, msg, interface_status))

    new_actuators = actuators.as_builder()
    new_actuators.torque = apply_torque / steer_max
    new_actuators.torqueOutputCan = apply_torque

    self.frame += 1
    return new_actuators, can_sends

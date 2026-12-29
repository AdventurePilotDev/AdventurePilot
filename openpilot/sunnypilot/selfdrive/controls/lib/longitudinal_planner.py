"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from openpilot.cereal import messaging, custom
from opendbc.car import structs
from openpilot.common.constants import CV
from openpilot.common.gps import get_gps_location_service
from openpilot.common.params import Params
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX, V_CRUISE_UNSET
from openpilot.selfdrive.controls.lib.curve_speed import CurveSpeed
from openpilot.sunnypilot.selfdrive.controls.lib.e2e_alerts_helper import E2EAlertsHelper
from openpilot.sunnypilot.selfdrive.controls.lib.smart_cruise_control.smart_cruise_control import SmartCruiseControl
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP
from openpilot.sunnypilot.models.helpers import get_active_bundle
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP, max_cruise_speed

LongitudinalPlanSource = custom.LongitudinalPlanSP.LongitudinalPlanSource


class NoCurveSpeed:
  def reset(self):
    pass

  def update(self, model, roll) -> float:
    return 0.0


class LongitudinalPlannerSP:
  dt: float

  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP, mpc):
    self.events_sp = EventsSP()
    self.resolver = SpeedLimitResolver()
    self.scc = SmartCruiseControl()
    self.resolver = SpeedLimitResolver()
    self.sla = SpeedLimitAssist(CP, CP_SP)
    self.generation = int(model_bundle.generation) if (model_bundle := get_active_bundle()) else None
    self.source = LongitudinalPlanSource.cruise
    self.e2e_alerts_helper = E2EAlertsHelper()
    self.openpilot_longitudinal = CP.openpilotLongitudinalControl
    # Rivian without the longitudinal kit (comma harness): there are no wheel buttons, so the stalk can only set the
    # speed you are already doing. There the speed limit + offset is the cruising speed whenever Speed Limit Assist
    # has one, and the stalk speed is the fallback when it has none (issue #23).
    self.limit_sets_speed = (CP.brand == "rivian" and CP.openpilotLongitudinalControl and
                             not (CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE))

    # The driver's Maximum Cruise Speed: neither the limit nor the stalk takes the truck above it.
    self.max_cruise_speed = V_CRUISE_MAX * CV.KPH_TO_MS

    self.output_v_target = 0.
    self.output_a_target = 0.

    self.live_speed_correction = False
    self.cruise_speed_offset_ms = 0.0
    self._spd_ewa = 0.0
    self._spd_samples = 0
    self._gps_service = 'gpsLocation'

    if CP.openpilotLongitudinalControl:
      _params = Params()
      raw_stop = _params.get("SPStopDistance", return_default=True)
      mpc.stop_distance = max(30, min(60, raw_stop)) / 10.0
      mpc.personality_linked = _params.get_bool("SPStopDistancePersonality")
      raw_offset = _params.get("SPFollowingTimeOffset", return_default=True)
      mpc.t_follow_offset_pct = max(-20, min(20, raw_offset))
      self.live_speed_correction = _params.get_bool("SPLiveSpeedCorrectionEnabled")
      raw_spd = _params.get("SPCruiseSpeedOffset", return_default=True)
      # the stored offset only applies with the setting on, as on the speedometer: switched off, cruise aims at the wheel speed
      self.cruise_speed_offset_ms = max(-5, min(5, raw_spd)) * CV.KPH_TO_MS if self.live_speed_correction else 0.0
      self._spd_ewa = float(raw_spd)
      self._gps_service = get_gps_location_service(_params)
      self._params = _params
      max_setting = _params.get("RivianMaxCruiseSpeed", return_default=True)
      if self.limit_sets_speed and max_setting and max_setting > 0:  # off leaves the usual ceiling
        self.max_cruise_speed = max_cruise_speed(max_setting, _params.get_bool("IsMetric"))

  def update_targets(self, sm: messaging.SubMaster, v_ego: float, a_ego: float, v_cruise: float) -> tuple[float, float]:
    # Aim at the set speed as GPS measures it, not as the wheels report it.
    v_cruise = max(0.0, v_cruise + self.cruise_speed_offset_ms)

    CS = sm['carState']
    v_cruise_cluster_kph = min(CS.vCruiseCluster, V_CRUISE_MAX)
    v_cruise_cluster = v_cruise_cluster_kph * CV.KPH_TO_MS

    long_enabled = sm['carControl'].enabled
    long_override = sm['carControl'].cruiseControl.override

    # Smart Cruise Control
    self.scc.update(sm, long_enabled, long_override, v_ego, a_ego, v_cruise)

    # Speed Limit Resolver
    self.resolver.update(v_ego, sm)

    # Speed Limit Assist
    has_speed_limit = self.resolver.speed_limit_valid or self.resolver.speed_limit_last_valid
    self.sla.update(long_enabled, long_override, v_ego, a_ego, v_cruise_cluster, self.resolver.speed_limit,
                    self.resolver.speed_limit_final_last, has_speed_limit, self.resolver.distance, self.events_sp,
                    self.resolver.approach_v_target, self.resolver.next_speed_limit_final, self.resolver.limit_event)
    if self._limit_replaces_set_speed():
      # Capped here rather than inside Assist, so the speed it reports (and the ADJUSTED box shows) is the one held.
      self.sla.output_v_target = min(self.sla.output_v_target, self.max_cruise_speed)

    # Curve-aware longitudinal: feedforward profile, with the reactive lateral-load governor folded in as a
    # tighter speed cap (whichever wants the lower speed). Both return UNSET when not constraining.
    curve_v, curve_a = self.scc.curve.output_v_target, self.scc.curve.output_a_target
    if self.scc.governor.output_v_target < curve_v:
      curve_v, curve_a = self.scc.governor.output_v_target, min(curve_a, 0.0)

    targets = {
      LongitudinalPlanSource.cruise: (v_cruise, a_ego),
      LongitudinalPlanSource.sccVision: (self.scc.vision.output_v_target, self.scc.vision.output_a_target),
      LongitudinalPlanSource.sccMap: (self.scc.map.output_v_target, self.scc.map.output_a_target),
      LongitudinalPlanSource.speedLimitAssist: (self.sla.output_v_target, self.sla.output_a_target),
      LongitudinalPlanSource.curveSpeed: (curve_v, curve_a),
    }

    if self._limit_replaces_set_speed():
      # Lift the set speed to the 90 mph ceiling it had before the stalk could set it, so the limit + offset decides,
      # above or below the stalk speed. Leads, curves and Smart Cruise Control still cap as usual.
      targets[LongitudinalPlanSource.cruise] = (V_CRUISE_MAX * CV.KPH_TO_MS, a_ego)

    self.source = min(targets, key=lambda k: targets[k][0])
    self.output_v_target, self.output_a_target = targets[self.source]

    # A source wins on the lowest SPEED target, but the a_target we hand back is assigned straight into the
    # planner's `a_desired` - its acceleration continuity state, which seeds the MPC's initial state and is
    # integrated into v_desired_filter. So a source that wins the speed contest while wanting to ACCELERATE
    # (curve control holding a cap we're already below, because a lead is braking us under it) would inject an
    # acceleration the car is not producing: v_desired_filter drifts above the true speed and the MPC then plans
    # braking for a car going several m/s faster than it really is. Observed: +4.3 m/s of drift, over-braking to a
    # standstill ~20 m short of the lead.
    #
    # These are speed-CAP controllers: they may only ever ask for less acceleration, never more. Clamping to the
    # incoming state keeps every capping source able to slow us (curve control's own decel still passes through)
    # while leaving the accelerate-out to the MPC, which is the only thing tracking the real vehicle.
    self.output_a_target = min(self.output_a_target, a_ego)

    # Throttle-fade interlock: don't add throttle while the steering is near/at its lateral limit.
    if self.output_a_target > 0.0:
      self.output_a_target *= self.scc.governor.throttle_scale()

    # Hand the winning cruise target to the MPC, which gates the reduced stop distance on it. The MPC
    # used to read this straight off its own v_cruise argument; upstream removed that argument along
    # with the cruise obstacle, so it is forwarded from here instead. This is the same number that
    # used to be passed down, so a speed-limit or curve cap still brings the shorter gap in as before.
    # The threshold itself stays in the MPC, beside the stop distance constants it belongs with.
    self.mpc.v_cruise_for_stop_gate = self.output_v_target

    return self.output_v_target, self.output_a_target

  def _limit_replaces_set_speed(self) -> bool:
    # Assist's target is unset with no limit (after its 5 km hold) and while the driver has stepped it aside by
    # changing the set speed; the stalk speed applies then.
    return self.limit_sets_speed and self.sla.output_v_target < V_CRUISE_UNSET

  def _update_curve_speed(self) -> None:
    # with Smart Cruise Control vision on, curve slowdown is its job, not upstream's e2e curve offset
    scc_curves = self.scc.vision.enabled and self.openpilot_longitudinal
    if scc_curves != isinstance(self.curve_speed, NoCurveSpeed):
      self.curve_speed = NoCurveSpeed() if scc_curves else CurveSpeed(self.dt)

  def update(self, sm: messaging.SubMaster) -> None:
    self._update_curve_speed()

    self.events_sp.clear()
    self.e2e_alerts_helper.update(sm, self.events_sp)
    if self.live_speed_correction:
      self._update_speed_learner(sm)

  def _update_speed_learner(self, sm: messaging.SubMaster) -> None:
    """Learn any steady bias between wheel speed and GPS speed.

    Only samples during unremarkable cruising: healthy GPS fix, well above the speed where GPS
    gets noisy, no meaningful acceleration, near enough straight, and openpilot doing the driving.
    The average is deliberately slow (alpha 0.005, so roughly 200 qualifying samples to converge)
    because this is a property of the tires, not of the drive.
    """
    CS = sm['carState']
    if not sm.valid[self._gps_service]:
      return
    gps = sm[self._gps_service]
    if gps.speed <= 0:
      return

    gps_speed_ms = gps.speed
    gps_accuracy_ms = gps.speedAccuracy

    if (gps_accuracy_ms > 0.5 or
        gps_speed_ms < 8.0 or
        abs(CS.aEgo) > 0.3 or
        abs(CS.steeringAngleDeg) > 5.0 or
        not sm['carControl'].enabled):
      return

    wheel_offset_kph = (CS.vEgo - gps_speed_ms) * CV.MS_TO_KPH

    alpha = 0.005
    self._spd_ewa = (1 - alpha) * self._spd_ewa + alpha * wheel_offset_kph
    self._spd_samples += 1

    if self._spd_samples % 50 == 0:
      learned_offset = int(round(self._spd_ewa))
      learned_offset = max(-5, min(5, learned_offset))
      self._params.put("SPCruiseSpeedOffset", learned_offset)
      self.cruise_speed_offset_ms = learned_offset * CV.KPH_TO_MS

  def publish_longitudinal_plan_sp(self, sm: messaging.SubMaster, pm: messaging.PubMaster, model_speed_off: bool = False) -> None:
    plan_sp_send = messaging.new_message('longitudinalPlanSP')

    plan_sp_send.valid = sm.all_checks(service_list=['carState', 'controlsState'])

    longitudinalPlanSP = plan_sp_send.longitudinalPlanSP
    longitudinalPlanSP.modelSpeedOff = bool(model_speed_off)
    longitudinalPlanSP.longitudinalPlanSource = self.source
    longitudinalPlanSP.vTarget = float(self.output_v_target)
    longitudinalPlanSP.aTarget = float(self.output_a_target)
    longitudinalPlanSP.events = self.events_sp.to_msg()

    # Smart Cruise Control
    smartCruiseControl = longitudinalPlanSP.smartCruiseControl
    # Vision Control
    sccVision = smartCruiseControl.vision
    sccVision.state = self.scc.vision.state
    sccVision.vTarget = float(self.scc.vision.output_v_target)
    sccVision.aTarget = float(self.scc.vision.output_a_target)
    sccVision.currentLateralAccel = float(self.scc.vision.current_lat_acc)
    sccVision.maxPredictedLateralAccel = float(self.scc.vision.max_pred_lat_acc)
    sccVision.enabled = self.scc.vision.is_enabled
    sccVision.active = self.scc.vision.is_active
    # Map Control
    sccMap = smartCruiseControl.map
    sccMap.state = self.scc.map.state
    sccMap.vTarget = float(self.scc.map.output_v_target)
    sccMap.aTarget = float(self.scc.map.output_a_target)
    sccMap.enabled = self.scc.map.is_enabled
    sccMap.active = self.scc.map.is_active
    # Curve Speed Control (feedforward profile + reactive lateral-load governor)
    curve = smartCruiseControl.curve
    curve.state = self.scc.curve.state
    curve.vTarget = float(self.scc.curve.output_v_target)
    curve.aTarget = float(self.scc.curve.output_a_target)
    curve.latAccelTarget = float(self.scc.curve.lat_accel_target)
    curve.latAccelMeasured = float(self.scc.governor.load * self.scc.governor.ceiling)
    curve.governorActive = self.scc.governor.is_active
    curve.enabled = self.scc.curve.is_enabled
    curve.active = self.scc.curve.is_active

    # Speed Limit
    speedLimit = longitudinalPlanSP.speedLimit
    resolver = speedLimit.resolver
    resolver.speedLimit = float(self.resolver.speed_limit)
    resolver.speedLimitLast = float(self.resolver.speed_limit_last)
    resolver.speedLimitFinal = float(self.resolver.speed_limit_final)
    resolver.speedLimitFinalLast = float(self.resolver.speed_limit_final_last)
    resolver.speedLimitValid = self.resolver.speed_limit_valid
    resolver.speedLimitLastValid = self.resolver.speed_limit_last_valid
    resolver.speedLimitOffset = float(self.resolver.speed_limit_offset)
    resolver.distToSpeedLimit = float(self.resolver.distance)
    resolver.source = self.resolver.source
    assist = speedLimit.assist
    assist.state = self.sla.state
    assist.enabled = self.sla.is_enabled
    assist.active = self.sla.is_active
    assist.vTarget = float(self.sla.output_v_target)
    assist.aTarget = float(self.sla.output_a_target)

    # E2E Alerts
    e2eAlerts = longitudinalPlanSP.e2eAlerts
    e2eAlerts.greenLightAlert = self.e2e_alerts_helper.green_light_alert
    e2eAlerts.leadDepartAlert = self.e2e_alerts_helper.lead_depart_alert

    pm.send('longitudinalPlanSP', plan_sp_send)

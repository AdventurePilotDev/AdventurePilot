from types import SimpleNamespace
import math
from collections import deque
import numpy as np

from opendbc.car import DT_CTRL, rate_limit
from opendbc.car.common.filter_simple import FirstOrderFilter
from opendbc.car.lateral import (
  apply_driver_steer_torque_limits, common_fault_avoidance,
  get_max_angle_delta_vm, get_max_angle_vm,
)
from opendbc.car.rivian.torque_rt import TorqueRtLimiter
from opendbc.car.rivian.steer_tune import STOCK as STEER_TUNE_STOCK, TORQUE_FILTER_RC, SteerTune
from opendbc.car.rivian.values import CarControllerParams as CCP, RivianFlags
from opendbc.car.vehicle_model import VehicleModel

# EPAS angle envelope (EPAS_High_Angle_Cmd_Err)
EPAS_FW_MAX_ANGLE_BP = [0.0, 2.78, 5.56, 8.33, 12.50, 16.67, 22.22, 27.78]  # m/s
EPAS_FW_MAX_ANGLE_V  = [500, 500,  250,  150,  85,    56,    40,    25   ]  # deg

# EPAS windowed rate limit (EPAS_High_Actual_Angle_Rate_Err)
EPAS_FW_RATE_BP = [5.56, 8.33, 12.50, 16.67]  # m/s
EPAS_FW_RATE_V  = [4.50, 1.50, 0.60,  0.18 ]  # deg/frame

EPAS_FW_ANGLE_MARGIN = 0.98
EPAS_FW_RATE_MARGIN  = 0.94

# final per-frame cap inside panda's jerk limit
PANDA_STEP_MARGIN = 0.9

MIN_TORQUE_FRAMES = 50
HANDOFF_EXIT_DEG = 15.0      # hand back to angle when the wheel is within this of the commanded angle
UNWIND_HANDOFF_RATE = 40.0  # max wheel speed in deg/s to hand back to angle

# torque -> angle handback hysteresis. Handing back the instant the capacitive sensor drops is too
# eager: the sensor blinks out while hands slide on the wheel, and the angle servo then snaps the
# wheel onto the model's line under the driver's hands. Two gates:
#  - a light-touch torsion presence latch, well below the 4.0 Nm hands-on threshold, that bridges
#    sensor dropouts, plus a full second clear of both it and hands-on before handing back
#  - an absolute wheel-angle cap, because the EPAS envelope alone is 500 deg at crawl speed and so
#    places no real constraint on a mid-corner handback
PRESENCE_LPF_RC = 0.032          # s, ~5 Hz low-pass on torsion-bar torque
PRESENCE_TORQUE_THRESHOLD = 1.5  # Nm
PRESENCE_MIN_FRAMES = 30         # 0.3 s sign-consistent to latch presence
PRESENCE_HOLD_FRAMES = 100       # 1.0 s latch hold once the torque goes away
HANDS_OFF_EXIT_FRAMES = 100      # 1.0 s clear of hands-on and presence before handing back
HANDOFF_MAX_ANGLE_DEG = 25.0     # never hand back to angle beyond this wheel angle
EAC_RECOVER_FRAMES = 15     # angle frames with the EPAS EAC not active before falling back to torque (~0.15s, normal activation is under 0.05s)

# blip the TOI request bit at high angle so the EPAS does not latch ToiFlt
TOI_MAX_ANGLE_DEG = 90
TOI_MAX_ANGLE_FRAMES = 89        # frames held high before a blip (~0.9s)
TOI_BLIP_FRAMES = 2              # frames to release ACM_lkaActToi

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

# The EPAS can also stop taking torque with no ToiFlt at all. When the driver overpowers it hard enough that
# EPAS_HandsOnLevel reaches 2 it drops ToiActive and ignores torque until the request is released and sent again
# (12 of 12 times across 3 trucks). On route 2bba20cd6136cc27/000000ea--8e6d69adcc that lasted 231 s with no alert,
# until a high-angle blip happened to re-arm it. Release the request the same way when the rack stops taking torque.
TOI_DROPOUT_FRAMES = 30          # rack not taking torque this long, after it had taken it on this torque stint
TOI_START_FRAMES = 150           # the EPAS takes up to 1.1 s to start after a fresh request (route data): wait longer
TOI_DROPOUT_WARN_FRAMES = 70     # still not taking torque this long after the release point: warn the driver
TOI_DROPOUT_WARN_HOLD_FRAMES = 300  # keep the warning up at least this long: it turns lateral off, which ends the torque
                                    # stint and would clear it the next frame (route 4440a486580ed7c6/00000038, 20 ms)

# Above this wheel angle the rack is saturated >75% of the time (route data); cap output so the
# controller can recover from saturation faster when geometry eases
HIGH_ANGLE_THRESHOLD_DEG = 90
HIGH_ANGLE_CAP_FRAC = 0.95

# angle-channel saturation warning: sustained frames where the model's commanded angle exceeds the
# deliverable envelope (tighter of the EPAS absolute limit and the VM lateral-accel limit) while
# genuinely turning -> the stock "Take Control / Turn Exceeds Steering Limit" alert. The torque
# controller's own saturation is discarded in angle mode, so the angle channel must judge this itself.
ANGLE_SAT_MIN_LAT_ACCEL = 1.0   # m/s^2, the "turning" gate (matches selfdrived)
ANGLE_SAT_FRAMES = 30           # ~0.3 s sustained before warning (100 Hz loop)

# make-before-break for a *predictable* forced angle->torque transition (low-speed threshold or the
# driver's force-torque toggle). The torque channel is rate-limited up from 0 at STEER_DELTA_UP and
# takes ~0.5s to reach the torque that holds the current curve; panda enforces the same limit, so we
# cannot warm-start it. Instead keep the EPAS angle servo holding the wheel (angle stays active) while
# torque ramps underneath it, then release angle once torque can carry the load. Without this the wheel
# is unsupported for the whole ramp and unwinds, then the ramping torque overshoots (the lateral jerk).
#
# Exit is by TORQUE ACHIEVED, not wall-clock: release angle once |apply_torque| reaches
# TORQUE_PREARM_EXIT_FRAC of the torque that holds the current curve. That fraction is relative, so it
# scales with curve sharpness and speed automatically - a sharp low-speed bend needs more torque and is
# allowed to ramp longer, a shallow one exits sooner. The frame cap is ONLY an absolute safety backstop
# so a stalled ramp (driver countering, TOI angle-limit blip) cannot pin the angle servo forever; it is
# sized to exceed the physical ramp time of the sharpest possible low-speed curve
# (0.85 * max STEER_MAX(385) / STEER_DELTA_UP(3) ~= 109 frames) with margin, so under a healthy ramp the
# fractional exit always fires first, on every curve. Do not tune the cap down to a curve-specific value
# - that reintroduces the exact speed/curve dependence this design removes.
TORQUE_PREARM_EXIT_FRAC = 0.85    # release angle once |apply_torque| >= this * |feedforward hold torque|
TORQUE_PREARM_MIN_HOLD = 20       # below this |hold torque| there is nothing to hold; switch immediately
TORQUE_PREARM_MAX_FRAMES = 150    # ~1.5s absolute backstop only; healthy ramps exit on EXIT_FRAC first
TORQUE_PREARM_STALL_FRAMES = 12   # consecutive no-new-peak frames that mark the torque ramp as stalled
TORQUE_PREARM_ABORT_LOCKOUT = 50  # frames to stay on angle after a stalled handoff before re-attempting


def apply_steer_angle_limits_vm(apply_angle: float, apply_angle_last: float, v_ego_raw: float, steering_angle: float,
                                lat_active: bool, limits, VM: VehicleModel) -> float:
  """opendbc's apply_steer_angle_limits_vm with the lateral-accel clip BEFORE the rate limit (upstream clips after).

  Rivian-local on purpose. The caller passes a look-ahead speed so the shrinking lateral-accel envelope is met by
  the rate limiter ramping the angle down; clipping last (upstream's order, shared with Tesla and BYD) can instead
  step the command by more than the panda's rate check allows when the envelope shrinks, and a refused 0x110
  leaves a counter gap that faults the EPAS (EacErrorCode 7). This is the order the angle harness has been driven
  on since the xnor port (c2c832419); kept here so lateral.py stays upstream's for every other car.
  """
  v_ego_raw = max(v_ego_raw, 1)

  # *** max lateral accel limit ***
  max_angle = get_max_angle_vm(v_ego_raw, VM, limits)
  new_apply_angle = np.clip(apply_angle, -max_angle, max_angle)

  # *** max lateral jerk limit ***
  max_angle_delta = get_max_angle_delta_vm(v_ego_raw, VM, limits)

  # prevent fault/low speed comfort
  max_angle_delta = min(max_angle_delta, limits.ANGLE_LIMITS.MAX_ANGLE_RATE)
  new_apply_angle = rate_limit(new_apply_angle, apply_angle_last, -max_angle_delta, max_angle_delta)

  # angle is current angle when inactive
  if not lat_active:
    new_apply_angle = steering_angle

  # prevent fault
  return float(np.clip(new_apply_angle, -limits.ANGLE_LIMITS.STEER_ANGLE_MAX, limits.ANGLE_LIMITS.STEER_ANGLE_MAX))


class _RateBudget:
  # sliding-window budget for the EPAS rate limit; history is CAN-quantized to 0.1 deg
  WINDOW_USER_FRAMES = 16
  WINDOW_TIME_S = 0.16

  def __init__(self):
    self.history = deque([0.0] * self.WINDOW_USER_FRAMES, maxlen=self.WINDOW_USER_FRAMES)

  def push(self, sent_angle: float) -> None:
    self.history.append(round(sent_angle * 10) / 10)

  def bounds(self, threshold_dps: float, margin: float):
    cmd_oldest = self.history[0]
    budget = threshold_dps * self.WINDOW_TIME_S * margin
    return cmd_oldest - budget, cmd_oldest + budget


def get_safety_CP():
  from opendbc.car.rivian.interface import CarInterface
  return CarInterface.get_non_essential_params("RIVIAN_R1")


class ExternalController:
  def __init__(self, CP, tune: SteerTune = STEER_TUNE_STOCK):
    self.CP = CP
    # torque cap and rates for the torque channel: the steering tune (steer_tune.py), stock unless the driver picked
    # one and the panda has the extended limits for this drive. Driver-override limits always stay stock. The angle
    # limiters below keep CCP.
    self.tune = tune
    self.torque_limits = SimpleNamespace(
      STEER_MAX=max(tune.lookup[1]), STEER_MAX_LOOKUP=tune.lookup,
      STEER_DELTA_UP=tune.delta_up, STEER_DELTA_DOWN=tune.delta_down,
      STEER_DRIVER_ALLOWANCE=CCP.STEER_DRIVER_ALLOWANCE, STEER_DRIVER_MULTIPLIER=CCP.STEER_DRIVER_MULTIPLIER,
      STEER_DRIVER_FACTOR=CCP.STEER_DRIVER_FACTOR)
    # extended tunes filter the requested torque at low speed (steer_tune.TORQUE_FILTER_RC); stock stays unfiltered
    self.torque_filter = FirstOrderFilter(0.0, TORQUE_FILTER_RC[1][0], DT_CTRL) if tune.extended else None
    self.steer_ratio = CP.steerRatio
    self.wheelbase = CP.wheelbase
    # Two vehicle models, deliberately.
    # VM tracks the learned plant (steer ratio, tire stiffness) from the live parameters and is used
    # ONLY to turn the model's desired curvature into a wheel angle - the same values, and the same
    # clamp, controlsd feeds its own VehicleModel, so the angle we command agrees with the curvature
    # the rest of the stack thinks it is asking for.
    # VM_safety is pinned to the nominal specs the panda safety model is built from, and EVERY limiter
    # below must stay on it. If our clamps drift off panda's fixed model, panda rejects the 0x110
    # frame, the EPAS sees a counter gap and faults AngleControlCntr (route c17ea97dc5472650/00000006
    # seg 3).
    # VM is built from the car's own CarParams, so an R1T gets its 3.45 m from the VIN. VM_safety never sees a VIN
    # and stays on the 3.08 m the panda uses.
    self.VM = VehicleModel(CP)
    self.VM_safety = VehicleModel(get_safety_CP())
    # without angle hardware this collapses to a plain torque controller: torque_active
    # is pinned while lateral is active and the angle channel never engages
    self.angle_supported = bool(CP.flags & RivianFlags.ANGLE_HARNESS)
    self.gen2 = bool(CP.flags & RivianFlags.GEN2)

    # hands-on
    self.wheel_touch_cnt = 0
    self.torsion_cnt = 0
    self.torsion_sign = 0
    self.hands_on = False
    # light-touch torsion presence, and how long we have been clear of both it and hands_on
    self.torsion_lpf = FirstOrderFilter(0.0, PRESENCE_LPF_RC, DT_CTRL)
    self.presence_cnt = 0
    self.presence_sign = 0
    self.presence_hold = 0
    self.hands_off_frames = 0

    # cooperative torque mode
    self.torque_active = False
    self.torque_active_frames = 0
    self.lat_active_last = False
    self.eac_dead_frames = 0
    # make-before-break: torque ramps up under a still-active angle command on a forced transition
    self.torque_prearm = False
    self.prearm_frames = 0
    self.prearm_torque_peak = 0     # highest |apply_torque| reached this handoff; stall = no new peak
    self.prearm_stall_frames = 0
    self.prearm_abort_lockout = 0
    # last-handoff telemetry for road-test triage (surface via logs / watch the rlog overlap)
    self.prearm_last_outcome = ""   # "reached" | "backstop" | "abort"
    self.prearm_last_hold = 0
    self.prearm_last_frames = 0
    self.prearm_last_peak = 0
    # driver-forced full-time torque: pin torque-only and never hand off to angle (set from a param
    # via CarController, resets each drive). Reuses the torque-only-hardware path, no new safety surface.
    self.force_torque = False
    # below the configured min angle speed: pin torque-only this frame (set from a param via
    # CarController). Same torque-only path as force_torque, no new safety surface.
    self.low_speed_force = False

    # angle command
    self.apply_angle_last = 0.0
    self.angle_active = False
    self.angle_saturated = False
    self.angle_sat_frames = 0
    self.rate_budget = _RateBudget()
    # vehicleParameters, pushed in from card each frame
    self.roll = 0.0
    self.angle_offset_deg = 0.0

    # cooperative torque
    self.apply_torque_last = 0   # rate-limiter memory; frozen through a blip
    self.torque_cmd = 0          # what actually goes on the wire (0 during a blip)
    self.torque_limited = 0      # this frame's limited torque, kept through a blip (dev's carOutput reports it)
    # decoupled from torque_active so a blip does not flip angle or feature mode
    self.toi_angle_limit_counter = 0
    self.toi_act_cmd = False     # sent into ACM_lkaActToi, low for 2 frames during a blip
    self.rt_limiter = TorqueRtLimiter()  # keeps requests inside the panda's real-time check
    self.torque_refused = False  # the panda refused a torque frame: it has zeroed its torque memory
    # releasing the TOI request to clear a latched EPAS ToiFlt
    self.toi_fault_frames = 0
    self.frames_since_refusal = TOI_CLEAR_QUIET_FRAMES
    self.toi_clear_frames = 0    # release frames still to send
    self.toi_clear_cooldown = 0
    # the EPAS not taking the torque we request, with or without ToiFlt
    self.toi_seen_active = False  # the EPAS has taken torque since the torque channel came on
    self.toi_inactive_frames = 0
    self.toi_dropout_warn = False  # releases have not brought it back: carstate reports a steering fault
    self.toi_dropout_warn_hold = 0

  def update(self, CS, lat_active: bool, actuators):
    self._update_hands_on(CS)
    desired_angle = math.degrees(self.VM.get_steer_from_curvature(-float(actuators.curvature), CS.out.vEgo, self.roll)) + self.angle_offset_deg
    self._update_torque_active(CS, lat_active, desired_angle, actuators)
    desired_lat_accel = float(actuators.curvature) * CS.out.vEgo ** 2
    self._update_angle(CS, lat_active, desired_angle, desired_lat_accel)
    self._update_torque(CS, actuators)

  def _update_wheel_touched(self, wheel_touched, wheel_touched_min_count):
    self.wheel_touch_cnt += 1 if wheel_touched else -1
    self.wheel_touch_cnt = int(np.clip(self.wheel_touch_cnt, 0, wheel_touched_min_count * 2 + 1))
    return self.wheel_touch_cnt > wheel_touched_min_count

  def _update_torsion(self, torque, torque_threshold, torsion_min_count):
    abs_torque = abs(torque)
    pressed = abs_torque > torque_threshold
    sign = int(np.sign(torque))
    # reset on sign flip, opposing torque applications shouldn't accumulate
    if pressed and self.torsion_sign and sign != self.torsion_sign:
      self.torsion_cnt = 0
    else:
      self.torsion_cnt += max(1, math.ceil(abs_torque / torque_threshold)) if pressed else -1
      self.torsion_cnt = int(np.clip(self.torsion_cnt, 0, torsion_min_count * 2 + 1))
    if pressed:
      self.torsion_sign = sign
    return self.torsion_cnt > torsion_min_count

  def _update_torsion_presence(self, torque):
    # "hands probably still there": a sustained, sign-consistent light torsion, latched for a second
    # after it goes away. Deliberately much more sensitive than _update_torsion - this only gates the
    # handback, it never enters torque mode or counts as a driver override.
    filtered = self.torsion_lpf.update(torque)
    sign = 1 if filtered > PRESENCE_TORQUE_THRESHOLD else -1 if filtered < -PRESENCE_TORQUE_THRESHOLD else 0
    self.presence_cnt = self.presence_cnt + 1 if sign != 0 and sign == self.presence_sign else int(sign != 0)
    self.presence_sign = sign
    if self.presence_cnt >= PRESENCE_MIN_FRAMES:
      self.presence_hold = PRESENCE_HOLD_FRAMES
    elif self.presence_hold > 0:
      self.presence_hold -= 1
    return self.presence_hold > 0

  def _update_hands_on(self, CS):
    # hands-on if any of: capacitive sensor, EPAS-side level, or torsion bar
    # GEN2 (2025+) has no SCCM_WheelTouch on the bus (carstate leaves it None)
    if not self.gen2 and CS.sccm_wheel_touch is not None:
      calibration = CS.sccm_wheel_touch["SCCM_WheelTouch_Calibration"]
      wheel_touch = self._update_wheel_touched(CS.sccm_wheel_touch["SCCM_WheelTouch_CapacitiveValue"] > calibration * 0.9, 25)
    else:
      wheel_touch = False
    torsion = self._update_torsion(CS.out.steeringTorque, 4.0, 9)
    self.hands_on = wheel_touch or torsion or CS.hands_on_level > 1
    presence = self._update_torsion_presence(CS.out.steeringTorque)
    # Deliberately never reset on engage, disengage or a switch between angle and torque: this is one
    # continuous stretch clear of hands, disengaged time included. A driver who was hands-off through a
    # disengage really has been hands-off. Taking the wheel zeroes it in the same frame, so the full
    # second always applies after real hand contact.
    self.hands_off_frames = 0 if (self.hands_on or presence) else self.hands_off_frames + 1

  def _reset_prearm(self):
    self.torque_prearm = False
    self.prearm_frames = 0
    self.prearm_torque_peak = 0
    self.prearm_stall_frames = 0

  def _end_prearm(self, outcome: str, hold_target: int):
    # record why the overlap ended so a road test can be triaged from the log
    self.prearm_last_outcome = outcome
    self.prearm_last_hold = hold_target
    self.prearm_last_frames = self.prearm_frames
    self.prearm_last_peak = self.prearm_torque_peak
    self._reset_prearm()

  def _update_torque_active(self, CS, lat_active: bool, desired_angle: float, actuators):
    self.torque_active_frames = self.torque_active_frames + 1 if self.torque_active else 0

    # torque-only hardware: no angle channel to fall back on, torque is the only lateral channel
    if not self.angle_supported:
      self.torque_active = lat_active
      self._reset_prearm()
      self.prearm_abort_lockout = 0
      self.eac_dead_frames = 0
      self.lat_active_last = lat_active
      return

    # driver forced full-time torque, or below the configured min angle speed: pin torque, but make
    # this a *make-before-break* handoff when the EPAS is actively holding an angle. Ramp torque up
    # under the still-active angle command (see _update_torque / _update_angle) and only release angle
    # once torque can carry the load, so the wheel is never left unsupported during the STEER_DELTA_UP
    # ramp. eac_dead_frames reset so a stale count doesn't bite when toggling back mid-drive.
    if self.force_torque or self.low_speed_force:
      self.eac_dead_frames = 0
      self.lat_active_last = lat_active
      if not lat_active:
        self.torque_active = False
        self._reset_prearm()
        self.prearm_abort_lockout = 0
        return
      if self.torque_active:
        self._reset_prearm()
        return
      # currently on angle. after a stalled handoff, stay on angle for the lockout before re-attempting
      if self.prearm_abort_lockout > 0:
        self.prearm_abort_lockout -= 1
        self._reset_prearm()
        return
      # decide whether to overlap (prearm) or switch immediately
      epas_holding = CS.eac_status == 2
      driver_took_over = self.hands_on and CS.out.steeringPressed
      steer_max = round(float(np.interp(CS.out.vEgoRaw, *self.torque_limits.STEER_MAX_LOOKUP)))
      hold_target = abs(int(round(float(actuators.torque) * steer_max)))
      if not epas_holding or driver_took_over or hold_target < TORQUE_PREARM_MIN_HOLD:
        # EPAS not holding (nothing to lose), driver already steering, or a near-straight wheel: switch now
        self.torque_active = True
        self._reset_prearm()
        return
      # overlap: torque ramps underneath the held angle
      self.torque_prearm = True
      self.prearm_frames += 1
      # track ramp progress: a new torque peak clears the stall count; no new peak = the ramp is stuck
      if abs(self.apply_torque_last) > self.prearm_torque_peak:
        self.prearm_torque_peak = abs(self.apply_torque_last)
        self.prearm_stall_frames = 0
      else:
        self.prearm_stall_frames += 1
      reached = abs(self.apply_torque_last) >= TORQUE_PREARM_EXIT_FRAC * hold_target
      stalled = self.prearm_stall_frames >= TORQUE_PREARM_STALL_FRAMES
      if reached:
        # bumpless: torque now carries the curve, release the angle servo. This is the exit on every
        # healthy ramp regardless of curve sharpness (relative threshold), not the frame cap.
        self.torque_active = True
        self._end_prearm("reached", hold_target)
      elif self.prearm_frames >= TORQUE_PREARM_MAX_FRAMES:
        # absolute backstop (~1.5s): cannot hold both channels forever. If the ramp stalled below the
        # hold torque, releasing angle now would reproduce the jerk, so ABORT back to angle (the servo
        # keeps holding the wheel) and lock out re-entry briefly; otherwise complete the switch. A stall
        # on a real curve should be rare (driver override is handled above).
        if stalled:
          self._end_prearm("abort", hold_target)
          self.prearm_abort_lockout = TORQUE_PREARM_ABORT_LOCKOUT
        else:
          self.torque_active = True
          self._end_prearm("backstop", hold_target)
      return

    # EPAS available and no published EacErrorCode
    epas_ready = CS.eac_status == 1 and CS.eac_error_code == 0
    # is the EPAS actually steering on angle
    eac_active = CS.eac_status == 2
    # how far the wheel is from the angle openpilot wants
    gap = abs(desired_angle - CS.out.steeringAngleDeg)

    if not lat_active:
      self.torque_active = False
    # enter torque the moment the driver touches the wheel, which is when the EPAS drops angle control
    elif self.hands_on and CS.out.steeringPressed:
      self.torque_active = True
    # EPAS lost angle and won't recover, torque re-arms it
    elif self.eac_dead_frames >= EAC_RECOVER_FRAMES:
      self.torque_active = True
    # fresh engage while EPAS is not ready yet
    elif not self.lat_active_last and not epas_ready:
      self.torque_active = True
    # hand back to angle once hands off and the wheel is settled near the commanded angle
    elif (self.torque_active and self.torque_active_frames >= MIN_TORQUE_FRAMES and
          self.hands_off_frames >= HANDS_OFF_EXIT_FRAMES and epas_ready):
      fw_max = float(np.interp(CS.out.vEgoRaw, EPAS_FW_MAX_ANGLE_BP, EPAS_FW_MAX_ANGLE_V)) * EPAS_FW_ANGLE_MARGIN
      # fw_max alone is 500 deg below 2.78 m/s, i.e. no constraint at all; cap it so a handback can
      # never happen mid-corner
      in_envelope = abs(CS.out.steeringAngleDeg) < min(fw_max, HANDOFF_MAX_ANGLE_DEG)
      # only once the wheel motion fits the EPAS rate budget
      thr_dps = float(np.interp(CS.out.vEgoRaw, EPAS_FW_RATE_BP, EPAS_FW_RATE_V)) * 100.0
      lo, hi = self.rate_budget.bounds(thr_dps, EPAS_FW_RATE_MARGIN)
      rate_settled = lo <= CS.out.steeringAngleDeg <= hi and abs(CS.out.steeringRateDeg) < UNWIND_HANDOFF_RATE
      if in_envelope and rate_settled and gap < HANDOFF_EXIT_DEG:
        self.torque_active = False

    # count consecutive frames we are trying to steer on angle but the EPAS EAC is not active
    if lat_active and not self.torque_active and not eac_active:
      self.eac_dead_frames += 1
    else:
      self.eac_dead_frames = 0

    self.lat_active_last = lat_active

  def _update_angle(self, CS, lat_active: bool, desired_angle: float, desired_lat_accel: float):
    self.angle_active = lat_active and not self.torque_active

    apply_angle = desired_angle
    saturated = False

    # use future v_ego so the jerk limit ramps the angle down before the lat-accel envelope shrinks
    v_lookahead = max(CS.out.vEgoRaw + max(CS.out.aEgo, 0.0), 1.0)
    apply_angle = apply_steer_angle_limits_vm(apply_angle, self.apply_angle_last, v_lookahead,
                                              CS.out.steeringAngleDeg, self.angle_active, CCP, self.VM_safety)

    if self.angle_active:
      # EPAS absolute envelope
      fw_max = float(np.interp(CS.out.vEgoRaw, EPAS_FW_MAX_ANGLE_BP, EPAS_FW_MAX_ANGLE_V)) * EPAS_FW_ANGLE_MARGIN
      # deliverable steady-state angle is the tighter of the EPAS absolute limit and the VM lateral-
      # accel limit (the latter binds above ~8 m/s and is what the panda enforces). Commanding past it
      # while genuinely turning means the wheel can't reach the model's line -> saturation.
      angle_max = min(fw_max, get_max_angle_vm(max(CS.out.vEgoRaw, 1.0), self.VM_safety, CCP))
      turning = abs(desired_lat_accel) > ANGLE_SAT_MIN_LAT_ACCEL
      saturated = turning and abs(desired_angle) > angle_max
      apply_angle = float(np.clip(apply_angle, -fw_max, fw_max))

      # EPAS windowed rate budget
      thr_dps = float(np.interp(CS.out.vEgoRaw, EPAS_FW_RATE_BP, EPAS_FW_RATE_V)) * 100.0
      lo, hi = self.rate_budget.bounds(thr_dps, EPAS_FW_RATE_MARGIN)
      apply_angle = float(np.clip(apply_angle, lo, hi))

      # panda's per-frame jerk limit
      step = get_max_angle_delta_vm(max(CS.out.vEgoRaw, 1.0), self.VM_safety, CCP) * PANDA_STEP_MARGIN
      apply_angle = float(np.clip(apply_angle, self.apply_angle_last - step, self.apply_angle_last + step))

    # debounce so a transient clamp/slew doesn't warn; counter resets whenever not saturated
    # (includes angle inactive and a handoff to the torque channel)
    self.angle_sat_frames = self.angle_sat_frames + 1 if saturated else 0
    self.angle_saturated = self.angle_sat_frames >= ANGLE_SAT_FRAMES

    self.apply_angle_last = apply_angle
    self.rate_budget.push(apply_angle)

  def notify_torque_refused(self):
    """The panda refused a 0x120 frame (echoed back on bus 192). On a refusal it zeroes its rate-limit and
    real-time memory, and refuses every request that is not within one rate step of zero, so the request must
    restart from zero or the refusals never end."""
    self.torque_refused = True

  def _update_toi_dropout(self, CS) -> bool:
    """True once the EPAS has not been taking the torque we request for long enough to release the request."""
    rack_active = getattr(CS, "toi_active", True)
    self.toi_seen_active = self.toi_seen_active or rack_active
    # the eac_status clause is angle-only: on a base truck the stock EPAS's EPAS_EacStatus is
    # unvalidated (the 0x390 rx-check risk in PLAN.md), and dropout counting must match dev exactly
    if rack_active or not self.torque_active or (self.angle_supported and getattr(CS, "eac_status", 0) == 2):
      self.toi_inactive_frames = 0
    elif self.toi_act_cmd:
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
    # the warning outlives the torque stint it was raised in, and clears early only once the EPAS takes torque again
    self.toi_dropout_warn = self.toi_dropout_warn_hold > 0
    self.toi_dropout_warn_hold = max(self.toi_dropout_warn_hold - 1, 0)

  def _toi_clear_release(self, CS, toi_act: bool) -> bool:
    """True on the frames where the TOI request must be released to clear a latched EPAS ToiFlt, or to re-arm an EPAS
    that stopped taking torque without one. The release goes out as a blip (torque 0, request low), which the panda
    accepts at any time: it is not a steer_req mismatch."""
    self.toi_fault_frames = self.toi_fault_frames + 1 if getattr(CS, "toi_fault", False) else 0
    self.toi_clear_cooldown = max(self.toi_clear_cooldown - 1, 0)
    dropout = self._update_toi_dropout(CS)
    if (self.toi_clear_frames == 0 and self.toi_clear_cooldown == 0 and (self.toi_fault_frames >= TOI_CLEAR_LATCH_FRAMES or dropout) and
        self.frames_since_refusal >= TOI_CLEAR_QUIET_FRAMES and toi_act and
        self.rt_limiter.frames_since_blip >= TOI_CLEAR_BLIP_GAP_FRAMES):
      self.toi_clear_frames = TOI_BLIP_FRAMES
      self.toi_clear_cooldown = TOI_CLEAR_RETRY_FRAMES
      # the release also serves the high-angle blip, so restart that count: the next one is a full interval away
      self.toi_angle_limit_counter = 0
    if self.toi_clear_frames > 0:
      self.toi_clear_frames -= 1
      return True
    return False

  def _update_torque(self, CS, actuators):
    # dev's refusal bookkeeping runs every frame, lateral state or not (it sat at the top of dev's
    # CarController.update): a refused frame restarts the refusal counter and zeroes the rate-limiter
    # memory, every other frame ages the counter toward the ToiFlt/dropout release condition. Gating
    # it on the torque channel being active diverged from dev on base trucks: a refusal followed by a
    # lateral gap - exactly what a latched ToiFlt causes - left the counter young here and aged in
    # dev, so the release fired later than dev's after re-engagement.
    if self.torque_refused:
      self.apply_torque_last = 0
      self.rt_limiter.refused()
      self.torque_refused = False
      self.frames_since_refusal = 0
    else:
      self.frames_since_refusal = min(self.frames_since_refusal + 1, TOI_CLEAR_QUIET_FRAMES)

    if not (self.torque_active or self.torque_prearm):
      if self.torque_filter is not None:
        self.torque_filter.x = 0.0  # re-engage from neutral, no transient
      self.apply_torque_last = 0
      self.torque_cmd = 0
      self.torque_limited = 0
      self.toi_act_cmd = False
      self.toi_angle_limit_counter = 0
      self.rt_limiter.reset()
      self.toi_fault_frames = 0
      self.toi_clear_frames = 0
      self.toi_clear_cooldown = 0
      self.toi_seen_active = False
      self.toi_inactive_frames = 0
      self._count_down_toi_dropout_warn()
      return

    v_ego = CS.out.vEgoRaw
    steer_max = round(float(np.interp(v_ego, *self.torque_limits.STEER_MAX_LOOKUP)))
    desired = float(actuators.torque)
    if self.torque_filter is not None:
      self.torque_filter.update_alpha(float(np.interp(v_ego, *TORQUE_FILTER_RC)))
      desired = self.torque_filter.update(desired)
    new_torque = int(round(desired * steer_max))
    apply_torque = apply_driver_steer_torque_limits(new_torque, self.apply_torque_last,
                                                    CS.out.steeringTorque, self.torque_limits, steer_max)

    if abs(CS.out.steeringAngleDeg) > HIGH_ANGLE_THRESHOLD_DEG:
      cap = int(round(steer_max * HIGH_ANGLE_CAP_FRAC))
      apply_torque = max(-cap, min(cap, apply_torque))
    apply_torque = self.rt_limiter.limit(apply_torque)
    # dev reports this limited value in carOutput even on blip frames (the wire carries 0);
    # base trucks must match dev, so it survives the blip here
    self.torque_limited = apply_torque

    # blip the TOI request when held at high angle so the EPAS does not latch ToiFlt.
    # apply_torque_last is FROZEN through the blip so torque resumes at the pre-blip value
    # (no assist sawtooth); the panda holds last torque for its rate limit through a
    # tolerated steer_req cut, so the resume passes safety (dev-shipped behavior).
    self.toi_angle_limit_counter, toi_act = common_fault_avoidance(
      abs(CS.out.steeringAngleDeg) >= TOI_MAX_ANGLE_DEG, self.torque_active or self.torque_prearm,
      self.toi_angle_limit_counter, TOI_MAX_ANGLE_FRAMES, TOI_BLIP_FRAMES)
    if self._toi_clear_release(CS, toi_act):
      toi_act = False
    self.toi_act_cmd = toi_act
    if toi_act:
      self.apply_torque_last = apply_torque
      self.torque_cmd = apply_torque
      self.rt_limiter.sent(apply_torque)
    else:
      self.torque_cmd = 0
      self.rt_limiter.blip()

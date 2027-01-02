"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
from enum import StrEnum

from opendbc.car import Bus, structs
from opendbc.can.parser import CANParser
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.rivian.values import DBC
from opendbc.safety import ALTERNATIVE_EXPERIENCE
from opendbc.sunnypilot.car.rivian.acc_fault_recorder import AccFaultRecorder
from opendbc.sunnypilot.car.rivian.values import MAX_SET_SPEED, MIN_SET_SPEED, RivianFlagsSP, max_cruise_speed

ButtonType = structs.CarState.ButtonEvent.Type


class CarStateExt:
  def __init__(self, CP: structs.CarParams, CP_SP: structs.CarParamsSP):
    self.CP = CP
    self.CP_SP = CP_SP

    self.set_speed = 10
    self.increase_button = False
    self.decrease_button = False
    self.distance_button = 0
    self.increase_counter = 0
    self.decrease_counter = 0
    self.vdm_user_adas_request = 0
    self._lkas_pending = False
    self.acc_fault_recorder = AccFaultRecorder()
    # lazy openpilot import: opendbc must stay importable standalone (safety test suite)
    from openpilot.common.params import Params

    params = Params()
    self._resume_enabled: bool = params.get_bool("RivianResumeEnabled")
    self.last_active_set_speed: float | None = None
    self._prev_cruise_enabled: bool = False
    self._resume_eligible: bool = False
    self._resume_acc_counter: int = 0
    self._prev_stalk_down2: bool = False
    self._prev_stalk_down: bool = False
    self._frames_since_acc_on: int = 0

    # A short press acts on release, so holding the button no longer also nudges the speed by one.
    self._increase_long_pressed: bool = False
    self._decrease_long_pressed: bool = False
    # Shifts the grid a long press snaps to, so it can land on the numbers the driver actually wants.
    self.cruise_button_offset = max(0, min(6, params.get("RivianCruiseButtonOffset", return_default=True)))
    # Without the kit: the driver's own top speed (Maximum Cruise Speed setting), 0 = none.
    self.max_set_speed = MAX_SET_SPEED
    if not (CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE):
      self.max_set_speed = max_cruise_speed(params.get("RivianMaxCruiseSpeed", return_default=True), params.get_bool("IsMetric"))

    # What the driver actually sees on the speedometer, mirrored from speed_renderer.py, so the set
    # speed can be snapped to that number rather than to the dash cluster's own.
    self._params = params
    self._speed_pref_counter = 0
    # the comma 4 speedometer always shows the cluster speed, whatever Always Display True Speed says
    try:
      from openpilot.common.hardware import HARDWARE
      self._shows_true_speed_setting = HARDWARE.get_device_type() != "mici"
    except ImportError:  # opendbc on its own (its test suite): no device to ask
      self._shows_true_speed_setting = True
    self._refresh_speed_prefs()

  def _refresh_speed_prefs(self) -> None:
    self._true_v_ego_ui = self._shows_true_speed_setting and self._params.get_bool("TrueVEgoUI")
    self._live_speed_correction = self._params.get_bool("SPLiveSpeedCorrectionEnabled")
    raw_spd = self._params.get("SPCruiseSpeedOffset", return_default=True)
    self.cruise_speed_offset_ms = max(-5, min(5, raw_spd)) * CV.KPH_TO_MS

  def _display_reference_speed(self, ret: structs.CarState) -> float:
    # The number on the speedometer (see speed_renderer.py), which is what the driver is aiming at.
    if not self._true_v_ego_ui:
      return ret.vEgoCluster
    if self._live_speed_correction:
      return max(0.0, ret.vEgo - self.cruise_speed_offset_ms)
    return ret.vEgo

  def update_stalk_controls(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> list:
    cp = can_parsers[Bus.pt]
    vdm = int(cp.vl["VDM_AdasSts"]["VDM_UserAdasRequest"])

    button_events = []

    # Emit the deferred lkas event only if the current frame is not UP_2.
    # This 1-frame lookahead prevents the CAN transition through UP_1 on the
    # way to UP_2 from accidentally engaging or changing MADS state.
    if self._lkas_pending:
      if vdm != 2:
        button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.lkas))
      self._lkas_pending = False

    # UP_1 rising edge (from IDLE or DOWN only, not from UP_2 release).
    # In DISENGAGE mode with ACC active, suppress: UP_1 cancels Rivian ACC natively
    # and pcmDisable is stripped by mads.update_events(), leaving MADS in Mode B.
    # Generating lkas here would also fire manualSteeringRequired and kill MADS.
    # The brake mode comes from alternativeExperience, which card sets after this object is built.
    disengage_on_brake = bool(self.CP.alternativeExperience & ALTERNATIVE_EXPERIENCE.MADS_DISENGAGE_LATERAL_ON_BRAKE)
    if vdm == 1 and self.vdm_user_adas_request not in (1, 2):
      if not (disengage_on_brake and ret.cruiseState.enabled):
        self._lkas_pending = True

    # Signal UP_2 state via altButton2 so car_specific.py can fire lkasDisable
    # and suppress pcmEnable. UP_2 disengages ACC; without this, MADS can persist
    # in Mode B (lateral only) after ACC cancels.
    if vdm == 2 and self.vdm_user_adas_request != 2:
      button_events.append(structs.CarState.ButtonEvent(pressed=True, type=ButtonType.altButton2))
    elif vdm != 2 and self.vdm_user_adas_request == 2:
      button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.altButton2))

    self.vdm_user_adas_request = vdm
    return button_events

  def update_set_speed(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> list:
    """openpilot longitudinal set speed. The cruise stalk is on the powertrain bus, so it sets the speed on every
    harness; the wheel +/- buttons, the distance scroll wheel and the blind-spot signals are on the longitudinal
    kit's extra bus and only exist with the kit. Without this, a comma-harness truck had no set speed at all and
    cruised toward the 90 mph maximum whenever nothing else (a lead, a curve, Speed Limit Assist) held it back."""
    button_events = []
    has_kit = bool(self.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE)

    if self.CP.openpilotLongitudinalControl:
      # pick up a display preference changed while parked without needing a new drive
      self._speed_pref_counter += 1
      if self._speed_pref_counter >= 100:  # ~1 s at the 100 Hz car loop
        self._speed_pref_counter = 0
        self._refresh_speed_prefs()

      if has_kit:
        button_events.extend(self._update_wheel_buttons(can_parsers))
      self._update_stalk_set_speed(ret, can_parsers[Bus.pt])

      self.set_speed = max(MIN_SET_SPEED, min(self.set_speed, self.max_set_speed))
      ret.cruiseState.speed = self.set_speed

    if has_kit:
      cp_park = can_parsers[Bus.alt]
      ret.leftBlindspot = cp_park.vl["BSM_BlindSpotIndicator_Fwd"]["BSM_BlindSpotIndicator_Left"] != 0
      ret.rightBlindspot = cp_park.vl["BSM_BlindSpotIndicator_Fwd"]["BSM_BlindSpotIndicator_Right"] != 0

    return button_events

  def _update_wheel_buttons(self, can_parsers: dict[StrEnum, CANParser]) -> list:
    # Longitudinal kit only: the steering-wheel speed buttons and distance scroll wheel (alt bus).
    cp_park = can_parsers[Bus.alt]
    cp_adas = can_parsers[Bus.adas]
    button_events = []

    prev_increase_button = self.increase_button
    prev_decrease_button = self.decrease_button

    # distance scroll wheel
    right_scroll = cp_park.vl["WheelButtons_Fwd"]["RightButton_Scroll"]
    if right_scroll != 255:
      if self.distance_button != right_scroll:
        button_events.append(structs.CarState.ButtonEvent(pressed=False, type=ButtonType.gapAdjustCruise))
      self.distance_button = right_scroll

    # button logic for set-speed
    self.increase_button = cp_park.vl["WheelButtons_Fwd"]["RightButton_RightClick"] == 2
    self.decrease_button = cp_park.vl["WheelButtons_Fwd"]["RightButton_LeftClick"] == 2

    self.increase_counter = self.increase_counter + 1 if self.increase_button else 0
    self.decrease_counter = self.decrease_counter + 1 if self.decrease_button else 0

    metric = cp_adas.vl["Cluster"]["Cluster_Unit"] == 0
    conversion = CV.KPH_TO_MS if metric else CV.MPH_TO_MS
    long_press_step = 10.0 if metric else 5.0
    set_speed_converted = self.set_speed * (CV.MS_TO_KPH if metric else CV.MS_TO_MPH)

    offset = self.cruise_button_offset
    if self.increase_button:
      if self.increase_counter % 66 == 0:
        self._increase_long_pressed = True
        self.set_speed = (int(math.ceil((set_speed_converted + 1 - offset) / long_press_step)) * long_press_step + offset) * conversion
    elif prev_increase_button:
      # trailing edge: a press that never became a long press is the single-step press
      if not self._increase_long_pressed:
        self.set_speed += conversion
      self._increase_long_pressed = False

    if self.decrease_button:
      if self.decrease_counter % 66 == 0:
        self._decrease_long_pressed = True
        self.set_speed = (int(math.floor((set_speed_converted - 1 - offset) / long_press_step)) * long_press_step + offset) * conversion
    elif prev_decrease_button:
      if not self._decrease_long_pressed:
        self.set_speed -= conversion
      self._decrease_long_pressed = False

    return button_events

  def _update_stalk_set_speed(self, ret: structs.CarState, cp: CANParser) -> None:
    # Every harness: engaging sets the current speed, a stalk-down tap raises it to the current speed, Resume
    # restores the last one.
    # VDM_UserAdasRequest: 0=IDLE, 1=UP_1, 2=UP_2, 3=DOWN_1, 4=DOWN_2
    vdm_request = int(cp.vl["VDM_AdasSts"]["VDM_UserAdasRequest"])
    stalk_down2 = vdm_request == 4
    stalk_down = vdm_request in (3, 4)

    # Save set speed on ACC deactivation (before vEgoCluster reset so value is intact)
    if self._resume_enabled:
      if self._prev_cruise_enabled and not ret.cruiseState.enabled:
        self.last_active_set_speed = self.set_speed
        self._resume_eligible = False
        self._resume_acc_counter = 0

    # Arm resume only on ACC rising edge while DOWN_2 is held
    if self._resume_enabled:
      if not self._prev_cruise_enabled and ret.cruiseState.enabled and stalk_down2:
        self._resume_eligible = True
      # Also arm on DOWN_2 rising edge within ~100ms of ACC activation: handles the case
      # where the stalk transitions through DOWN_1 before reaching DOWN_2 (~40-50ms delay
      # observed in logs), so ACC activates while the stalk is still in DOWN_1 detent.
      elif (ret.cruiseState.enabled and not self._prev_stalk_down2 and stalk_down2
            and not self._resume_eligible and self._frames_since_acc_on < 10):
        self._resume_eligible = True
      # Also arm on first DOWN_2 press while ACC is on and speed is below minimum: handles
      # stop-and-go where ACC has been engaged continuously (frames_since_acc_on > 10) and
      # the driver presses DOWN_2 to resume to a previously set higher speed.
      elif (ret.cruiseState.enabled and not self._prev_stalk_down2 and stalk_down2
            and ret.vEgoCluster < MIN_SET_SPEED and not self._resume_eligible):
        self._resume_eligible = True

    if not ret.cruiseState.enabled:
      self.set_speed = self._display_reference_speed(ret)

    if stalk_down and not self._prev_stalk_down and not self._resume_eligible:
      # Mimic Rivian ACC: tapping stalk down snaps set speed to current speed (never decreases)
      self.set_speed = max(self.set_speed, self._display_reference_speed(ret))

    self._prev_cruise_enabled = ret.cruiseState.enabled
    self._prev_stalk_down2 = stalk_down2
    self._prev_stalk_down = stalk_down
    self._frames_since_acc_on = (self._frames_since_acc_on + 1) if ret.cruiseState.enabled else 0

    # Resume: count consecutive frames where ACC is on and DOWN_2 is held after arming
    if self._resume_enabled and self._resume_eligible and ret.cruiseState.enabled and stalk_down2:
      self._resume_acc_counter += 1
    else:
      self._resume_acc_counter = 0

    if self._resume_acc_counter == 50 and self.last_active_set_speed is not None:
      self.set_speed = self.last_active_set_speed
      # Forget the remembered speed so a later DOWN_2 hold in the same ACC session cannot
      # re-resume to a stale value; only a fresh ACC deactivation re-stashes a set speed.
      self.last_active_set_speed = None
      self._resume_eligible = False
      self._resume_acc_counter = 0

  def update_ext(self, ret: structs.CarState, can_parsers: dict[StrEnum, CANParser]) -> None:
    button_events = []

    button_events.extend(self.update_set_speed(ret, can_parsers))

    # Watch the ACC command and response channel so a cruise fault leaves a readable record.
    # Silent on a healthy drive; see acc_fault_recorder.py for what it emits and why.
    self.acc_fault_recorder.update(ret, can_parsers[Bus.pt], can_parsers[Bus.cam])

    # The MADS stalk is part of "Use enhanced Rivian MADS". Off, MADS is stock: no stalk toggle.
    if self.CP_SP.flags & RivianFlagsSP.ENHANCED_MADS:
      button_events.extend(self.update_stalk_controls(ret, can_parsers))
    ret.buttonEvents = button_events

  @staticmethod
  def get_parser(CP, CP_SP) -> dict[StrEnum, CANParser]:
    messages = {}

    if CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE:
      messages[Bus.alt] = CANParser(DBC[CP.carFingerprint][Bus.alt], [], 1)

    return messages

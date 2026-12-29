"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from enum import IntEnum

from openpilot.common.constants import CV
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP, max_cruise_speed

from openpilot.selfdrive.ui.sunnypilot.layouts.settings.cruise_sub_layouts.speed_limit_settings import SpeedLimitSettingsLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.multilang import tr, tr_noop
from openpilot.system.ui.sunnypilot.widgets.list_view import toggle_item_sp, option_item_sp, simple_button_item_sp
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.scroller_tici import Scroller


class PanelType(IntEnum):
  CRUISE = 0
  SLA = 1


ICBM_DESC = tr_noop("When enabled, sunnypilot will attempt to manage the built-in cruise control buttons " +
                    "by emulating button presses for limited longitudinal control.")
ICMB_UNAVAILABLE = tr_noop("Intelligent Cruise Button Management is currently unavailable on this platform.")
ICMB_UNAVAILABLE_LONG_AVAILABLE = tr_noop("Disable the sunnypilot Longitudinal Control (alpha) toggle to allow Intelligent Cruise Button Management.")
ICMB_UNAVAILABLE_LONG_UNAVAILABLE = tr_noop("sunnypilot Longitudinal Control is the default longitudinal control for this platform.")

ACC_ENABLED_DESCRIPTION = tr_noop("Enable custom Short & Long press increments for cruise speed increase/decrease.")
ACC_NOLONG_DESCRIPTION = tr_noop("This feature can only be used with sunnypilot longitudinal control enabled.")
ACC_PCMCRUISE_DISABLED_DESCRIPTION = tr_noop("This feature is not supported on this platform due to vehicle limitations.")
ONROAD_ONLY_DESCRIPTION = tr_noop("Start the vehicle to check vehicle compatibility.")


def _stop_distance_label(v: int) -> str:
  return f"{v / 10:.1f}m"


def _rivian_button_offset_label(v: int) -> str:
  if v == 0:
    return tr("Default")
  return str(v)


def _rivian_max_speed_label(v: int) -> str:
  if v <= 0:
    return tr("Off")
  # the speed actually used: the setting is in the units shown, kept within 20 to 85 mph
  ms = max_cruise_speed(v, ui_state.is_metric)
  return f"{round(ms * CV.MS_TO_KPH)} km/h" if ui_state.is_metric else f"{round(ms * CV.MS_TO_MPH)} mph"


def _cruise_speed_offset_label(v: int) -> str:
  # the offset is learned and stored in whole km/h; on an imperial car show the mph it amounts to as well
  if v == 0:
    return tr("Default")
  if ui_state.is_metric:
    return f"{v:+d} km/h"
  return f"{v:+d} km/h ({v * CV.KPH_TO_MPH:+.1f} mph)"


def _percent_label(v: int) -> str:
  return f"{v}%"


def _mph_label(v: int) -> str:
  # stored in mph; shown in km/h when metric is on
  return f"{round(v * CV.MPH_TO_KPH)} km/h" if ui_state.is_metric else f"{v} mph"


def _speed_boost_label(v: int) -> str:
  if v == 0:
    return tr("Off")
  return f"+{v}%"


def _t_follow_offset_label(v: int) -> str:
  if v == 0:
    return tr("Default")
  return f"+{v}%" if v > 0 else f"{v}%"


class CruiseLayout(Widget):
  def __init__(self):
    super().__init__()
    self._current_panel = PanelType.CRUISE
    self._speed_limit_layout = SpeedLimitSettingsLayout(lambda: self._set_current_panel(PanelType.CRUISE))

    items = self._initialize_items()
    self._scroller = Scroller(items, line_separator=True, spacing=0)

  def _initialize_items(self):

    self.icbm_toggle = toggle_item_sp(
      title=tr("Intelligent Cruise Button Management (ICBM) (Alpha)"),
      description="",
      param="IntelligentCruiseButtonManagement")

    self.scc_v_toggle = toggle_item_sp(
      title=tr("Smart Cruise Control - Vision"),
      description=tr("Use vision path predictions to estimate the appropriate speed to drive through turns ahead."),
      param="SmartCruiseControlVision")

    self.scc_m_toggle = toggle_item_sp(
      title=tr("Smart Cruise Control - Map"),
      description=tr("Use map data to estimate the appropriate speed to drive through turns ahead."),
      param="SmartCruiseControlMap")

    self.curve_speed_toggle = toggle_item_sp(
      title=tr("Curve Speed Control"),
      description=tr("Slow down ahead of curves and power smoothly through them, keeping cornering within the " +
                     "steering's limits. Uses the vision path; no map data required."),
      param="CurveSpeedControl")

    self.model_controls_speed_toggle = toggle_item_sp(
      title=tr("Use Legacy (Chill) Speed Control"),
      # Keep a literal so the AST translation extractor sees the complete message.
      # A callable, re-read each frame, so the tap speed follows the metric setting.
      description=lambda: tr('Off (default): the driving model can slow the car below the set speed, as in Experimental Mode. On: cruise holds the set speed and slows only for a lead car, like the old Chill mode. With it on the car will not slow for stop lights, stop signs or curves; turn on Curve Speed Control for curves. Can only be changed here while parked. While driving above {speed}, tap the MAX box to switch it; the set speed shows light blue while it is on.').format(speed="30 km/h" if ui_state.is_metric else "20 mph"),  # noqa: E501
      param="LegacySpeedControl")

    self.speed_boost_option = option_item_sp(
      title=tr("Model Speed Boost"),
      description=tr('The driving model still picks the speed and every slowdown; this makes it cruise that much faster than it would on its own. Your set speed stays the maximum. The boost builds up over a few seconds between the minimum and maximum speeds below (default 20-80 mph), eases off ahead of curves and slowdowns, and drops right away for a car ahead or a stop. Off with Legacy (Chill) Speed Control. Can be changed while driving.'),  # noqa: E501
      param="ModelSpeedBoost",
      min_value=0,
      max_value=20,
      value_change_step=5,
      label_callback=_speed_boost_label,
      inline=True)

    self.speed_boost_min_speed = option_item_sp(
      title=tr("Speed Boost: Minimum Speed"),
      description=tr("No boost below this speed; the boost eases off as you slow past it. Default 20 mph (32 km/h). " +
                     "Value is in mph; shown in km/h when metric is active."),
      param="ModelSpeedBoostMinSpeed",
      min_value=0,
      max_value=60,
      value_change_step=5,
      label_callback=_mph_label,
      inline=True)

    self.speed_boost_max_speed = option_item_sp(
      title=tr("Speed Boost: Maximum Speed"),
      description=tr("No boost above this speed: the boosted speed never goes past it, and the boost eases off if the " +
                     "model itself goes faster. Default 80 mph (129 km/h). Value is in mph; shown in km/h when metric is active."),
      param="ModelSpeedBoostMaxSpeed",
      min_value=30,
      max_value=100,
      value_change_step=5,
      label_callback=_mph_label,
      inline=True)

    self.custom_acc_toggle = toggle_item_sp(
      title=tr("Custom ACC Speed Increments"),
      description="",
      param="CustomAccIncrementsEnabled",
      callback=self._on_custom_acc_toggle)

    self.custom_acc_short_increment = option_item_sp(
      title=tr("Short Press Increment"),
      param="CustomAccShortPressIncrement",
      min_value=1, max_value=10, value_change_step=1,
      inline=True)

    self.custom_acc_long_increment = option_item_sp(
      title=tr("Long Press Increment"),
      param="CustomAccLongPressIncrement",
      value_map={1: 1, 2: 5, 3: 10},
      min_value=1, max_value=3, value_change_step=1,
      inline=True)

    self.stop_distance_option = option_item_sp(
      title=tr("Minimum Stop Distance"),
      description=tr("Gap behind a stopped lead car (4.5 to 6.0 m). Default 6.0 m. " +
                     "Only active when cruise set speed is 50 kph / 31 mph or below; " +
                     "reverts to 6.0 m above that speed. " +
                     "Takes effect after changing from OffRoad to OnRoad."),
      param="SPStopDistance",
      min_value=45,
      max_value=60,
      value_change_step=5,
      label_callback=_stop_distance_label,
      on_value_changed=self._on_stop_distance_changed,
      inline=True)

    self.stop_distance_personality = toggle_item_sp(
      title=tr("Link Stop Distance to Personality"),
      description=tr("When enabled, and while the reduced stop distance is active: " +
                     "Aggressive uses the minimum distance; Standard uses the midpoint; " +
                     "Relaxed always uses 6.0 m."),
      param="SPStopDistancePersonality")

    self.following_time_offset = option_item_sp(
      title=tr("Following Distance Offset"),
      description=tr("Scales the time-gap to the lead car across all personality modes. " +
                     "Negative = follow closer; positive = follow further. " +
                     "Takes effect after changing from OffRoad to OnRoad."),
      param="SPFollowingTimeOffset",
      min_value=-20,
      max_value=20,
      value_change_step=5,
      label_callback=_t_follow_offset_label,
      inline=True)

    self.live_speed_correction_toggle = toggle_item_sp(
      title=tr("Live Learning Speed Correction"),
      description=tr("Let the car learn how far its wheel speed drifts from GPS, and aim the cruise " +
                     "set speed at the GPS figure. Also corrects the Always Display True Speed readout. " +
                     "Takes effect after changing from OffRoad to OnRoad."),
      param="SPLiveSpeedCorrectionEnabled",
      callback=self._on_live_speed_correction_toggle)

    self.cruise_speed_offset = option_item_sp(
      title=tr("Speed Correction Offset"),
      description="",
      param="SPCruiseSpeedOffset",
      min_value=-5,
      max_value=5,
      value_change_step=1,
      label_callback=_cruise_speed_offset_label,
      inline=True)

    self.rivian_button_offset = option_item_sp(
      title=tr("Rivian: Cruise Button Offset"),
      description="",
      param="RivianCruiseButtonOffset",
      min_value=0,
      max_value=6,
      value_change_step=1,
      label_callback=_rivian_button_offset_label,
      inline=True)

    self.rivian_max_speed = option_item_sp(
      title=tr("Rivian: Maximum Cruise Speed"),
      description=tr("For Rivians without the longitudinal kit. The truck never cruises above this speed, " +
                     "whatever the speed limit, your offset or the stalk asks for: useful when towing. " +
                     "Engaging above it brings the truck down to it. Speed Limit Assist still slows for lower limits. " +
                     "Off changes nothing. The number is in km/h or mph, whichever the device shows, so check it after switching units. " +
                     "Takes effect after changing from OffRoad to OnRoad."),
      param="RivianMaxCruiseSpeed",
      min_value=0,
      max_value=140,
      value_change_step=5,
      label_callback=_rivian_max_speed_label,
      inline=True)

    self.lead_sensitivity_toggle = toggle_item_sp(
      title=tr("Custom Lead Sensitivity"),
      description=tr("Adjust when sunnypilot starts following a car ahead, and how steady that lead stays. " +
                     "When off, sunnypilot uses its standard lead detection and the settings below are ignored."),
      param="CustomLeadSensitivity",
      callback=self._on_lead_sensitivity_toggle)

    self.camera_lead_confidence = option_item_sp(
      title=tr("Camera-only Lead Confidence"),
      description=tr("How sure the camera must be to follow a car the radar doesn't confirm. " +
                     "Lower values pick up cars sooner but can admit false leads. Default 50%."),
      param="CameraLeadConfidence",
      min_value=25, max_value=50, value_change_step=5,
      label_callback=_percent_label,
      inline=True)

    self.radar_lead_confidence = option_item_sp(
      title=tr("Radar-matched Lead Confidence"),
      description=tr("How sure the camera must be before sunnypilot tries to confirm a car with radar. " +
                     "Lower values get radar distance and speed sooner. " +
                     "Keep at or below Camera-only Lead Confidence. Default 50%."),
      param="RadarLeadConfidence",
      min_value=25, max_value=50, value_change_step=5,
      label_callback=_percent_label,
      inline=True)

    self.smooth_lead_handoffs = toggle_item_sp(
      title=tr("Smooth Lead Handoffs"),
      description=tr("Keep the same car steady as the lead when sunnypilot switches between radar and camera, " +
                     "or the car briefly drops out. Changes that mean more room are eased in; " +
                     "closer or slower always applies at once. Default on."),
      param="SmoothLeadHandoffs")

    self.ignore_radar_ghosts = toggle_item_sp(
      title=tr("Ignore Stationary Radar Ghosts"),
      description=tr("Don't treat a standing-still radar point, like a guardrail on a ramp or curve, " +
                     "as the car ahead while the camera sees that car moving. " +
                     "A car the camera sees braking hard is still taken from the radar. Default on."),
      param="IgnoreStationaryRadarGhosts")

    self.sla_settings_button = simple_button_item_sp(
      button_text=lambda: tr("Speed Limit"),
      button_width=800,
      callback=lambda: self._set_current_panel(PanelType.SLA)
    )

    self.rivian_resume_toggle = toggle_item_sp(
      title=tr("Rivian: Enable Resume"),
      description=tr('When enabled a full stalk down action held for at least 0.5s, provided activation of ACC is available on stock Rivian, will set the cruise speed to be equal to that from the last time cruise was deactivated. If cruise has never been activated it will set the cruise speed to the current vehicle speed. It is recommended to disable the stock Rivian feature: "Set to speed limit on divided highways", which uses the same activation mechanism.'),  # noqa: E501
      param="RivianResumeEnabled")


    items = [
      self.icbm_toggle,
      self.scc_v_toggle,
      self.scc_m_toggle,
      self.curve_speed_toggle,
      self.model_controls_speed_toggle,
      self.speed_boost_option,
      self.speed_boost_min_speed,
      self.speed_boost_max_speed,
      self.custom_acc_toggle,
      self.custom_acc_short_increment,
      self.custom_acc_long_increment,
      self.stop_distance_option,
      self.stop_distance_personality,
      self.following_time_offset,
      self.live_speed_correction_toggle,
      self.cruise_speed_offset,
      self.lead_sensitivity_toggle,
      self.camera_lead_confidence,
      self.radar_lead_confidence,
      self.smooth_lead_handoffs,
      self.ignore_radar_ghosts,
      self.rivian_resume_toggle,
      self.rivian_button_offset,
      self.rivian_max_speed,
      self.sla_settings_button,
    ]
    return items

  def _render(self, rect):
    if self._current_panel == PanelType.SLA:
      self._speed_limit_layout.render(rect)
    else:
      self._scroller.render(rect)

  def show_event(self):
    self._set_current_panel(PanelType.CRUISE)
    self._scroller.show_event()
    self.icbm_toggle.show_description(True)
    self.custom_acc_toggle.show_description(True)
    # the MAX box tap can change this while driving, after the toggle last read it
    self.model_controls_speed_toggle.action_item.set_state(ui_state.params.get_bool("LegacySpeedControl"))

  def _set_current_panel(self, panel: PanelType):
    self._current_panel = panel
    if panel == PanelType.SLA:
      self._speed_limit_layout.show_event()

  def _update_state(self):
    super()._update_state()

    if ui_state.CP is not None and ui_state.CP_SP is not None:
      has_icbm = ui_state.has_icbm
      has_long = ui_state.has_longitudinal_control
      # An unrecognized (mock) car never has openpilot longitudinal or ICBM. Keep the driver's cruise
      # settings through one, so the real car still has them on the next drive.
      car_recognized = ui_state.CP.brand != "mock"

      if ui_state.CP_SP.intelligentCruiseButtonManagementAvailable and not has_long:
        self.icbm_toggle.action_item.set_enabled(ui_state.is_offroad())
        self.icbm_toggle.set_description(tr(ICBM_DESC))
      else:
        if car_recognized:
          ui_state.params.remove("IntelligentCruiseButtonManagement")
        self.icbm_toggle.action_item.set_enabled(False)

        long_desc = ICMB_UNAVAILABLE
        if has_long:
          if ui_state.CP.alphaLongitudinalAvailable:
            long_desc += " " + ICMB_UNAVAILABLE_LONG_AVAILABLE
          else:
            long_desc += " " + ICMB_UNAVAILABLE_LONG_UNAVAILABLE

        new_desc = "<b>" + tr(long_desc) + "</b>\n\n" + tr(ICBM_DESC)
        if self.icbm_toggle.description != new_desc:
          self.icbm_toggle.set_description(new_desc)
          self.icbm_toggle.show_description(True)

      if has_long or has_icbm:
        self.custom_acc_toggle.action_item.set_enabled(((has_long and not ui_state.CP.pcmCruise) or has_icbm) and ui_state.is_offroad())
        self.scc_v_toggle.action_item.set_enabled(True)
        self.scc_m_toggle.action_item.set_enabled(True)
        # Curve Speed Control feeds the longitudinal planner, so it only does anything with openpilot
        # longitudinal active -- gate it like the mici UI, which hides it on has_longitudinal_control,
        # instead of leaving it always-on here.
        self.curve_speed_toggle.action_item.set_enabled(has_long)
        self.following_time_offset.action_item.set_enabled(has_long and ui_state.is_offroad())
        self.model_controls_speed_toggle.action_item.set_enabled(has_long and ui_state.is_offroad())
        model_speed = has_long and not ui_state.params.get_bool("LegacySpeedControl")
        self.speed_boost_option.set_visible(model_speed)
        self.speed_boost_option.action_item.set_enabled(model_speed)
        boost_on = model_speed and (ui_state.params.get("ModelSpeedBoost", return_default=True) or 0) > 0
        for w in (self.speed_boost_min_speed, self.speed_boost_max_speed):
          w.set_visible(boost_on)
          w.action_item.set_enabled(boost_on)
        self.lead_sensitivity_toggle.action_item.set_enabled(has_long)
        self.stop_distance_option.action_item.set_enabled(has_long and ui_state.is_offroad())
        self.stop_distance_personality.action_item.set_enabled(has_long and ui_state.is_offroad())
        self.live_speed_correction_toggle.action_item.set_enabled(has_long and ui_state.is_offroad())
        live_spd = has_long and ui_state.params.get_bool("SPLiveSpeedCorrectionEnabled")
        self.cruise_speed_offset.set_visible(live_spd)
        self.cruise_speed_offset.action_item.set_enabled(live_spd and ui_state.is_offroad())

        example = "2 km/h" if ui_state.is_metric else "2 km/h (about 1.2 mph)"
        new_spd_desc = tr("How far the wheel speed reads above GPS, in whole km/h, learned while cruising. " +
                          f"Positive means the wheels read high, for example +2 if they read {example} above GPS. " +
                          "Usually 0 on standard tires. Set it by hand if you already know your tire bias. " +
                          "Takes effect after changing from OffRoad to OnRoad.")
        if self.cruise_speed_offset.description != new_spd_desc:
          self.cruise_speed_offset.set_description(new_spd_desc)
      else:
        if car_recognized:
          ui_state.params.remove("CustomAccIncrementsEnabled")
          ui_state.params.remove("SmartCruiseControlVision")
          ui_state.params.remove("SmartCruiseControlMap")
          ui_state.params.remove("CurveSpeedControl")
        self.custom_acc_toggle.action_item.set_enabled(False)
        self.scc_v_toggle.action_item.set_enabled(False)
        self.scc_m_toggle.action_item.set_enabled(False)
        self.curve_speed_toggle.action_item.set_enabled(False)
        self.following_time_offset.action_item.set_enabled(False)
        self.model_controls_speed_toggle.action_item.set_enabled(False)
        self.speed_boost_option.set_visible(False)
        self.speed_boost_option.action_item.set_enabled(False)
        for w in (self.speed_boost_min_speed, self.speed_boost_max_speed):
          w.set_visible(False)
          w.action_item.set_enabled(False)
        self.lead_sensitivity_toggle.action_item.set_enabled(False)
        self.stop_distance_option.action_item.set_enabled(False)
        self.stop_distance_personality.action_item.set_enabled(False)
        self.live_speed_correction_toggle.action_item.set_enabled(False)
        self.cruise_speed_offset.set_visible(False)
        self.cruise_speed_offset.action_item.set_enabled(False)

      if not has_long and car_recognized:
        ui_state.params.remove("SPFollowingTimeOffset")
        ui_state.params.remove("LegacySpeedControl")
        ui_state.params.remove("SPStopDistance")
        ui_state.params.remove("SPStopDistancePersonality")
        ui_state.params.remove("SPLiveSpeedCorrectionEnabled")
        ui_state.params.remove("SPCruiseSpeedOffset")

      is_rivian_long = ui_state.CP.brand == "rivian" and has_long
      self.rivian_resume_toggle.action_item.set_enabled(is_rivian_long and ui_state.is_offroad())
      self.rivian_button_offset.set_visible(is_rivian_long)
      self.rivian_button_offset.action_item.set_enabled(is_rivian_long and ui_state.is_offroad())
      has_kit = ui_state.CP_SP is not None and bool(ui_state.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE)
      is_rivian_no_kit = is_rivian_long and not has_kit
      self.rivian_max_speed.set_visible(is_rivian_no_kit)
      self.rivian_max_speed.action_item.set_enabled(is_rivian_no_kit and ui_state.is_offroad())
      if not is_rivian_long and car_recognized:
        ui_state.params.remove("RivianResumeEnabled")
        ui_state.params.remove("RivianCruiseButtonOffset")
        ui_state.params.remove("RivianMaxCruiseSpeed")

      step_text = "10 km/h" if ui_state.is_metric else "5 mph"
      range_text = "1 to 6" if ui_state.is_metric else "1 to 4"
      new_btn_desc = tr("Shifts the grid a long press of the speed button snaps to. " +
                        f"The set speed lands on multiples of {step_text} plus this offset. " +
                        f"0 leaves it on plain multiples of {step_text}. Useful range: {range_text}. " +
                        "Takes effect after changing from OffRoad to OnRoad.")
      if self.rivian_button_offset.description != new_btn_desc:
        self.rivian_button_offset.set_description(new_btn_desc)

    else:
      has_icbm = has_long = False
      self.icbm_toggle.action_item.set_enabled(False)
      self.icbm_toggle.set_description(tr(ONROAD_ONLY_DESCRIPTION))
      self.rivian_resume_toggle.action_item.set_enabled(False)
      self.rivian_button_offset.set_visible(False)
      self.rivian_button_offset.action_item.set_enabled(False)
      self.rivian_max_speed.set_visible(False)
      self.rivian_max_speed.action_item.set_enabled(False)
      self.following_time_offset.action_item.set_enabled(False)
      self.model_controls_speed_toggle.action_item.set_enabled(False)
      self.speed_boost_option.set_visible(False)
      self.speed_boost_option.action_item.set_enabled(False)
      for w in (self.speed_boost_min_speed, self.speed_boost_max_speed):
        w.set_visible(False)
        w.action_item.set_enabled(False)
      self.lead_sensitivity_toggle.action_item.set_enabled(False)
      self.stop_distance_option.action_item.set_enabled(False)
      self.stop_distance_personality.action_item.set_enabled(False)
      self.live_speed_correction_toggle.action_item.set_enabled(False)
      self.cruise_speed_offset.set_visible(False)
      self.cruise_speed_offset.action_item.set_enabled(False)

    show_custom_acc_desc = False

    if ui_state.is_offroad():
      new_custom_acc_desc = tr(ONROAD_ONLY_DESCRIPTION)
      show_custom_acc_desc = True
    else:
      if has_long or has_icbm:
        if has_long and ui_state.CP is not None and ui_state.CP.pcmCruise:
          new_custom_acc_desc = tr(ACC_PCMCRUISE_DISABLED_DESCRIPTION)
          show_custom_acc_desc = True
        else:
          new_custom_acc_desc = tr(ACC_ENABLED_DESCRIPTION)
      else:
        new_custom_acc_desc = tr(ACC_NOLONG_DESCRIPTION)
        show_custom_acc_desc = True
        self.custom_acc_toggle.action_item.set_state(False)

    if self.custom_acc_toggle.description != new_custom_acc_desc:
      self.custom_acc_toggle.set_description(new_custom_acc_desc)
      if show_custom_acc_desc:
        self.custom_acc_toggle.show_description(True)

    self._on_custom_acc_toggle(self.custom_acc_toggle.action_item.get_state())
    self._on_lead_sensitivity_toggle(self.lead_sensitivity_toggle.action_item.get_state())

  def _on_live_speed_correction_toggle(self, state):
    self.cruise_speed_offset.set_visible(state)

  def _on_stop_distance_changed(self, value: int) -> None:
    below_max = value < 60
    self.stop_distance_personality.set_visible(below_max)
    if not below_max:
      ui_state.params.remove("SPStopDistancePersonality")

  def _on_custom_acc_toggle(self, state):
    self.custom_acc_short_increment.set_visible(state)
    self.custom_acc_long_increment.set_visible(state)
    self.custom_acc_short_increment.action_item.set_enabled(self.custom_acc_toggle.action_item.enabled)
    self.custom_acc_long_increment.action_item.set_enabled(self.custom_acc_toggle.action_item.enabled)

  def _lead_sensitivity_items(self):
    return [self.camera_lead_confidence, self.radar_lead_confidence, self.smooth_lead_handoffs, self.ignore_radar_ghosts]

  def _on_lead_sensitivity_toggle(self, state):
    enabled = self.lead_sensitivity_toggle.action_item.enabled
    for item in self._lead_sensitivity_items():
      item.set_visible(state)
      item.action_item.set_enabled(enabled)

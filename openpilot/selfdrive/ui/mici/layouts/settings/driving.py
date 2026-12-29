from openpilot.cereal import log

from openpilot.system.ui.widgets.scroller import NavScroller
from collections.abc import Callable

from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.selfdrive.controls.lib.speed_boost import PRESETS, MIN_SPEED_MPH_DEFAULT, MAX_SPEED_MPH_DEFAULT
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigParamControl, BigMultiParamToggle
from openpilot.system.ui.lib.application import gui_app
from openpilot.selfdrive.ui.layouts.settings.common import restart_needed_callback
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton

PERSONALITY_TO_INT = log.LongitudinalPersonality.schema.enumerants


def speed_boost_label(pct: int) -> str:
  return "off" if pct == 0 else f"+{pct}%"


def mph_label(mph: int) -> str:
  # stored in mph; shown in km/h when metric is on
  return f"{round(mph * CV.MPH_TO_KPH)} km/h" if ui_state.is_metric else f"{mph} mph"


class ParamStepButton(BigButton):
  """An int param stepped through a list of values, one step per tap (wrapping). A value set elsewhere (the 3X list,
  sunnylink) that is not in the list is shown as is; the next tap goes to the next larger listed value.
  Private names carry a _step_ prefix: BigButton and its subclasses already use _label (the text widget), _param and
  _params, and overwriting _label crashed the comma 4 UI at boot."""

  def __init__(self, text: str, param: str, values: tuple[int, ...], default: int, label: Callable[[int], str],
               description: str, on_change: Callable[[], None] | None = None):
    super().__init__(text, "", description=description)
    self._step_param, self._step_values, self._step_default, self._step_label = param, values, default, label
    self._step_on_change = on_change
    self._step_params = Params()
    self.refresh()

  def _current(self) -> int:
    try:
      return int(self._step_params.get(self._step_param, return_default=True))
    except (TypeError, ValueError):
      return self._step_default

  def refresh(self):
    self.set_value(self._step_label(self._current()))

  def _handle_mouse_release(self, mouse_pos):
    super()._handle_mouse_release(mouse_pos)
    cur = self._current()
    nxt = next((v for v in self._step_values if v > cur), self._step_values[0])
    self._step_params.put(self._step_param, nxt)
    self.set_value(self._step_label(nxt))
    if self._step_on_change:
      self._step_on_change()


class DrivingLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()

    self._personality_toggle = BigMultiParamToggle("driving personality", "LongitudinalPersonality", ["aggressive", "standard", "relaxed"],
                                                   description="Standard is recommended.\n" +
                                                               "Aggressive follows closer, with firmer gas and braking.\n" +
                                                               "Relaxed follows at the same distance as Standard, with gentler acceleration.\n" +
                                                               "Use the steering wheel distance button on supported cars.")
    self._initial_cruise_speed = InitialCruiseSpeedButton()
    self._initial_cruise_speed.set_visible(lambda: ui_state.CP is not None and ui_state.has_longitudinal_control and not ui_state.CP.pcmCruise)
    self._curve_speed_toggle = BigParamControl("curve speed control", "CurveSpeedControl")
    self._model_controls_speed_toggle = BigParamControl("use legacy (chill) speed control", "LegacySpeedControl",
                                                        toggle_callback=lambda legacy: self._update_speed_boost_visibility(legacy),
                                                        description="On: cruise holds the set speed and slows only for a lead car.\n" +
                                                                    "It will not slow for stop lights, stop signs or curves.\n" +
                                                                    "Above 20 mph (30 km/h), tap MAX to show it, then again to switch.\n" +
                                                                    "The set speed and distance bars are light blue while it is on.")
    self._speed_boost = ParamStepButton("model speed boost", "ModelSpeedBoost", PRESETS, 0, speed_boost_label,
                                        description="The model still picks the speed and every slowdown;\n" +
                                                    "this makes it cruise that much faster. Your set speed stays the max.\n" +
                                                    "Eases off before curves and slowdowns, drops at once for a car ahead\n" +
                                                    "or a stop. Tap to step through the presets.",
                                        on_change=self._update_speed_boost_visibility)
    self._speed_boost_min = ParamStepButton("boost min speed", "ModelSpeedBoostMinSpeed", (0, 10, 15, 20, 25, 30, 35, 40, 50, 60),
                                            MIN_SPEED_MPH_DEFAULT, mph_label,
                                            description="No speed boost below this speed. Default 20 mph (32 km/h).\nTap to step.")
    self._speed_boost_max = ParamStepButton("boost max speed", "ModelSpeedBoostMaxSpeed", (40, 50, 55, 60, 65, 70, 75, 80, 85, 90, 100),
                                            MAX_SPEED_MPH_DEFAULT, mph_label,
                                            description="No speed boost above this speed. Default 80 mph (129 km/h).\nTap to step.")
    ldw_toggle = BigParamControl("lane departure warnings", "IsLdwEnabled",
                                 description="Warn when you drift across a detected lane line.\n" +
                                             "Only above 31 mph (50 km/h), with no turn signal.")
    always_on_dm_toggle = BigParamControl("always-on driver monitor", "AlwaysOnDM", description="Monitor the driver even when sunnypilot is not engaged.")
    green_light_chime = BigParamControl("green light chime", "GreenLightAlert")
    enable_openpilot = BigParamControl("enable sunnypilot", "OpenpilotEnabledToggle", toggle_callback=restart_needed_callback,
                                       description="Enable to use sunnypilot driver assistance.\n" +
                                                   "Disable to use your car's stock driver assistance.")


    self._scroller.add_widgets([
      self._personality_toggle,
      self._initial_cruise_speed,
      self._curve_speed_toggle,
      self._model_controls_speed_toggle,
      self._speed_boost,
      self._speed_boost_min,
      self._speed_boost_max,
      always_on_dm_toggle,
      ldw_toggle,
      green_light_chime,
      enable_openpilot,
    ])

    # Toggle lists
    self._refresh_toggles = (
      ("CurveSpeedControl", self._curve_speed_toggle),
      ("LegacySpeedControl", self._model_controls_speed_toggle),
      ("IsLdwEnabled", ldw_toggle),
      ("AlwaysOnDM", always_on_dm_toggle),
      ("GreenLightAlert", green_light_chime),
      ("OpenpilotEnabledToggle", enable_openpilot),
    )

    enable_openpilot.set_enabled(lambda: not ui_state.engaged)
    always_on_dm_toggle.set_enabled(not ui_state.params.get_bool("AlwaysOnDMLock"))

    if ui_state.params.get_bool("ShowDebugInfo"):
      gui_app.set_show_touches(True)
      gui_app.set_show_fps(True)

    ui_state.add_engaged_transition_callback(self._update_toggles)

  def _update_state(self):
    super()._update_state()

    if ui_state.sm.updated["selfdriveState"]:
      personality = PERSONALITY_TO_INT[ui_state.sm["selfdriveState"].personality]
      if personality != ui_state.personality and ui_state.started:
        self._personality_toggle.set_value(self._personality_toggle._options[personality])
      ui_state.personality = personality

  def show_event(self):
    super().show_event()
    self._update_toggles()

  def _update_toggles(self):
    ui_state.update_params()
    self._initial_cruise_speed.refresh()

    # CP gating: personality and curve speed control only apply with OP longitudinal control.
    # Hide-only -- do NOT delete the param (that clobbers a value set via sunnylink); the
    # refresh loop below mirrors the param back into the widget when it's shown again.
    if ui_state.CP is not None:
      long_avail = ui_state.has_longitudinal_control
      for w in (self._personality_toggle, self._curve_speed_toggle, self._model_controls_speed_toggle):
        w.set_visible(long_avail)
      # like the sunnylink setting, this only changes while parked
      self._model_controls_speed_toggle.set_enabled(lambda: ui_state.is_offroad())
    self._update_speed_boost_visibility()
    for w in (self._speed_boost, self._speed_boost_min, self._speed_boost_max):
      w.refresh()

    # Refresh toggles from params to mirror external changes
    for key, item in self._refresh_toggles:
      item.set_checked(ui_state.params.get_bool(key))

  def _update_speed_boost_visibility(self, legacy: bool | None = None):
    # the boost acts on the model's speed: only while the model controls it (openpilot long, legacy speed control off).
    # Read here (on show, on engage changes, on a tap of the legacy or boost buttons), not per frame. The legacy toggle
    # calls back before it writes its param, so it passes its new state.
    if legacy is None:
      legacy = ui_state.params.get_bool("LegacySpeedControl")
    model_speed = ui_state.CP is not None and ui_state.has_longitudinal_control and not legacy
    boost_on = model_speed and (ui_state.params.get("ModelSpeedBoost", return_default=True) or 0) > 0
    self._speed_boost.set_visible(model_speed)
    self._speed_boost_min.set_visible(boost_on)
    self._speed_boost_max.set_visible(boost_on)

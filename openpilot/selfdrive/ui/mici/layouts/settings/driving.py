from openpilot.cereal import log

from openpilot.system.ui.widgets.scroller import NavScroller
from openpilot.common.params import Params
from openpilot.selfdrive.controls.lib.speed_boost import PRESETS
from openpilot.selfdrive.ui.mici.widgets.button import BigButton, BigParamControl, BigMultiParamToggle
from openpilot.system.ui.lib.application import gui_app
from openpilot.selfdrive.ui.layouts.settings.common import restart_needed_callback
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.mici.layouts.settings.initial_cruise_speed import InitialCruiseSpeedButton

PERSONALITY_TO_INT = log.LongitudinalPersonality.schema.enumerants


def speed_boost_label(pct: int) -> str:
  return "off" if pct == 0 else f"+{pct}%"


class SpeedBoostButton(BigButton):
  """Model Speed Boost: each tap steps to the next preset (off, +5% ... +20%, then off again)."""
  PARAM = "ModelSpeedBoost"

  def __init__(self):
    super().__init__("model speed boost", "",
                     description="The model still picks the speed and every slowdown;\n" +
                                 "this makes it cruise that much faster. Your set speed stays the max.\n" +
                                 "Builds up above 20 mph (30 km/h), eases off before curves and slowdowns,\n" +
                                 "drops at once for a car ahead or a stop. Tap to step through the presets.")
    self._params = Params()
    self.refresh()

  def _current(self) -> int:
    try:
      pct = int(self._params.get(self.PARAM, return_default=True))
    except (TypeError, ValueError):
      pct = 0
    return pct if pct in PRESETS else 0

  def refresh(self):
    self.set_value(speed_boost_label(self._current()))

  def _handle_mouse_release(self, mouse_pos):
    super()._handle_mouse_release(mouse_pos)
    nxt = PRESETS[(PRESETS.index(self._current()) + 1) % len(PRESETS)]
    self._params.put(self.PARAM, nxt)
    self.set_value(speed_boost_label(nxt))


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
                                                        description="On: cruise holds the set speed and slows only for a lead car.\n" +
                                                                    "It will not slow for stop lights, stop signs or curves.\n" +
                                                                    "Above 20 mph (30 km/h), tap MAX to show it, then again to switch.\n" +
                                                                    "The set speed and distance bars are light blue while it is on.")
    self._speed_boost = SpeedBoostButton()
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
      # the boost acts on the model's speed: only shown while the model controls it (legacy speed control off)
      self._speed_boost.set_visible(lambda: ui_state.has_longitudinal_control and not ui_state.params.get_bool("LegacySpeedControl"))
    self._speed_boost.refresh()

    # Refresh toggles from params to mirror external changes
    for key, item in self._refresh_toggles:
      item.set_checked(ui_state.params.get_bool(key))

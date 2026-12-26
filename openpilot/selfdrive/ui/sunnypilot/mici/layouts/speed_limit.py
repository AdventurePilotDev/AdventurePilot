"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Speed Limit settings for the comma four: the same params as the comma 3X Cruise > Speed Limit page and Sunnylink.
The custom offsets table is not editable here (too many values for tap-to-step); it is kept as set elsewhere.
"""
from collections.abc import Callable

from openpilot.selfdrive.ui.mici.widgets.button import GreyBigButton
from openpilot.selfdrive.ui.mici.widgets.param_step_button import ParamStepButton
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.cruise_sub_layouts.speed_limit_availability import (
  enforce_speed_limit_assist_availability, speed_limit_assist_available)
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode, OffsetType, Policy
from openpilot.system.ui.widgets.scroller import NavScroller

MODE_LABELS = {Mode.off: "off", Mode.information: "info", Mode.warning: "warning", Mode.assist: "assist"}
POLICY_LABELS = {Policy.car_state_only: "car only", Policy.map_data_only: "map only", Policy.car_state_priority: "car first",
                 Policy.map_data_priority: "map first", Policy.combined: "combined"}
OFFSET_TYPE_LABELS = {OffsetType.off: "none", OffsetType.fixed: "fixed", OffsetType.percentage: "percent", OffsetType.custom: "custom"}
# SpeedLimitValueOffset runs -30..30 (3X and Sunnylink); these are the steps a tap goes through
OFFSET_VALUES = (-10, -5, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 15, 20, 25, 30)

MODE_DESCRIPTION = ("info: shows the road's speed limit.\n" +
                    "warning: alerts when you are over the limit + offset.\n" +
                    "assist: keeps you at the limit + offset. Needs openpilot\n" +
                    "longitudinal. Rivian: never above your set speed, and slows\n" +
                    "before a lower limit ahead. Map limits come from OpenStreetMap\n" +
                    "and are often missing or wrong: you remain responsible for your speed.")
POLICY_DESCRIPTION = ("Where the speed limit comes from: the car (its sign reading),\n" +
                      "the downloaded OpenStreetMap data, or both.\n" +
                      "car first / map first: use the other when the first has none.")
OFFSET_TYPE_DESCRIPTION = ("fixed: limit + a set number of mph (km/h).\n" +
                           "percent: limit + a percent of it.\n" +
                           "custom: the speed to drive at for each limit,\n" +
                           "set on sunnylink or a comma 3X.")


def _label(labels: dict) -> Callable[[int], str]:
  return lambda value: labels.get(value, str(value))


def _offset_type() -> int:
  return int(ui_state.params.get("SpeedLimitOffsetType", return_default=True) or 0)


def offset_value_label(value: int) -> str:
  if _offset_type() == OffsetType.percentage:
    return f"{value:+d}%"
  return f"{value:+d} " + ("km/h" if ui_state.is_metric else "mph")


def mode_values() -> tuple[int, ...]:
  modes = (Mode.off, Mode.information, Mode.warning) + ((Mode.assist,) if speed_limit_assist_available() else ())
  return tuple(int(m) for m in modes)


class SpeedLimitLayoutMici(NavScroller):
  def __init__(self, on_mode_change: Callable[[], None] | None = None):
    super().__init__()
    self._on_mode_change = on_mode_change

    self._mode = ParamStepButton("speed limit", "SpeedLimitMode", mode_values, int(Mode.information), _label(MODE_LABELS),
                                 description=MODE_DESCRIPTION, on_change=on_mode_change)
    self._policy = ParamStepButton("speed limit source", "SpeedLimitPolicy", tuple(int(p) for p in POLICY_LABELS),
                                   int(Policy.map_data_priority), _label(POLICY_LABELS), description=POLICY_DESCRIPTION)
    self._offset_type = ParamStepButton("speed limit offset", "SpeedLimitOffsetType", tuple(int(t) for t in OFFSET_TYPE_LABELS),
                                        int(OffsetType.off), _label(OFFSET_TYPE_LABELS), description=OFFSET_TYPE_DESCRIPTION,
                                        on_change=self._update_offset_widgets)
    self._offset_value = ParamStepButton("offset", "SpeedLimitValueOffset", OFFSET_VALUES, 0, offset_value_label,
                                         description="Added to the speed limit. Tap to step.")
    self._custom_note = GreyBigButton("custom offsets", "edit on sunnylink\nor a comma 3X")

    self._scroller.add_widgets([self._mode, self._policy, self._offset_type, self._offset_value, self._custom_note])

  def show_event(self):
    super().show_event()
    self.refresh()

  def refresh(self):
    ui_state.update_params()
    enforce_speed_limit_assist_availability()
    for w in (self._mode, self._policy, self._offset_type):
      w.refresh()
    self._update_offset_widgets()

  def _update_offset_widgets(self):
    offset_type = _offset_type()
    self._offset_value.set_visible(offset_type in (OffsetType.fixed, OffsetType.percentage))
    self._offset_value.refresh()  # the unit follows the offset type
    self._custom_note.set_visible(offset_type == OffsetType.custom)

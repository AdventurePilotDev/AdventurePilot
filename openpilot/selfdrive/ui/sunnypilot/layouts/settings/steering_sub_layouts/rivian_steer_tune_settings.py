"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable
import raylib_nb as rl

from opendbc.car.rivian import steer_tune
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.sunnypilot.widgets.list_view import multiple_button_item_sp, option_item_sp, toggle_item_sp, LineSeparatorSP
from openpilot.system.ui.widgets.network import NavButton
from openpilot.system.ui.widgets.scroller_tici import Scroller
from openpilot.system.ui.widgets import Widget

OFFROAD_NOTE = tr("Turn the vehicle off to change these settings. They take effect on the next drive.")


def boost_label(value: int) -> str:
  if value == 0:
    return tr("stock")
  if value == 100:
    return tr("100% (maximum)")
  return f"{value}%"


def step_label(default: int) -> Callable[[int], str]:
  return lambda value: f"{value}" + (" " + tr("(stock)") if value == default else "")


class RivianSteerTuneSettingsLayout(Widget):
  """Steering tune for Rivians on torque control (stock or longitudinal harness). See opendbc car/rivian/steer_tune.py."""

  def __init__(self, back_btn_callback: Callable):
    super().__init__()
    self._back_button = NavButton(tr("Back"))
    self._back_button.set_click_callback(back_btn_callback)

    items = self._initialize_items()
    self._scroller = Scroller(items, line_separator=False, spacing=0)

  def _initialize_items(self):
    self._preset = multiple_button_item_sp(
      param=steer_tune.PARAM_PRESET,
      title=lambda: tr("Steering Tune"),
      description=lambda: (tr("Stock: the standard torque limits. ")
                           + tr("Highway: more steering torque above about 30 mph, stock below. ")
                           + tr("Aggressive: more torque at every speed, faster torque changes, and low-speed smoothing. ")
                           + tr("Custom: set each value below. ")
                           + tr("Every option stays within limits the panda enforces. ") + OFFROAD_NOTE),
      buttons=[lambda: tr("Stock"), lambda: tr("Highway"), lambda: tr("Aggressive"), lambda: tr("Custom")],
      button_width=255,
    )
    self._low_boost = option_item_sp(
      param=steer_tune.PARAM_LOW_BOOST,
      title=lambda: tr("Low-Speed Torque"),
      min_value=0,
      max_value=100,
      value_change_step=10,
      description=lambda: tr("Extra steering torque below about 30 mph, from stock (0%) to the maximum allowed (100%). " +
                             "More helps the truck finish tight turns; it can also make the wheel feel busier."),
      enabled=ui_state.is_offroad,
      label_callback=boost_label,
    )
    self._high_boost = option_item_sp(
      param=steer_tune.PARAM_HIGH_BOOST,
      title=lambda: tr("Highway Torque"),
      min_value=0,
      max_value=100,
      value_change_step=10,
      description=lambda: tr("Extra steering torque above about 55 mph, from stock (0%) to the maximum allowed (100%), " +
                             "blending in from about 30 mph. More helps on fast curves where stock runs out of torque."),
      enabled=ui_state.is_offroad,
      label_callback=boost_label,
    )
    self._delta_up = option_item_sp(
      param=steer_tune.PARAM_DELTA_UP,
      title=lambda: tr("Torque Ramp Up"),
      min_value=steer_tune.DELTA_UP_RANGE[0],
      max_value=steer_tune.DELTA_UP_RANGE[1],
      value_change_step=1,
      description=lambda: tr("How fast steering torque may build, per 10 ms. Higher responds sooner; it can feel twitchier."),
      enabled=ui_state.is_offroad,
      label_callback=step_label(steer_tune.DELTA_UP_RANGE[0]),
    )
    self._delta_down = option_item_sp(
      param=steer_tune.PARAM_DELTA_DOWN,
      title=lambda: tr("Torque Ramp Down"),
      min_value=steer_tune.DELTA_DOWN_RANGE[0],
      max_value=steer_tune.DELTA_DOWN_RANGE[1],
      value_change_step=1,
      description=lambda: tr("How fast steering torque may release, per 10 ms. Higher lets the wheel unwind sooner after a turn."),
      enabled=ui_state.is_offroad,
      label_callback=step_label(steer_tune.DELTA_DOWN_RANGE[0]),
    )
    self._smoothing = toggle_item_sp(
      param=steer_tune.PARAM_SMOOTHING,
      title=lambda: tr("Smooth Low-Speed Steering"),
      description=lambda: tr("Smooths the driving model's steering requests below about 18 mph and holds the wheel steady when " +
                             "creeping to a stop, the same smoothing the angle harness uses. Damps low-speed wheel oscillation."),
    )
    self._custom_items = [self._low_boost, self._high_boost, self._delta_up, self._delta_down, self._smoothing]

    return [
      self._preset,
      LineSeparatorSP(40),
      self._low_boost,
      self._high_boost,
      LineSeparatorSP(40),
      self._delta_up,
      self._delta_down,
      LineSeparatorSP(40),
      self._smoothing,
    ]

  def _update_state(self):
    super()._update_state()
    offroad = ui_state.is_offroad()
    self._preset.action_item.set_enabled(offroad)
    self._smoothing.action_item.set_enabled(offroad)
    custom = int(ui_state.params.get(steer_tune.PARAM_PRESET, return_default=True) or 0) == steer_tune.PRESET_CUSTOM
    for item in self._custom_items:
      item.set_visible(custom)

  def _render(self, rect):
    self._back_button.set_position(self._rect.x, self._rect.y + 20)
    self._back_button.render()
    content_rect = rl.Rectangle(rect.x, rect.y + self._back_button.rect.height + 40, rect.width, rect.height - self._back_button.rect.height - 40)
    self._scroller.render(content_rect)

  def show_event(self):
    self._scroller.show_event()

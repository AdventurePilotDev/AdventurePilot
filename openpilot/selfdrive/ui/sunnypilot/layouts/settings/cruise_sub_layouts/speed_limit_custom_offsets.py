"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Callable

import raylib_nb as rl
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.custom_offset import KPH_LIMITS, MPH_LIMITS, KPH_STEP, MPH_STEP, \
  lowest_drive_at, max_drive_at, param_name
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.sunnypilot.widgets.list_view import option_item_sp
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.network import NavButton
from openpilot.system.ui.widgets.scroller_tici import Scroller

CUSTOM_OFFSETS_DESCRIPTION = tr("Speed to drive at for each speed limit, from the limit itself up to 20% above it. " +
                                "A higher limit never uses a smaller increase over its limit than a lower one, so each control " +
                                "starts at the limit plus the increase set below it; to go lower, lower that one first. Limits between these " +
                                "values use an increase interpolated from the ones either side, and limits beyond the table " +
                                "continue the trend of the two end values, up to 20%.")


class SpeedLimitCustomOffsetsLayout(Widget):
  def __init__(self, back_btn_callback: Callable):
    super().__init__()
    self._back_button = NavButton(tr("Back"))
    self._back_button.set_click_callback(back_btn_callback)

    self._rows: dict[bool, list] = {True: [], False: []}
    items = []
    for is_metric, limits, step in ((True, KPH_LIMITS, KPH_STEP), (False, MPH_LIMITS, MPH_STEP)):
      for i, limit in enumerate(limits):
        row = option_item_sp(
          title=self._title(limit, is_metric),
          param=param_name(is_metric, limit),
          min_value=limit,
          max_value=max_drive_at(limit),
          value_change_step=step,
          description=CUSTOM_OFFSETS_DESCRIPTION if i == 0 else None,
        )
        self._rows[is_metric].append(row)
        items.append(row)
    self._scroller = Scroller(items, line_separator=True, spacing=0)

  @staticmethod
  def _title(limit: int, is_metric: bool) -> Callable[[], str]:
    unit = "km/h" if is_metric else "mph"
    return lambda: tr("Limit {} {}").format(limit, tr(unit))

  def _update_state(self):
    super()._update_state()
    for is_metric, rows in self._rows.items():
      for row in rows:
        row.set_visible(is_metric == ui_state.is_metric)

    # Show what is actually used: a setting below the increase of a lower limit is overridden, so the control shows
    # and starts from that override, and + goes up from there. Only the row tapped is ever written.
    is_metric = ui_state.is_metric
    limits = KPH_LIMITS if is_metric else MPH_LIMITS
    stored = []
    for limit in limits:
      v = ui_state.params.get(param_name(is_metric, limit), return_default=True)
      stored.append(int(v) if v is not None else limit)
    for row, own, lowest in zip(self._rows[is_metric], stored, lowest_drive_at(stored, limits), strict=True):
      control = row.action_item
      control.min_value = lowest
      control.current_value = max(own, lowest)

  def _render(self, rect):
    self._back_button.set_position(self._rect.x, self._rect.y + 20)
    self._back_button.render()

    content_rect = rl.Rectangle(rect.x, rect.y + self._back_button.rect.height + 40, rect.width, rect.height - self._back_button.rect.height - 40)
    self._scroller.render(content_rect)

  def show_event(self):
    self._scroller.show_event()
    first = self._rows[ui_state.is_metric][0]
    first.show_description(True)

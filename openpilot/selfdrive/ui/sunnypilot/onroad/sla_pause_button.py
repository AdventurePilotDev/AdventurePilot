"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time

import raylib_nb as rl

from openpilot.common.params import Params
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode as SpeedLimitMode
from openpilot.system.ui.widgets import Widget

PAUSE_PARAM = "SpeedLimitAssistPaused"  # cleared at the start of every drive
PARAM_REFRESH_S = 1.0


class SlaPauseButton(Widget):
  """Invisible tap target over the speed limit sign and its SLA badge (Rivian with openpilot longitudinal). The comma 4
  has no sign: its HUD draws an SLA badge of its own and calls toggle() from its tap handling.

  With Speed Limit Mode = Assist, a tap pauses Assist for the rest of the drive: the truck then behaves as in Warning
  mode, and the badge turns amber and reads SLA OFF. Another tap brings Assist back. The saved mode never changes,
  so the next drive always starts with Assist on.
  """

  def __init__(self):
    super().__init__()
    self._params = Params()
    self.paused = self._params.get_bool(PAUSE_PARAM)
    self._last_read = time.monotonic()

  @staticmethod
  def visible() -> bool:
    CP = ui_state.CP
    return (CP is not None and CP.brand == "rivian" and CP.openpilotLongitudinalControl and
            ui_state.speed_limit_mode == SpeedLimitMode.assist)

  @staticmethod
  def onroad() -> bool:
    return ui_state.received_since_started("carState")

  def tap_allowed(self) -> bool:
    return self.visible() and self.onroad()

  def refresh(self) -> None:
    # the flag is cleared when a drive starts; pick that up instead of showing a stale SLA OFF
    now = time.monotonic()
    if now - self._last_read >= PARAM_REFRESH_S:
      self._last_read = now
      self.paused = self._params.get_bool(PAUSE_PARAM)

  def toggle(self) -> bool:
    """Pause or resume Assist if a tap is allowed right now. Returns whether it switched."""
    if not self.tap_allowed():
      return False
    self.paused = not self.paused
    self._params.put_bool(PAUSE_PARAM, self.paused)
    self._last_read = time.monotonic()
    return True

  def _update_state(self) -> None:
    self.refresh()

  def _handle_mouse_release(self, mouse_pos) -> None:
    super()._handle_mouse_release(mouse_pos)
    self.toggle()

  def _render(self, rect: rl.Rectangle) -> None:
    pass

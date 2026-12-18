"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import raylib_nb as rl

from opendbc.car.rivian.values import RivianFlags
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.params import Params
from openpilot.selfdrive.ui.mici.onroad import DIMMED_ICON_ALPHA, glow_highlight_texture
from openpilot.selfdrive.ui.mici.onroad.status import StatusFade
from openpilot.selfdrive.ui.sunnypilot.onroad.lateral_mode import lateral_mode
from openpilot.selfdrive.ui.ui_state import ui_state, UIStatus
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets import Widget

# same size and spot as the wheel button that the Experimental Mode retirement removed
BUTTON_SIZE = 192
ICON_SIZE = 128  # native size of the comma 4 wheel icon
BORDER_SIZE = 30
WHEEL_ICON = 'icons_mici/wheel.png'
WHEEL_WHITE = rl.Color(255, 255, 255, 255)


def is_angle_capable_rivian() -> bool:
  cp = ui_state.CP
  return cp is not None and cp.brand == "rivian" and bool(cp.flags & RivianFlags.ANGLE_HARNESS)


class SteeringModeButton(Widget):
  """Top-right wheel on a Rivian with the angle harness: its colour shows angle (green) or torque (blue)
  steering, and a tap asks to switch between torque-only and torque/angle.

  Drawn like the comma 4 wheel: its icon and glow, turning with the steering angle, and fading to white on
  override and dimmed white when disengaged.

  On dev-a this lived inside the Experimental Mode button, which upstream deleted when it retired
  Experimental Mode. The tap only flips the request; CarController owns the switch itself.
  """

  def __init__(self):
    super().__init__()
    self._params = Params()
    self._black_bg: rl.Color = rl.Color(0, 0, 0, 166)
    self._txt_wheel: rl.Texture = gui_app.texture(WHEEL_ICON, ICON_SIZE, ICON_SIZE)
    self._txt_wheel_highlight = glow_highlight_texture(WHEEL_ICON, ICON_SIZE)
    self._status = StatusFade(0.1)
    self._wheel_angle_filter = FirstOrderFilter(0, 0.1, 1 / gui_app.target_fps)
    self._rect = rl.Rectangle(0, 0, BUTTON_SIZE, BUTTON_SIZE)

  @staticmethod
  def visible() -> bool:
    return is_angle_capable_rivian()

  @staticmethod
  def steering_active() -> bool:
    # MADS is actively steering, judged from a carControl of this drive
    sm = ui_state.sm
    return ui_state.received_since_started("carControl") and sm["carControl"].latActive

  def toggle_allowed(self) -> bool:
    # master switch off means torque-only, so the tap does nothing. Read on tap only, not every frame.
    return self.visible() and self.steering_active() and self._params.get_bool("RivianEnableAngleSteering")

  def _handle_mouse_release(self, mouse_pos) -> None:
    super()._handle_mouse_release(mouse_pos)
    if self.toggle_allowed():
      self._params.put_bool("RivianForceTorqueSteerReq", not self._params.get_bool("RivianForceTorqueSteerReq"))

  def place(self, hud_rect: rl.Rectangle) -> rl.Rectangle:
    return rl.Rectangle(hud_rect.x + hud_rect.width - BORDER_SIZE - BUTTON_SIZE, hud_rect.y + BORDER_SIZE, BUTTON_SIZE, BUTTON_SIZE)

  def _render(self, rect: rl.Rectangle) -> None:
    center = rl.Vector2(rect.x + rect.width / 2, rect.y + rect.height / 2)
    rl.draw_circle(int(center.x), int(center.y), rect.width / 2, self._black_bg)

    engaged = self._status.weight(UIStatus.ENGAGED) + self._status.weight(UIStatus.LAT_ONLY)
    tint = lateral_mode.wheel_tint or WHEEL_WHITE
    color = self._status.color({UIStatus.ENGAGED: tint, UIStatus.OVERRIDE: WHEEL_WHITE, UIStatus.DISENGAGED: WHEEL_WHITE})
    alpha = 255 * (1 - (1 - DIMMED_ICON_ALPHA) * self._status.weight(UIStatus.DISENGAGED))
    if self.is_pressed:
      alpha *= 0.7
    # ease between the live angle and rest on ignition changes; carState keeps its last angle once stopped
    rotation = -ui_state.sm['carState'].steeringAngleDeg * self._wheel_angle_filter.update(ui_state.started and ui_state.received_since_started('carState'))

    tex = self._txt_wheel
    src = rl.Rectangle(0, 0, tex.width, tex.height)
    dst = rl.Rectangle(center.x, center.y, tex.width, tex.height)
    origin = rl.Vector2(tex.width / 2, tex.height / 2)
    rl.draw_texture_pro(tex, src, dst, origin, rotation, rl.Color(color.r, color.g, color.b, int(alpha)))
    rl.draw_texture_pro(self._txt_wheel_highlight, src, dst, origin, rotation, rl.Color(255, 255, 255, int(alpha * engaged)))

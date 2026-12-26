"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import raylib_nb as rl

from opendbc.car.rivian.values import RivianFlags
from openpilot.common.params import Params
from openpilot.selfdrive.ui.mici.onroad.hud_renderer import HudRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.blind_spot_indicators import BlindSpotIndicators
from openpilot.selfdrive.ui.sunnypilot.onroad.lane_centering_indicator import LaneCenteringIndicator
from openpilot.selfdrive.ui.sunnypilot.onroad.lateral_mode import lateral_mode
from openpilot.selfdrive.ui.sunnypilot.onroad.model_speed_button import ModelSpeedButton, MODEL_OFF_COLOR
from openpilot.selfdrive.ui.sunnypilot.onroad.sla_pause_button import SlaPauseButton
from openpilot.selfdrive.ui.sunnypilot.onroad.speed_limit import SLA_BADGE_COLOR, SLA_BADGE_TEXT, SLA_PAUSED_BADGE_COLOR, SLA_PAUSED_BADGE_TEXT
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import MousePos
from openpilot.system.ui.lib.text_measure import measure_text_cached

# tap target over the MAX box in the top-left corner (the box is about 162 px wide and ends near 145 px down)
MAX_TAP_WIDTH = 162
MAX_TAP_HEIGHT = 150
MAX_DRAWN_WIDTH = 215  # room a three-digit set speed (km/h) takes
# a tap switches Use Legacy (Chill) Speed Control only once the MAX box has been on screen this long, so a quick
# double tap on a hidden box (or a tap just after the switch) only shows it
SWITCH_AFTER_SHOWN_S = 0.5
MAX_SHOWING_ALPHA = 0.5

# "SLA" badge at the top right of the camera view (Rivian, Speed Limit Mode = Assist): a tap pauses Assist for this drive
SLA_FONT_SIZE = 30
SLA_PADDING_H = 12
SLA_PADDING_V = 6
SLA_TOP = 12
SLA_RIGHT = 52  # clear of the confidence ball on the right edge
SLA_TAP_PAD = 24  # the tap target reaches this far left of the badge, and from there to the right edge
SLA_TAP_HEIGHT = 90
SLA_TAP_MAX_MOVE = 40  # a finger that moved further is swiping (bookmark or home), not tapping


class HudRendererSP(HudRenderer):
  def __init__(self):
    super().__init__()
    self.blind_spot_indicators = BlindSpotIndicators()
    self.lane_centering_indicator = LaneCenteringIndicator(compact=True)
    # comma 4 angle/torque tap toggle on the wheel icon (backend is device-agnostic; this is the trigger)
    self._params = Params()
    self._angle_tap_armed = False
    self._angle_tap_consumed = False
    self._sp_engaged: bool = False
    # comma 4 Use Legacy (Chill) Speed Control switch on the MAX box: first tap shows the box, a second tap switches
    self.model_speed_button = ModelSpeedButton()
    self._max_tap_armed = False
    self._max_was_showing = False
    self._hud_tap_consumed = False
    # comma 4 Speed Limit Assist pause: the badge shows the state and is the tap target
    self.sla_pause_button = SlaPauseButton()
    self._sla_tap_rect: rl.Rectangle | None = None  # set while the badge is drawn
    self._sla_press_pos: MousePos | None = None

  def _update_state(self) -> None:
    super()._update_state()
    self.blind_spot_indicators.update()
    self.lane_centering_indicator.update()
    lateral_mode.update()
    self.wheel_tint = lateral_mode.wheel_tint
    self.model_speed_button.refresh()
    self.sla_pause_button.refresh()
    self.set_speed_tint = MODEL_OFF_COLOR if self.model_speed_button.visible() and not self.model_speed_button.model_on else None

    sp_engaged = ui_state.engaged
    if sp_engaged != self._sp_engaged:
      self._chestnut_fade_time = rl.get_time() if sp_engaged else 0
    self._sp_engaged = sp_engaged

  def _render(self, rect: rl.Rectangle) -> None:
    super()._render(rect)
    self.blind_spot_indicators.render(rect)
    self.lane_centering_indicator.render(rect)
    self._draw_sla_badge(rect)

  def _draw_sla_badge(self, rect: rl.Rectangle) -> None:
    """Green "SLA" while Speed Limit Assist is on, amber "SLA OFF" while a tap has paused it for this drive. Hidden, and
    not tappable, under an alert and wherever the set speed or driving personality text needs the space."""
    self._sla_tap_rect = None
    if not self.sla_pause_button.tap_allowed() or not self._can_draw_top_icons:
      return

    paused = self.sla_pause_button.paused
    text = SLA_PAUSED_BADGE_TEXT if paused else SLA_BADGE_TEXT
    sz = measure_text_cached(self._font_bold, text, SLA_FONT_SIZE)
    width = sz.x + SLA_PADDING_H * 2
    box = rl.Rectangle(rect.x + rect.width - SLA_RIGHT - width, rect.y + SLA_TOP, width, sz.y + SLA_PADDING_V * 2)

    # the personality text spans the view; the set speed only reaches the badge beside the navigation panel
    if self.drawing_top_icons() and (self._show_personality or box.x < rect.x + MAX_DRAWN_WIDTH):
      return

    rl.draw_rectangle_rounded(box, 0.3, 10, SLA_PAUSED_BADGE_COLOR if paused else SLA_BADGE_COLOR)
    rl.draw_text_ex(self._font_bold, text, rl.Vector2(box.x + SLA_PADDING_H, box.y + SLA_PADDING_V), SLA_FONT_SIZE, 0, rl.Color(0, 0, 0, 255))

    left = box.x - SLA_TAP_PAD
    self._sla_tap_rect = rl.Rectangle(left, rect.y, rect.x + rect.width - left, SLA_TAP_HEIGHT)

  def _on_sla_badge(self, mouse_pos: MousePos) -> bool:
    return self._sla_tap_rect is not None and rl.check_collision_point_rec(rl.Vector2(mouse_pos.x, mouse_pos.y), self._sla_tap_rect)

  def _torque_toggle_ctx(self) -> bool:
    # C4 wheel is display-only for Experimental (no shared ExpButton), so unlike the big-UI path
    # the tap is NOT gated on Experimental mode. Allow whenever: angle-harness Rivian, master
    # switch on, and MADS actively steering.
    cp = ui_state.CP
    if cp is None or cp.brand != "rivian" or not (cp.flags & RivianFlags.ANGLE_HARNESS):
      return False
    if not self._params.get_bool("RivianEnableAngleSteering"):
      return False
    sm = ui_state.sm
    return ui_state.received_since_started("carControl") and sm["carControl"].latActive

  def _max_tap_rect(self) -> rl.Rectangle:
    return rl.Rectangle(self._rect.x, self._rect.y, MAX_TAP_WIDTH, MAX_TAP_HEIGHT)

  def _max_tap_ctx(self) -> bool:
    # only where the MAX box can be drawn: openpilot speed control, cruise set, engaged and no alert covering it
    return self.model_speed_button.visible() and self.is_cruise_set and self._engaged and self._can_draw_top_icons

  def _max_showing(self) -> bool:
    # the drawn alpha, which upstream also fades out while disengaged
    return (self._set_speed_alpha > MAX_SHOWING_ALPHA and
            rl.get_time() - self._set_speed_changed_time >= SWITCH_AFTER_SHOWN_S)

  def _handle_mouse_press(self, mouse_pos: MousePos) -> None:
    # arm a wheel tap only if the press lands on the wheel and the toggle is currently allowed
    self._angle_tap_armed = (self._wheel_hit_rect is not None and
                             rl.check_collision_point_rec(rl.Vector2(mouse_pos.x, mouse_pos.y), self._wheel_hit_rect) and
                             self._torque_toggle_ctx())
    # the wheel wins where the two targets touch
    # the badge is only a target while it is drawn, so it wins over the always-present MAX target beside it
    self._sla_press_pos = mouse_pos if not self._angle_tap_armed and self._on_sla_badge(mouse_pos) else None
    self._max_tap_armed = (not self._angle_tap_armed and self._sla_press_pos is None and
                           rl.check_collision_point_rec(rl.Vector2(mouse_pos.x, mouse_pos.y), self._max_tap_rect()) and
                           self._max_tap_ctx())
    # judged at the press, so the switch needs the box to have been on screen when the driver touched it
    self._max_was_showing = self._max_tap_armed and self._max_showing()

  def _handle_mouse_release(self, mouse_pos: MousePos) -> None:
    # a genuine tap = press + release both on the same target; act and consume the tap so the road view does not
    # also navigate to the home screen (checked via angle_tap_consumed() and hud_tap_consumed()).
    if self._angle_tap_armed and self._wheel_hit_rect is not None and rl.check_collision_point_rec(rl.Vector2(mouse_pos.x, mouse_pos.y), self._wheel_hit_rect):
      self._params.put_bool("RivianForceTorqueSteerReq", not self._params.get_bool("RivianForceTorqueSteerReq"))
      self._angle_tap_consumed = True
    elif self._sla_press_pos is not None:
      moved = max(abs(mouse_pos.x - self._sla_press_pos.x), abs(mouse_pos.y - self._sla_press_pos.y))
      if moved <= SLA_TAP_MAX_MOVE and self._on_sla_badge(mouse_pos):
        self.sla_pause_button.toggle()
        self._hud_tap_consumed = True
    elif self._max_tap_armed and rl.check_collision_point_rec(rl.Vector2(mouse_pos.x, mouse_pos.y), self._max_tap_rect()):
      # first tap shows the box; a tap while it is showing switches the model (if fast enough etc).
      # Either way the box shows for its usual 2.5 s, in the new colour after a switch.
      if self._max_was_showing:
        self.model_speed_button.toggle()
        self.set_speed_tint = MODEL_OFF_COLOR if not self.model_speed_button.model_on else None
      self._set_speed_changed_time = rl.get_time()
      self._hud_tap_consumed = True
    self._angle_tap_armed = False
    self._max_tap_armed = False
    self._max_was_showing = False
    self._sla_press_pos = None

  def angle_tap_consumed(self) -> bool:
    consumed, self._angle_tap_consumed = self._angle_tap_consumed, False
    return consumed

  def hud_tap_consumed(self) -> bool:
    consumed, self._hud_tap_consumed = self._hud_tap_consumed, False
    return consumed

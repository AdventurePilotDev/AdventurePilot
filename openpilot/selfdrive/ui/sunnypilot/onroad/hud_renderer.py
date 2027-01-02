"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import raylib_nb as rl

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.selfdrive.ui.mici.onroad.torque_bar import TorqueBar
from openpilot.selfdrive.ui.onroad.alert_renderer import AlertSize, get_alert
from openpilot.selfdrive.ui.sunnypilot.onroad.alert_renderer import AlertRendererSP
from openpilot.selfdrive.ui.sunnypilot.onroad.bottom_display import BottomDisplay, BottomDisplayButton, shown_bottom_display
from openpilot.selfdrive.ui.sunnypilot.onroad.developer_ui import DeveloperUiRenderer, DeveloperUiState, get_bottom_dev_ui_offset
from openpilot.selfdrive.ui.sunnypilot.onroad.lane_centering_indicator import LaneCenteringIndicator
from openpilot.selfdrive.ui.sunnypilot.onroad.road_name import RoadNameRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.lateral_mode import lateral_mode
from openpilot.selfdrive.ui.sunnypilot.onroad.rocket_fuel import RocketFuel
from openpilot.selfdrive.ui.sunnypilot.onroad.speed_limit import SpeedLimitRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.smart_cruise_control import SmartCruiseControlRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.turn_signal import TurnSignalController
from openpilot.selfdrive.ui.sunnypilot.onroad.circular_alerts import CircularAlertsRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.speed_renderer import SpeedRenderer
from openpilot.selfdrive.ui.sunnypilot.onroad.steering_mode_button import SteeringModeButton
from openpilot.selfdrive.ui.sunnypilot.onroad.model_speed_button import ModelSpeedButton, MODEL_OFF_COLOR, MODEL_OFF_DIM_COLOR
from openpilot.selfdrive.ui.sunnypilot.onroad.sla_pause_button import SlaPauseButton
from openpilot.selfdrive.ui.ui_state import ui_state, UIStatus
from openpilot.selfdrive.ui.onroad.hud_renderer import HudRenderer, UI_CONFIG, FONT_SIZES, COLORS, CRUISE_DISABLED_CHAR
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached

SLA_ACTIVE_COLOR = rl.Color(0x91, 0x9b, 0x95, 0xff)
SLA_ADJUSTED_COLOR = rl.Color(0, 0xff, 0, 0xff)
ADJUSTED_BOX_GAP = 20
ADJUSTED_BOX_HEIGHT = 170


class HudRendererSP(HudRenderer):
  def __init__(self):
    super().__init__()
    self.developer_ui = DeveloperUiRenderer()
    self.road_name_renderer = RoadNameRenderer()
    self.rocket_fuel = RocketFuel()
    self.speed_limit_renderer = SpeedLimitRenderer()
    self.smart_cruise_control_renderer = SmartCruiseControlRenderer()
    self.turn_signal_controller = TurnSignalController()
    self.circular_alerts_renderer = CircularAlertsRenderer()
    self.speed_renderer = SpeedRenderer()
    self.lane_centering_indicator = LaneCenteringIndicator()
    self._torque_bar = TorqueBar(scale=3.0, always=True)
    self.bottom_display_button = BottomDisplayButton()
    self._alert_layout = AlertRendererSP()  # never drawn: says where an alert goes, so lane centering can stay above it
    self.steering_mode_button = SteeringModeButton()
    self.model_speed_button = ModelSpeedButton()
    self.sla_pause_button = SlaPauseButton()
    self._set_speed_rect: rl.Rectangle | None = None

    self.pcm_cruise_speed: bool = True
    self.show_icbm_status: bool = False
    self.icbm_active_counter: int = 0
    self.speed_cluster: float = 0.0
    self.speed_conv: float = CV.MS_TO_KPH if ui_state.is_metric else CV.MS_TO_MPH

  def _update_state(self) -> None:
    if not ui_state.received_since_started("carState"):
      return

    if ui_state.CP_SP is not None:
      self.pcm_cruise_speed = ui_state.CP_SP.pcmCruiseSpeed
    self.speed_conv = CV.MS_TO_KPH if ui_state.is_metric else CV.MS_TO_MPH
    self.speed_cluster = ui_state.sm['carState'].cruiseState.speedCluster * self.speed_conv

    super()._update_state()
    self.road_name_renderer.update()
    lateral_mode.update()
    self.speed_limit_renderer.update()
    self.smart_cruise_control_renderer.update()
    self.turn_signal_controller.update()
    self.circular_alerts_renderer.update()
    self.speed_renderer.update()
    self.bottom_display_button.update()
    self.lane_centering_indicator.update()

  def _get_icbm_status(self):
    if not self.pcm_cruise_speed and ui_state.sm['carControl'].enabled:
      if round(self.set_speed) != round(self.speed_cluster):
        self.icbm_active_counter = 3 * gui_app.target_fps  # 3 seconds usually
      elif self.icbm_active_counter > 0:
        self.icbm_active_counter -= 1
    else:
      self.icbm_active_counter = 0

    self.show_icbm_status = self.icbm_active_counter > 0

  def _draw_set_speed(self, rect: rl.Rectangle) -> None:
    long_plan_sp = ui_state.sm['longitudinalPlanSP']
    long_override = ui_state.sm['carControl'].cruiseControl.override
    self._get_icbm_status()

    set_speed_width = UI_CONFIG.set_speed_width_metric if ui_state.is_metric else UI_CONFIG.set_speed_width_imperial
    x = rect.x + 60 + (UI_CONFIG.set_speed_width_imperial - set_speed_width) // 2
    y = rect.y + 45

    set_speed_rect = rl.Rectangle(x, y, set_speed_width, UI_CONFIG.set_speed_height)
    self._set_speed_rect = set_speed_rect
    rl.draw_rectangle_rounded(set_speed_rect, 0.35, 10, COLORS.BLACK_TRANSLUCENT)
    rl.draw_rectangle_rounded_lines_ex(set_speed_rect, 0.35, 10, 6, COLORS.BORDER_TRANSLUCENT)

    max_color = COLORS.GREY
    set_speed_color = COLORS.DARK_GREY
    if self.is_cruise_set:
      set_speed_color = COLORS.WHITE
      if long_plan_sp.speedLimit.assist.active:
        set_speed_color = SLA_ACTIVE_COLOR if long_override else rl.Color(0, 0xff, 0, 0xff)
        max_color = SLA_ACTIVE_COLOR if long_override else rl.Color(0x80, 0xd8, 0xa6, 0xff)
      else:
        if ui_state.status == UIStatus.ENGAGED:
          max_color = COLORS.ENGAGED
        elif ui_state.status == UIStatus.DISENGAGED:
          max_color = COLORS.DISENGAGED
        elif ui_state.status == UIStatus.OVERRIDE:
          max_color = COLORS.OVERRIDE

    # "Use Legacy (Chill) Speed Control" on: light blue set speed, over the Speed Limit Assist green (MAX keeps that)
    if self.model_speed_button.visible() and not self.model_speed_button.model_on:
      set_speed_color = MODEL_OFF_COLOR if self.is_cruise_set else MODEL_OFF_DIM_COLOR

    max_str_size = 60 if self.show_icbm_status else 40
    max_str_y = 15 if self.show_icbm_status else 27

    max_text = str(round(self.speed_cluster)) if self.show_icbm_status else tr("MAX")
    max_text_width = measure_text_cached(self._font_semi_bold, max_text, max_str_size).x
    rl.draw_text_ex(
      self._font_semi_bold,
      max_text,
      rl.Vector2(x + (set_speed_width - max_text_width) / 2, y + max_str_y),
      max_str_size,
      0,
      max_color,
    )

    set_speed_text = CRUISE_DISABLED_CHAR if not self.is_cruise_set else str(round(self.set_speed))
    speed_text_width = measure_text_cached(self._font_bold, set_speed_text, FONT_SIZES.set_speed).x
    rl.draw_text_ex(
      self._font_bold,
      set_speed_text,
      rl.Vector2(x + (set_speed_width - speed_text_width) / 2, y + 77),
      FONT_SIZES.set_speed,
      0,
      set_speed_color,
    )

    self._draw_adjusted_speed(set_speed_rect, long_override)

  def _draw_adjusted_speed(self, set_speed_rect: rl.Rectangle, long_override: bool) -> None:
    """Under MAX: the speed Speed Limit Assist is holding the vehicle to, when that is below the set speed (issue #23).
    Hidden otherwise, so it only appears while Assist is actually lowering the speed. On a Rivian without the
    longitudinal kit the limit can also take the truck above MAX (the stalk speed); it shows then too, while Assist
    is the target the planner is following."""
    assist = ui_state.sm['longitudinalPlanSP'].speedLimit.assist
    if not (self.is_cruise_set and assist.active):
      return
    adjusted = assist.vTarget * self.speed_conv
    below = 0. < adjusted < self.set_speed - 0.5
    above = (adjusted > self.set_speed + 0.5 and
             ui_state.sm['longitudinalPlanSP'].longitudinalPlanSource == custom.LongitudinalPlanSP.LongitudinalPlanSource.speedLimitAssist)
    if not (below or above):
      return

    rect = rl.Rectangle(set_speed_rect.x, set_speed_rect.y + set_speed_rect.height + ADJUSTED_BOX_GAP,
                        set_speed_rect.width, ADJUSTED_BOX_HEIGHT)
    rl.draw_rectangle_rounded(rect, 0.35, 10, COLORS.BLACK_TRANSLUCENT)
    rl.draw_rectangle_rounded_lines_ex(rect, 0.35, 10, 6, COLORS.BORDER_TRANSLUCENT)

    title = tr("ADJUSTED")
    title_size = 32
    while title_size > 20 and measure_text_cached(self._font_semi_bold, title, title_size).x > rect.width - 24:
      title_size -= 2
    title_width = measure_text_cached(self._font_semi_bold, title, title_size).x
    title_color = SLA_ACTIVE_COLOR if long_override else rl.Color(0x80, 0xd8, 0xa6, 0xff)
    rl.draw_text_ex(self._font_semi_bold, title, rl.Vector2(rect.x + (rect.width - title_width) / 2, rect.y + 24), title_size, 0,
                    title_color)

    value = str(round(adjusted))
    value_width = measure_text_cached(self._font_bold, value, FONT_SIZES.set_speed).x
    value_color = SLA_ACTIVE_COLOR if long_override else SLA_ADJUSTED_COLOR
    rl.draw_text_ex(self._font_bold, value, rl.Vector2(rect.x + (rect.width - value_width) / 2, rect.y + 62), FONT_SIZES.set_speed, 0,
                    value_color)

  def user_interacting(self) -> bool:
    # the road view skips its own tap action (the sidebar) while the steering-mode wheel, the MAX box, the speed
    # limit sign or the bottom display is pressed
    return ((self.steering_mode_button.visible() and self.steering_mode_button.is_pressed) or
            (self.model_speed_button.visible() and self.model_speed_button.is_pressed) or
            (self.sla_pause_button.visible() and self.sla_pause_button.is_pressed) or
            (self.bottom_display_button.visible() and self.bottom_display_button.is_pressed))

  def _draw_current_speed(self, rect: rl.Rectangle) -> None:
    self.speed_renderer.render(rect)

  def _above_bottom_bars(self, rect: rl.Rectangle) -> rl.Rectangle:
    """rect without the part covered by the developer bar and by a small or mid alert."""
    bottom = rect.y + rect.height - get_bottom_dev_ui_offset()
    alert = get_alert(ui_state.sm)
    if alert and alert.size != AlertSize.full:
      bottom = min(bottom, self._alert_layout._get_alert_rect(rect, alert.size).y)
    return rl.Rectangle(rect.x, rect.y, rect.width, bottom - rect.y)

  def _render(self, rect: rl.Rectangle) -> None:
    self._set_speed_rect = None
    super()._render(rect)

    # the MAX box doubles as the "Use Legacy (Chill) Speed Control" switch while it is on screen
    if self._set_speed_rect is not None and self.model_speed_button.visible():
      self.model_speed_button.render(self._set_speed_rect)

    bottom_display = shown_bottom_display()
    if bottom_display == BottomDisplay.STEERING_ARC:
      torque_rect = rect
      if ui_state.developer_ui in (DeveloperUiState.BOTTOM, DeveloperUiState.BOTH):
        torque_rect = rl.Rectangle(rect.x, rect.y, rect.width, rect.height - get_bottom_dev_ui_offset())
      self._torque_bar.render(torque_rect)

    self.developer_ui.render(rect)
    if bottom_display == BottomDisplay.LANE_CENTERING:
      self.lane_centering_indicator.render(self._above_bottom_bars(rect))
    if self.bottom_display_button.visible():
      self.bottom_display_button.render(self.bottom_display_button.place(rect))
      self.bottom_display_button.draw_label(self._above_bottom_bars(rect))
    self.road_name_renderer.render(rect)
    self.speed_limit_renderer.sla_paused = self.sla_pause_button.visible() and self.sla_pause_button.paused
    self.speed_limit_renderer.render(rect)
    # the sign and its badge double as the switch that pauses Speed Limit Assist for this drive (Rivian)
    if self.speed_limit_renderer.tap_rect is not None and self.sla_pause_button.visible():
      self.sla_pause_button.render(self.speed_limit_renderer.tap_rect)
    self.smart_cruise_control_renderer.render(rect)
    self.turn_signal_controller.render(rect)
    self.circular_alerts_renderer.render(rect)
    self.rocket_fuel.render(rect, ui_state.sm)

    if self.steering_mode_button.visible():
      self.steering_mode_button.render(self.steering_mode_button.place(rect))

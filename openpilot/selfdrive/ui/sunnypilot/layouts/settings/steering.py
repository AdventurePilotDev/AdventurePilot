"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.car.structs import car
from enum import IntEnum

from opendbc.car.rivian.values import RivianFlags
from opendbc.sunnypilot.car.rivian.values import angle_min_speed_max, migrate_angle_min_speed
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.sunnypilot.widgets.list_view import toggle_item_sp, simple_button_item_sp, option_item_sp, LineSeparatorSP
from openpilot.system.ui.widgets.scroller_tici import Scroller
from openpilot.system.ui.widgets import Widget
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.lane_centering_settings import LaneCenteringSettingsLayout
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.lane_change_settings import LaneChangeSettingsLayout
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.mads_settings import MadsSettingsLayout
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.rivian_steer_tune_settings import RivianSteerTuneSettingsLayout
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.steering_sub_layouts.torque_settings import TorqueSettingsLayout


ENABLE_ANGLE_STEERING_DESC = "{main} {note}".format(
  main=tr("Use the Rivian angle-steering harness for hands-off lateral control. When off, steering is exclusively using torque."),
  note=tr("Takes effect after changing from OffRoad to OnRoad."),
)
ANGLE_STEERING_OFFROAD_ONLY = tr("Turn the vehicle off to change this setting.")

LANE_CENTERING_DESC = "{main} {note}".format(
  main=tr("Keep the car in the middle of the painted lane instead of wherever the driving model chooses to sit. " +
          "Only acts when both lane lines are clearly visible, and steps aside for lane changes and turn signals."),
  note=tr("Corrections are small and gentle; a confident model that deliberately moves well off center is left alone. " +
          "Turning this on turns off Blendful."),
)


class PanelType(IntEnum):
  STEERING = 0
  MADS = 1
  LANE_CHANGE = 2
  TORQUE_CONTROL = 3
  LANE_CENTERING = 4
  RIVIAN_STEER_TUNE = 5


class SteeringLayout(Widget):
  def __init__(self):
    super().__init__()

    self._current_panel = PanelType.STEERING
    self._lane_change_settings_layout = LaneChangeSettingsLayout(lambda: self._set_current_panel(PanelType.STEERING))
    self._mads_settings_layout = MadsSettingsLayout(lambda: self._set_current_panel(PanelType.STEERING))
    self._torque_control_layout = TorqueSettingsLayout(lambda: self._set_current_panel(PanelType.STEERING))
    self._lane_centering_layout = LaneCenteringSettingsLayout(lambda: self._set_current_panel(PanelType.STEERING))
    self._rivian_steer_tune_layout = RivianSteerTuneSettingsLayout(lambda: self._set_current_panel(PanelType.STEERING))

    items = self._initialize_items()
    self._scroller = Scroller(items, line_separator=False, spacing=0)

  def _initialize_items(self):
    self._mads_base_desc = tr("Enable the beloved MADS feature. " +
                              "Disable toggle to revert back to stock sunnypilot engagement/disengagement.")
    self._mads_limited_desc = tr("This platform supports limited MADS settings.")
    self._mads_full_desc = tr("This platform supports all MADS settings.")
    self._mads_check_compat_desc = tr("Start the vehicle to check vehicle compatibility.")

    self._mads_toggle = toggle_item_sp(
      param="Mads",
      title=lambda: tr("Modular Assistive Driving System (MADS)"),
      description=self._mads_base_desc,
    )
    self._mads_settings_button = simple_button_item_sp(
      button_text=lambda: tr("Customize MADS"),
      button_width=800,
      callback=lambda: self._set_current_panel(PanelType.MADS)
    )
    self._enable_angle_steering = toggle_item_sp(
      title=lambda: tr("Rivian: Enable angle steering"),
      description=ENABLE_ANGLE_STEERING_DESC,
      param="RivianEnableAngleSteering",
    )
    self._angle_min_speed = option_item_sp(
      param="RivianAngleSteerMinSpeed",
      title=lambda: tr("Rivian: Always-Torque Below Speed"),
      min_value=0,
      max_value=angle_min_speed_max(ui_state.is_metric),
      value_change_step=1,
      description=lambda: (tr("Below this speed, steering always uses torque even when angle steering is enabled. 0 = no minimum. ")
                           + (tr("This is true vehicle speed; the dash may read about 2 km/h higher. ") if ui_state.is_metric else
                              tr("This is true vehicle speed; the dash may read about 1 mph higher. "))
                           + (tr("Steering returns to angle mode only once about 5 km/h above this speed. ") if ui_state.is_metric else
                              tr("Steering returns to angle mode only once about 3 mph above this speed. "))
                           + tr("Takes effect after changing from OffRoad to OnRoad.")),
      label_callback=lambda speed: ("Off" if speed == 0 else f'{speed} km/h' if ui_state.is_metric else f'{speed} mph'),
    )
    # Rivians on torque control (stock or longitudinal harness), with Show Advanced Controls on
    self._rivian_steer_tune_button = simple_button_item_sp(
      button_text=lambda: tr("Rivian: Steering Tune"),
      button_width=800,
      callback=lambda: self._set_current_panel(PanelType.RIVIAN_STEER_TUNE)
    )
    self._lane_centering_toggle = toggle_item_sp(
      param="LaneCenteringEnabled",
      title=lambda: tr("Lane Centering"),
      description=LANE_CENTERING_DESC,
    )
    self._lane_centering_settings_button = simple_button_item_sp(
      button_text=lambda: tr("Customize Lane Centering"),
      button_width=800,
      callback=lambda: self._set_current_panel(PanelType.LANE_CENTERING)
    )
    self._lane_change_settings_button = simple_button_item_sp(
      button_text=lambda: tr("Customize Lane Change"),
      button_width=800,
      callback=lambda: self._set_current_panel(PanelType.LANE_CHANGE)
    )
    self._blinker_control_toggle = toggle_item_sp(
      param="BlinkerPauseLateralControl",
      description=lambda: tr("Pause lateral control with blinker when traveling below the desired speed selected."),
      title=lambda: tr("Pause Lateral Control with Blinker"),
    )
    self._blinker_control_options = option_item_sp(
      param="BlinkerMinLateralControlSpeed",
      title=lambda: tr("Minimum Speed to Pause Lateral Control"),
      min_value=0,
      max_value=255,
      value_change_step=5,
      description="",
      label_callback=lambda speed: f'{speed} {"km/h" if ui_state.is_metric else "mph"}',
    )
    self._blinker_reengage_delay = option_item_sp(
      param="BlinkerLateralReengageDelay",
      title=lambda: tr("Post-Blinker Delay"),
      min_value=0,
      max_value=10,
      value_change_step=1,
      description=lambda: tr("Delay before lateral control resumes after the turn signal ends."),
      label_callback=lambda delay: f'{delay} {"s"}'
    )
    self._torque_control_toggle = toggle_item_sp(
      param="EnforceTorqueControl",
      title=lambda: tr("Enforce Torque Lateral Control"),
      description=lambda: tr("Enable this to enforce sunnypilot to steer with Torque lateral control."),
    )
    self._torque_customization_button = simple_button_item_sp(
      button_text=lambda: tr("Customize Torque Params"),
      button_width=850,
      callback=lambda: self._set_current_panel(PanelType.TORQUE_CONTROL)
    )
    self._nnlc_toggle = toggle_item_sp(
      param="NeuralNetworkLateralControl",
      title=lambda: tr("Neural Network Lateral Control (NNLC)"),
      description=""
    )

    items = [
      self._mads_toggle,
      self._mads_settings_button,
      self._enable_angle_steering,
      self._angle_min_speed,
      self._rivian_steer_tune_button,
      LineSeparatorSP(40),
      self._lane_centering_toggle,
      self._lane_centering_settings_button,
      LineSeparatorSP(40),
      self._lane_change_settings_button,
      LineSeparatorSP(40),
      self._blinker_control_toggle,
      self._blinker_control_options,
      self._blinker_reengage_delay,
      LineSeparatorSP(40),
      self._torque_control_toggle,
      self._torque_customization_button,
      LineSeparatorSP(40),
      self._nnlc_toggle,
    ]
    return items

  def _set_current_panel(self, panel: PanelType):
    self._current_panel = panel

  def _update_state(self):
    super()._update_state()

    torque_allowed = ui_state.CP is not None and ui_state.CP.steerControlType == car.CarParams.SteerControlType.torque
    if ui_state.CP is not None:
      mads_main_desc = self._mads_limited_desc if self._mads_settings_layout._mads_limited_settings() else self._mads_full_desc
      self._mads_toggle.set_description(f"<b>{mads_main_desc}</b><br><br>{self._mads_base_desc}")
    else:
      self._mads_toggle.set_description(f"<b>{self._mads_check_compat_desc}</b><br><br>{self._mads_base_desc}")

    self._mads_toggle.action_item.set_enabled(ui_state.is_offroad())
    self._mads_settings_button.action_item.set_enabled(ui_state.is_offroad() and self._mads_toggle.action_item.get_state())

    # Rivian angle-steering master switch: only for angle-harness Rivians (flag persisted in
    # CarParamsPersistent, so readable offroad), only changeable offroad.
    angle_avail = ui_state.CP is not None and ui_state.CP.brand == "rivian" and bool(ui_state.CP.flags & RivianFlags.ANGLE_HARNESS)
    self._enable_angle_steering.set_visible(angle_avail)
    if angle_avail:
      is_offroad = ui_state.is_offroad()
      self._enable_angle_steering.action_item.set_enabled(is_offroad)
      desc = ENABLE_ANGLE_STEERING_DESC if is_offroad else "<b>" + ANGLE_STEERING_OFFROAD_ONLY + "</b><br>" + ENABLE_ANGLE_STEERING_DESC
      self._enable_angle_steering.set_description(desc)
    # "always torque below speed" is only relevant when angle steering is available and enabled
    self._angle_min_speed.set_visible(angle_avail and self._enable_angle_steering.action_item.get_state())
    # steering tune: torque-control Rivians only (no angle box), behind Show Advanced Controls
    tune_avail = ui_state.CP is not None and ui_state.CP.brand == "rivian" and not (ui_state.CP.flags & RivianFlags.ANGLE_HARNESS)
    self._rivian_steer_tune_button.set_visible(tune_avail and ui_state.params.get_bool("ShowAdvancedControls"))
    # Blendful (Models menu or Sunnylink) can switch this off, so follow the param
    self._lane_centering_toggle.action_item.set_state(ui_state.params.get_bool("LaneCenteringEnabled"))
    self._lane_centering_settings_button.action_item.set_enabled(self._lane_centering_toggle.action_item.get_state())
    self._blinker_control_options.set_visible(self._blinker_control_toggle.action_item.get_state())
    self._blinker_reengage_delay.set_visible(self._blinker_control_toggle.action_item.get_state())

    enforce_torque_enabled = self._torque_control_toggle.action_item.get_state()
    nnlc_enabled = self._nnlc_toggle.action_item.get_state()
    if enforce_torque_enabled and nnlc_enabled:
      self._torque_control_toggle.action_item.set_state(False)
      self._nnlc_toggle.action_item.set_state(False)
      enforce_torque_enabled = False
      nnlc_enabled = False
    jerk_aware_enabled = ui_state.params.get_bool("LateralJerkTorqueController")
    self._nnlc_toggle.action_item.set_enabled(ui_state.is_offroad() and torque_allowed and not enforce_torque_enabled and not jerk_aware_enabled)
    self._torque_control_toggle.action_item.set_enabled(ui_state.is_offroad() and torque_allowed and not nnlc_enabled)
    self._torque_customization_button.action_item.set_enabled(self._torque_control_toggle.action_item.get_state())

  def _render(self, rect):
    if self._current_panel == PanelType.LANE_CENTERING:
      self._lane_centering_layout.render(rect)
    elif self._current_panel == PanelType.RIVIAN_STEER_TUNE:
      self._rivian_steer_tune_layout.render(rect)
    elif self._current_panel == PanelType.LANE_CHANGE:
      self._lane_change_settings_layout.render(rect)
    elif self._current_panel == PanelType.MADS:
      self._mads_settings_layout.render(rect)
    elif self._current_panel == PanelType.TORQUE_CONTROL:
      self._torque_control_layout.render(rect)
    else:
      self._scroller.render(rect)

  def show_event(self):
    self._set_current_panel(PanelType.STEERING)
    # Always-Torque Below Speed is kept in the display units: convert an older mph value, or one from before a units
    # switch, before the control reads it (the car side does the same at the start of a drive)
    if ui_state.is_offroad() and ui_state.CP is not None and ui_state.CP.brand == "rivian":
      migrate_angle_min_speed(ui_state.params)
    self._angle_min_speed.action_item.max_value = angle_min_speed_max(ui_state.is_metric)
    self._scroller.show_event()

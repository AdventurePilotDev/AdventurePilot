"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

When the settings screens (comma 3X and comma four) offer Speed Limit Assist. Same rule as the Sunnylink
settings (settings_ui.json): openpilot longitudinal or ICBM, and not Tesla on a release branch.
"""
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode as SpeedLimitMode


def speed_limit_assist_available() -> bool | None:
  """True or False once the car is known, None before."""
  if ui_state.CP is None or ui_state.CP_SP is None:
    return None
  disallow_in_release = ui_state.CP.brand == "tesla" and ui_state.is_sp_release
  return (ui_state.has_longitudinal_control or ui_state.has_icbm) and not disallow_in_release


def enforce_speed_limit_assist_availability() -> bool:
  """Turns Assist back to Warning where it isn't available. Returns whether Assist can be chosen.
  Not for an unrecognized (mock) car: one failed fingerprint must not downgrade the driver's setting
  (same rule as set_speed_limit_assist_availability in controls)."""
  available = speed_limit_assist_available()
  if available is False and ui_state.CP.brand != "mock":
    if ui_state.params.get("SpeedLimitMode", return_default=True) == int(SpeedLimitMode.assist):
      ui_state.params.put("SpeedLimitMode", int(SpeedLimitMode.warning), block=True)
  return bool(available)

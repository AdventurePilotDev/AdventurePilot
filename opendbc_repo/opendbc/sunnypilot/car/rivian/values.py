"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from enum import IntFlag

from opendbc.car.common.conversions import Conversions as CV

# openpilot-longitudinal set speed range on a Rivian
MAX_SET_SPEED = 85 * CV.MPH_TO_MS
MIN_SET_SPEED = 20 * CV.MPH_TO_MS


def max_cruise_speed(setting: int | None, is_metric: bool) -> float:
  """The Maximum Cruise Speed setting (0 = off) in m/s, kept within the stalk's own 20 to 85 mph. Like sunnypilot's
  speed limit offset, the number is in the units the device shows: km/h when metric, mph otherwise."""
  if not setting or setting <= 0:
    return MAX_SET_SPEED
  return max(MIN_SET_SPEED, min(setting * (CV.KPH_TO_MS if is_metric else CV.MPH_TO_MS), MAX_SET_SPEED))


# "Always-Torque Below Speed" (RivianAngleSteerMinSpeed, 0 = off) is kept in the units the device shows, so Sunnylink can
# label it km/h or mph. It used to be mph whatever the units, so RivianAngleSteerMinSpeedUnit records what the stored
# number is in: 0 = never converted (the old mph value), 1 = mph, 2 = km/h.
ANGLE_MIN_SPEED_PARAM = "RivianAngleSteerMinSpeed"
ANGLE_MIN_SPEED_UNIT_PARAM = "RivianAngleSteerMinSpeedUnit"
ANGLE_MIN_SPEED_UNIT_LEGACY, ANGLE_MIN_SPEED_UNIT_MPH, ANGLE_MIN_SPEED_UNIT_KPH = 0, 1, 2
ANGLE_MIN_SPEED_MAX_MPH = 40
ANGLE_MIN_SPEED_MAX_KPH = 64  # 40 mph


def angle_min_speed_max(is_metric: bool) -> int:
  return ANGLE_MIN_SPEED_MAX_KPH if is_metric else ANGLE_MIN_SPEED_MAX_MPH


def angle_min_speed_ms(value, unit) -> float:
  """The stored Always-Torque Below Speed in m/s (0 = off), read in the unit the marker says, at most 40 mph."""
  try:
    value = int(value or 0)
  except (TypeError, ValueError):
    value = 0
  if value <= 0:
    return 0.
  if unit == ANGLE_MIN_SPEED_UNIT_KPH:
    return min(value, ANGLE_MIN_SPEED_MAX_KPH) * CV.KPH_TO_MS
  return min(value, ANGLE_MIN_SPEED_MAX_MPH) * CV.MPH_TO_MS


def migrate_angle_min_speed(params) -> float:
  """Make the stored Always-Torque Below Speed match the device's units, converting it once if needed (first run after
  the update, or after the driver switches units). Returns the speed in m/s. Rounds to the nearest whole unit, so
  20 mph becomes 32 km/h and back to 20 mph."""
  value = params.get(ANGLE_MIN_SPEED_PARAM, return_default=True)
  unit = params.get(ANGLE_MIN_SPEED_UNIT_PARAM, return_default=True)
  is_metric = params.get_bool("IsMetric")
  want = ANGLE_MIN_SPEED_UNIT_KPH if is_metric else ANGLE_MIN_SPEED_UNIT_MPH
  speed_ms = angle_min_speed_ms(value, unit)
  if unit != want:
    converted = round(speed_ms / (CV.KPH_TO_MS if is_metric else CV.MPH_TO_MS))
    params.put(ANGLE_MIN_SPEED_PARAM, int(min(converted, angle_min_speed_max(is_metric))))
    params.put(ANGLE_MIN_SPEED_UNIT_PARAM, int(want))
    speed_ms = angle_min_speed_ms(converted, want)
  return speed_ms


class RivianFlagsSP(IntFlag):
  LONGITUDINAL_HARNESS_UPGRADE = 1
  ENHANCED_MADS = 2


class RivianSafetyFlagsSP:
  ENHANCED_MADS = 1
  EXTENDED_TORQUE = 2  # a steering tune other than Stock: the panda allows steer_tune.CEILING (torque control only)

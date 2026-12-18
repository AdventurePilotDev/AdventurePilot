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


class RivianFlagsSP(IntFlag):
  LONGITUDINAL_HARNESS_UPGRADE = 1
  ENHANCED_MADS = 2


class RivianSafetyFlagsSP:
  ENHANCED_MADS = 1
  EXTENDED_TORQUE = 2  # a steering tune other than Stock: the panda allows steer_tune.CEILING (torque control only)

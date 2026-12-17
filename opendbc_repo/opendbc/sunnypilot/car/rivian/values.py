"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from enum import IntFlag


class RivianFlagsSP(IntFlag):
  LONGITUDINAL_HARNESS_UPGRADE = 1
  ENHANCED_MADS = 2


class RivianSafetyFlagsSP:
  ENHANCED_MADS = 1
  EXTENDED_TORQUE = 2  # a steering tune other than Stock: the panda allows steer_tune.CEILING (torque control only)

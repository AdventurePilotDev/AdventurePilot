"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
LIMIT_ADAPT_ACC = -1.  # m/s^2 Ideal acceleration for the adapting (braking) phase when approaching speed limits.
LIMIT_MAX_MAP_DATA_AGE = 10.  # s Maximum time to hold to map data, then consider it invalid inside limits controllers.

# Approach profile for a lower speed limit ahead: slow down so the new limit + offset is reached at the change point.
# The first road test (2026-12-13, 20 approaches) with 2 s + 35 m arrived 64 to 101 m (4 to 7 s) early, which felt too
# soon; the dash's camera limit changed typically 35 m before the map's change point (range -89 to +88 m).
# Simulated (OpenpilotTools/speed-limit/sim_approach.py) with the planner's speed-cap braking, 0.3 s actuator lag
# and GPS up to 0.8 s old: worst case +1.2 km/h at the sign when the map's change point is right, +5.8 km/h when the
# real sign is 25 m before it. Peak braking about 0.85 m/s^2.
APPROACH_ACCEL = 0.8  # m/s^2 Braking rate the profile plans for.
APPROACH_T_LAG = 1.0  # s Planner tracking, actuator and GPS delay, covered as distance at the current speed.
APPROACH_D_MARGIN = 15.  # m Error in where the map puts the change point.

# Advisory signs: the Rivian camera reports a yellow "recommended speed" sign (e.g. 25 km/h on a highway slip road)
# in the same field as a real limit. A car reading below this fraction of the limit in force is ignored unless the
# map agrees. A real drop to exactly half (80 to 40 km/h) still counts.
ADVISORY_RATIO = 0.5
ADVISORY_MAP_REF_HOLD = 10.  # s Keep using the last map limit as the reference this long after the map stops giving one.

# Limits below this are treated as no limit, from the map or the car: a bad map value of 4 mph once slowed a stock-harness
# R1T to a stop (Nimijneb's fork, 2026-12-13). 5 mph (8 km/h) still lets real 10 km/h and 10 mph limits through.
LIMIT_MIN = 2.2352  # m/s

# Speed Limit Assist constants
PCM_LONG_REQUIRED_MAX_SET_SPEED = {
  True: (33.3333, 36.1111),  # km/h, (120, 130)
  False: (31.2928, 35.7632),  # mph, (70, 80)
}

CONFIRM_SPEED_THRESHOLD = {
  True: 80,   # km/h
  False: 50,  # mph
}

"""
Custom speed limit offset table (issue #23): drive-at speeds per limit, a floor on the increase (in km/h or mph) for
higher limits, interpolation between table entries.
"""
import math

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.custom_offset import KPH_LIMITS, MPH_LIMITS, MAX_INCREASE, \
  effective_increments, lowest_drive_at, max_drive_at, offset_for, param_name


def _table(limits, overrides):
  return [float(overrides.get(limit, limit)) for limit in limits]


class TestCustomOffset:
  def test_defaults_add_nothing(self):
    inc = effective_increments(_table(KPH_LIMITS, {}), KPH_LIMITS)
    assert all(i == 0. for i in inc)
    assert offset_for(60., inc, KPH_LIMITS) == 0.

  def test_entry_used_as_set(self):
    inc = effective_increments(_table(KPH_LIMITS, {60: 66}), KPH_LIMITS)
    assert math.isclose(offset_for(60., inc, KPH_LIMITS), 6.)
    assert offset_for(50., inc, KPH_LIMITS) == 0.  # lower limits are unaffected

  def test_floor_raises_higher_limits_by_the_same_amount(self):
    # 50 -> 55 is +5 km/h: every higher limit gets at least +5 km/h (not +10%); one already set higher keeps its own.
    inc = effective_increments(_table(KPH_LIMITS, {50: 55, 100: 116}), KPH_LIMITS)
    assert math.isclose(offset_for(80., inc, KPH_LIMITS), 5.)
    assert math.isclose(offset_for(100., inc, KPH_LIMITS), 16.)
    assert math.isclose(offset_for(120., inc, KPH_LIMITS), 16.)  # the floor is now +16 km/h

  def test_values_clipped_to_range(self):
    inc = effective_increments(_table(KPH_LIMITS, {40: 30, 60: 90}), KPH_LIMITS)
    assert inc[KPH_LIMITS.index(40)] == 0.
    assert inc[KPH_LIMITS.index(60)] == 60 * MAX_INCREASE

  def test_interpolated_between_entries(self):
    inc = effective_increments(_table(KPH_LIMITS, {40: 44, 50: 56}), KPH_LIMITS)
    assert math.isclose(offset_for(45., inc, KPH_LIMITS), 5.)

  def test_extrapolated_outside_table(self):
    # 140 -> 154 (+14) and 150 -> 168 (+18): 4 more per 10 km/h beyond the table.
    inc = effective_increments(_table(KPH_LIMITS, {140: 154, 150: 168}), KPH_LIMITS)
    assert math.isclose(offset_for(160., inc, KPH_LIMITS), 22.)
    assert math.isclose(offset_for(200., inc, KPH_LIMITS), 38.)  # +19%
    assert math.isclose(offset_for(250., inc, KPH_LIMITS), 250 * MAX_INCREASE)  # 58 would be +23%: capped at 20%
    # below the table: 20 -> 24 (+4) and 30 -> 36 (+6), so the line gives +2 at 10 km/h
    inc = effective_increments(_table(KPH_LIMITS, {20: 24, 30: 36}), KPH_LIMITS)
    assert math.isclose(offset_for(10., inc, KPH_LIMITS), 2.)
    # never negative: 20 -> 20 and 30 -> 36 would extrapolate below zero at 10 km/h
    inc = effective_increments(_table(KPH_LIMITS, {30: 36}), KPH_LIMITS)
    assert offset_for(10., inc, KPH_LIMITS) == 0.

  def test_no_settings_beyond_table_adds_nothing(self):
    inc = effective_increments(_table(MPH_LIMITS, {}), MPH_LIMITS)
    assert offset_for(100., inc, MPH_LIMITS) == 0. and offset_for(5., inc, MPH_LIMITS) == 0.

  def test_flat_increase_carries_beyond_table(self):
    inc = effective_increments(_table(MPH_LIMITS, {10: 12}), MPH_LIMITS)  # +2 mph everywhere via the floor
    assert math.isclose(offset_for(100., inc, MPH_LIMITS), 2.)
    assert math.isclose(offset_for(5., inc, MPH_LIMITS), 1.)  # 20% of 5 mph caps it

  def test_mph_table(self):
    inc = effective_increments(_table(MPH_LIMITS, {25: 28, 45: 47}), MPH_LIMITS)
    assert math.isclose(offset_for(25., inc, MPH_LIMITS), 3.)
    assert math.isclose(offset_for(45., inc, MPH_LIMITS), 3.)  # 47 is +2, raised to the +3 floor

  def test_param_names_and_ranges(self):
    assert param_name(True, 60) == "SpeedLimitCustomKph60"
    assert param_name(False, 95) == "SpeedLimitCustomMph95"
    assert MPH_LIMITS[-1] == 95
    assert max_drive_at(50) == 60
    assert max_drive_at(25) == 30

  def test_lowest_drive_at_starts_where_a_setting_takes_effect(self):
    # The table on Geomglot's 3X: 60 -> 70 (+10) overrides 70 -> 72, so the 70 control starts at 80, + gives 82.
    drive_at = _table(KPH_LIMITS, {20: 22, 60: 70, 70: 72})
    lowest = dict(zip(KPH_LIMITS, lowest_drive_at(drive_at, KPH_LIMITS), strict=True))
    assert lowest[20] == 20 and lowest[30] == 32 and lowest[60] == 62  # a row's own setting doesn't raise itself
    assert lowest[70] == 80 and lowest[80] == 90 and lowest[150] == 160
    assert all(lowest[lim] <= max_drive_at(lim) for lim in KPH_LIMITS)
    # whatever the control shows is what's used: max(own, lowest) gives the same increase as the floor rule
    inc = effective_increments(drive_at, KPH_LIMITS)
    for lim, v, lo, i in zip(KPH_LIMITS, drive_at, lowest_drive_at(drive_at, KPH_LIMITS), inc, strict=True):
      assert math.isclose(lim + i, max(v, lo))

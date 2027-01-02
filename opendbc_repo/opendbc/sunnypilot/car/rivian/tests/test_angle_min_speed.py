"""Always-Torque Below Speed is kept in the units the device shows, so Sunnylink can label it km/h or mph. It used to be
mph whatever the units: an older value is converted once, and again whenever the driver switches units."""
import pytest

from opendbc.car.common.conversions import Conversions as CV
from opendbc.sunnypilot.car.rivian.values import ANGLE_MIN_SPEED_PARAM as VALUE, ANGLE_MIN_SPEED_UNIT_PARAM as UNIT, \
  ANGLE_MIN_SPEED_UNIT_KPH as KPH, ANGLE_MIN_SPEED_UNIT_LEGACY as LEGACY, ANGLE_MIN_SPEED_UNIT_MPH as MPH, \
  angle_min_speed_max, angle_min_speed_ms, migrate_angle_min_speed


class FakeParams:
  def __init__(self, value=0, unit=LEGACY, metric=False):
    self.store = {VALUE: value, UNIT: unit, "IsMetric": metric}
    self.writes = []

  def get(self, key, return_default=False):
    return self.store[key]

  def get_bool(self, key):
    return bool(self.store[key])

  def put(self, key, value):
    assert isinstance(value, int), "INT params need an int (a str crashes the card daemon)"
    self.store[key] = value
    self.writes.append(key)


class TestReading:
  def test_off(self):
    assert angle_min_speed_ms(0, KPH) == 0.
    assert angle_min_speed_ms(None, MPH) == 0.
    assert angle_min_speed_ms("bad", MPH) == 0.

  def test_units(self):
    assert angle_min_speed_ms(20, MPH) == pytest.approx(20 * CV.MPH_TO_MS)
    assert angle_min_speed_ms(32, KPH) == pytest.approx(32 * CV.KPH_TO_MS)
    # never converted: the old mph value
    assert angle_min_speed_ms(20, LEGACY) == pytest.approx(20 * CV.MPH_TO_MS)

  def test_capped_at_40_mph(self):
    # Sunnylink has one maximum (64) for both units, so 64 "mph" is held to 40
    assert angle_min_speed_ms(64, MPH) == pytest.approx(40 * CV.MPH_TO_MS)
    assert angle_min_speed_ms(64, KPH) == pytest.approx(64 * CV.KPH_TO_MS)
    assert angle_min_speed_max(True) == 64 and angle_min_speed_max(False) == 40


class TestMigration:
  def test_metric_owner_keeps_the_same_speed(self):
    # the hazard: 20 (mph) read as 20 km/h would switch to torque at about 12 mph
    p = FakeParams(value=20, unit=LEGACY, metric=True)
    speed = migrate_angle_min_speed(p)
    assert p.store[VALUE] == 32 and p.store[UNIT] == KPH
    assert speed == pytest.approx(32 * CV.KPH_TO_MS)
    assert abs(speed - 20 * CV.MPH_TO_MS) < 0.5 * CV.KPH_TO_MS

  def test_imperial_owner_unchanged(self):
    p = FakeParams(value=20, unit=LEGACY, metric=False)
    assert migrate_angle_min_speed(p) == pytest.approx(20 * CV.MPH_TO_MS)
    assert p.store[VALUE] == 20 and p.store[UNIT] == MPH

  def test_converts_only_once(self):
    p = FakeParams(value=20, unit=LEGACY, metric=True)
    migrate_angle_min_speed(p)
    p.writes.clear()
    migrate_angle_min_speed(p)
    assert p.writes == [] and p.store[VALUE] == 32

  def test_units_switch_and_back(self):
    p = FakeParams(value=20, unit=MPH, metric=False)
    p.store["IsMetric"] = True
    migrate_angle_min_speed(p)
    assert (p.store[VALUE], p.store[UNIT]) == (32, KPH)
    p.store["IsMetric"] = False
    migrate_angle_min_speed(p)
    assert (p.store[VALUE], p.store[UNIT]) == (20, MPH)

  def test_off_stays_off(self):
    p = FakeParams(value=0, unit=LEGACY, metric=True)
    assert migrate_angle_min_speed(p) == 0.
    assert (p.store[VALUE], p.store[UNIT]) == (0, KPH)

  def test_max_converts_within_range(self):
    p = FakeParams(value=40, unit=LEGACY, metric=True)
    migrate_angle_min_speed(p)
    assert p.store[VALUE] == 64
    p = FakeParams(value=64, unit=KPH, metric=False)
    migrate_angle_min_speed(p)
    assert p.store[VALUE] == 40

  def test_too_high_mph_from_sunnylink_is_written_back_capped(self):
    p = FakeParams(value=60, unit=MPH, metric=True)
    migrate_angle_min_speed(p)
    assert p.store[VALUE] == 64

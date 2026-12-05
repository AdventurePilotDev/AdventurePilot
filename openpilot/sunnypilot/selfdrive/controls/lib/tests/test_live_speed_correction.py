"""Live Learning Speed Correction: the planner learns how far the wheel speed reads above GPS while cruising,
and aims the set speed at the GPS figure. Only the learner and the cruise target are exercised here."""
from types import SimpleNamespace

import pytest

from openpilot.common.constants import CV
from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP

GPS = 'gpsLocationExternal'


class FakeParams:
  def __init__(self, **values):
    self.values = values

  def get_bool(self, key):
    return bool(self.values.get(key, False))

  def get(self, key, return_default=False):
    return self.values.get(key, 0)

  def put(self, key, value):
    assert isinstance(value, int), "SPCruiseSpeedOffset is an INT param"
    self.values[key] = value


class Messages(dict):
  def __init__(self, *args, gps_valid=True, **kwargs):
    super().__init__(*args, **kwargs)
    self.valid = {GPS: gps_valid}


def _learner(offset_kph=0, enabled=True):
  planner = object.__new__(LongitudinalPlannerSP)
  planner.live_speed_correction = enabled
  planner.cruise_speed_offset_ms = offset_kph * CV.KPH_TO_MS if enabled else 0.0
  planner._spd_ewa = float(offset_kph)
  planner._spd_samples = 0
  planner._gps_service = GPS
  planner._params = FakeParams(SPCruiseSpeedOffset=offset_kph)
  return planner


def _sm(v_ego, gps_speed, accuracy=0.2, a_ego=0.0, angle=0.0, engaged=True, gps_valid=True):
  return Messages({
    'carState': SimpleNamespace(vEgo=v_ego, aEgo=a_ego, steeringAngleDeg=angle),
    GPS: SimpleNamespace(speed=gps_speed, speedAccuracy=accuracy),
    'carControl': SimpleNamespace(enabled=engaged),
  }, gps_valid=gps_valid)


def _cruise(planner, sm, frames):
  for _ in range(frames):
    planner._update_speed_learner(sm)


def test_learns_wheels_reading_high_and_aims_cruise_at_gps():
  planner = _learner()
  # wheels read 3 km/h above GPS at about 100 km/h
  _cruise(planner, _sm(v_ego=(100 + 3) * CV.KPH_TO_MS, gps_speed=100 * CV.KPH_TO_MS), 2000)
  assert planner._params.values["SPCruiseSpeedOffset"] == 3
  assert planner.cruise_speed_offset_ms == pytest.approx(3 * CV.KPH_TO_MS)


def test_learning_is_gradual():
  # about 5 s of qualifying cruise (100 samples at 20 Hz) moves a 3 km/h bias only part of the way
  planner = _learner()
  _cruise(planner, _sm(v_ego=(100 + 3) * CV.KPH_TO_MS, gps_speed=100 * CV.KPH_TO_MS), 100)
  assert planner._params.values["SPCruiseSpeedOffset"] == 1


def test_offset_is_capped_at_5_kph():
  planner = _learner()
  _cruise(planner, _sm(v_ego=(100 + 12) * CV.KPH_TO_MS, gps_speed=100 * CV.KPH_TO_MS), 3000)
  assert planner._params.values["SPCruiseSpeedOffset"] == 5


@pytest.mark.parametrize("why, kwargs", [
  ("poor fix", {"accuracy": 0.8}),
  ("too slow for GPS", {"v_ego": 7.0, "gps_speed": 6.0}),
  ("accelerating", {"a_ego": 0.5}),
  ("turning", {"angle": 10.0}),
  ("openpilot not driving", {"engaged": False}),
  ("no GPS", {"gps_valid": False}),
])
def test_only_learns_during_steady_cruising(why, kwargs):
  planner = _learner()
  sm_kwargs = {"v_ego": (100 + 3) * CV.KPH_TO_MS, "gps_speed": 100 * CV.KPH_TO_MS} | kwargs
  _cruise(planner, _sm(**sm_kwargs), 2000)
  assert planner._spd_samples == 0, why
  assert planner._params.values["SPCruiseSpeedOffset"] == 0, why


def test_off_ignores_a_stored_offset():
  # the speedometer drops the correction when the setting is off; cruise must too, or the two disagree
  planner = _learner(offset_kph=3, enabled=False)
  assert planner.cruise_speed_offset_ms == 0.0

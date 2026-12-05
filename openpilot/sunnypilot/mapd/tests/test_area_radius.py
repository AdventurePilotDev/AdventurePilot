"""The "Around Me" distance setting: steps in the driver's units, always stored in km."""
import pytest

from openpilot.sunnypilot.mapd.area_radius import radius_km_from_step, radius_label, radius_step_from_km, radius_steps


@pytest.mark.parametrize("metric", [True, False])
def test_every_step_round_trips(metric):
  for step in range(1, radius_steps(metric) + 1):
    assert radius_step_from_km(radius_km_from_step(step, metric), metric) == step


def test_ranges():
  assert radius_label(1, True) == "50 km" and radius_label(radius_steps(True), True) == "800 km"
  assert radius_label(1, False) == "25 mi" and radius_label(radius_steps(False), False) == "500 mi"
  assert radius_km_from_step(radius_steps(False), False) == 805  # 500 miles


def test_switching_units_keeps_about_the_same_distance():
  assert radius_step_from_km(250, metric=False) == 6   # 250 km shows as 150 mi
  assert radius_step_from_km(radius_km_from_step(6, False), metric=True) == 5  # 150 mi (241 km) shows as 250 km


def test_out_of_range_values_are_clamped():
  assert radius_step_from_km(0, True) == 1
  assert radius_step_from_km(5000, True) == radius_steps(True)
  assert radius_step_from_km(5000, False) == radius_steps(False)

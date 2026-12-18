"""Rivian without the longitudinal kit (comma harness): the speed limit + offset is the cruising speed whenever Speed
Limit Assist has one, and the stalk speed is the fallback when it has none (issue #23).

The stalk can only set the speed the truck is already doing, so without this a truck engaged at 30 mph in a 65 zone
would stay at 30. With the kit, the wheel buttons set the speed and Assist only ever lowers it, as before.
"""
from types import SimpleNamespace

import pytest

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX, V_CRUISE_UNSET
from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP

Source = custom.LongitudinalPlanSP.LongitudinalPlanSource
MPH = CV.MPH_TO_MS
UNSET = float(V_CRUISE_UNSET)


def _source(v=UNSET, a=0.):
  return SimpleNamespace(output_v_target=v, output_a_target=a)


def _planner(limit_sets_speed: bool, sla_v: float, curve_v: float = UNSET, max_mph: float = 0):
  planner = object.__new__(LongitudinalPlannerSP)
  planner.cruise_speed_offset_ms = 0.
  planner.limit_sets_speed = limit_sets_speed
  planner.max_cruise_speed = max_mph * MPH if max_mph else V_CRUISE_MAX * CV.KPH_TO_MS
  planner.mpc = SimpleNamespace(v_cruise_for_stop_gate=0.)
  governor = _source()
  governor.throttle_scale = lambda: 1.
  planner.scc = SimpleNamespace(update=lambda *a: None, vision=_source(), map=_source(), curve=_source(curve_v), governor=governor)
  planner.resolver = SimpleNamespace(update=lambda *a: None, speed_limit_valid=sla_v < UNSET, speed_limit_last_valid=False,
                                     speed_limit=0., speed_limit_final_last=0., distance=0., approach_v_target=0.,
                                     next_speed_limit_final=0., limit_event=False)
  planner.sla = SimpleNamespace(update=lambda *a: None, output_v_target=sla_v, output_a_target=0.)
  planner.events_sp = None
  return planner


def _sm(set_speed):
  return {
    'carState': SimpleNamespace(vCruiseCluster=set_speed * CV.MS_TO_KPH),
    'carControl': SimpleNamespace(enabled=True, cruiseControl=SimpleNamespace(override=False)),
  }


def _target(planner, set_speed, v_ego=30 * MPH):
  v, _ = planner.update_targets(_sm(set_speed), v_ego, 0., set_speed)
  return v


class TestCommaHarness:
  def test_limit_above_the_stalk_speed_wins(self):
    # engaged at 30, limit 65 + 10: cruise at 75
    planner = _planner(True, sla_v=75 * MPH)
    assert _target(planner, 30 * MPH) == pytest.approx(75 * MPH)
    assert planner.source == Source.speedLimitAssist

  def test_limit_below_the_stalk_speed_wins(self):
    planner = _planner(True, sla_v=45 * MPH)
    assert _target(planner, 70 * MPH) == pytest.approx(45 * MPH)

  def test_no_limit_falls_back_to_the_stalk_speed(self):
    # no limit, or Assist stepped aside by the driver: the stalk speed, not 90
    planner = _planner(True, sla_v=UNSET)
    assert _target(planner, 62 * MPH) == pytest.approx(62 * MPH)
    assert planner.source == Source.cruise

  def test_curve_still_caps(self):
    planner = _planner(True, sla_v=75 * MPH, curve_v=50 * MPH)
    assert _target(planner, 30 * MPH) == pytest.approx(50 * MPH)
    assert planner.source == Source.curveSpeed

  def test_never_above_the_old_ceiling(self):
    planner = _planner(True, sla_v=120 * MPH)
    assert _target(planner, 30 * MPH) == pytest.approx(V_CRUISE_MAX * CV.KPH_TO_MS)


class TestMaximumCruiseSpeed:
  # towing: Maximum Cruise Speed 65, limit 70 + offset 10
  def test_limit_above_the_maximum_is_held_to_it(self):
    planner = _planner(True, sla_v=80 * MPH, max_mph=65)
    assert _target(planner, 30 * MPH) == pytest.approx(65 * MPH)
    # Assist stays the source and reports the speed it holds, so the ADJUSTED box shows 65, not 80
    assert planner.source == Source.speedLimitAssist
    assert planner.sla.output_v_target == pytest.approx(65 * MPH)

  def test_limit_below_the_maximum_still_slows(self):
    planner = _planner(True, sla_v=45 * MPH, max_mph=65)
    assert _target(planner, 60 * MPH) == pytest.approx(45 * MPH)

  def test_no_limit_uses_the_stalk_speed(self):
    # the car side already holds the stalk speed at or under the maximum
    planner = _planner(True, sla_v=UNSET, max_mph=65)
    assert _target(planner, 60 * MPH) == pytest.approx(60 * MPH)


class TestWithTheKit:
  def test_limit_above_the_set_speed_does_not_raise_it(self):
    planner = _planner(False, sla_v=75 * MPH)
    assert _target(planner, 60 * MPH) == pytest.approx(60 * MPH)
    assert planner.source == Source.cruise

  def test_limit_below_the_set_speed_lowers_it(self):
    planner = _planner(False, sla_v=45 * MPH)
    assert _target(planner, 60 * MPH) == pytest.approx(45 * MPH)

  def test_maximum_cruise_speed_does_not_apply(self):
    planner = _planner(False, sla_v=75 * MPH, max_mph=65)
    assert _target(planner, 80 * MPH) == pytest.approx(75 * MPH)

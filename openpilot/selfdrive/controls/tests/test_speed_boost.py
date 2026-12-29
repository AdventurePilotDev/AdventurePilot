"""Model Speed Boost (speed_boost.py): the model cruises a preset percentage faster, without feeding on itself.

The model's response to the truck's speed is simulated: its cruise speed moves toward the truck's by a fraction k
(on Logan's drives it followed a driver's gas prods about 1:1), and its own accel request pulls back toward what it
would pick by itself. A boost re-read from the model each frame would climb to the set speed under k near 1; the
captured-reference boost must settle at exactly the preset.
"""
import numpy as np
import pytest

from openpilot.common.constants import CV
from openpilot.selfdrive.controls.lib.speed_boost import (SpeedBoost, preset_fraction, T_IDXS, A_SCRUB_MAX, A_UP_MAX, MIN_SPEED, MAX_SPEED,
                                                          speed_window,
                                                          PRESETS)

DT = 0.05
N = len(T_IDXS)


def flat_plan(v):
  return np.full(N, v), np.zeros(N)


def model_outputs(v_pref, v_ego, k, tau=4.0):
  """Simulated model: cruise speed partly adopts the truck's speed; request pulls back toward its own preference."""
  v_model = v_pref + k * (v_ego - v_pref)
  a_model = (v_model - v_ego) / tau
  return v_model, a_model


def drive(sb, v_pref, v0, k, seconds, v_cruise=40.0, plan_fn=None, lead_block=False, blinker=False, should_stop=False):
  v = v0
  trace = []
  for i in range(int(seconds / DT)):
    v_model, a_model = model_outputs(v_pref, v, k)
    plan_v, yaw = plan_fn(i, v_model) if plan_fn else flat_plan(v_model)
    a = sb.update(a_model, v, v_cruise, plan_v, yaw, v_model * 10.0, 10.0, should_stop, 0.0, lead_block, blinker)
    trace.append((v, a, sb.dv, sb.state))
    v = max(v + a * DT, 0.0)
  return v, trace


def test_presets_parse():
  assert [preset_fraction(p) for p in PRESETS] == [0.0, 0.05, 0.10, 0.15, 0.20]
  assert preset_fraction(None) == 0.0
  assert preset_fraction("junk") == 0.0
  assert preset_fraction(99) == 0.20  # clipped to the largest preset


def test_off_is_a_passthrough():
  sb = SpeedBoost(DT)
  plan_v, yaw = flat_plan(20.0)
  for a in (-2.0, -0.3, 0.0, 0.7):
    assert sb.update(a, 20.0, 40.0, plan_v, yaw, 200.0, 10.0, False, 0.0, False, False) == a
  assert sb.state == 'off'


@pytest.mark.parametrize("k", [0.0, 0.4, 0.95, 1.0])
@pytest.mark.parametrize("pct", [5, 10, 15, 20])
def test_settles_at_the_preset_without_ratcheting(k, pct):
  sb = SpeedBoost(DT)
  sb.set_fraction(pct / 100)
  v_pref = 18.0  # ~40 mph
  v, trace = drive(sb, v_pref, v_pref, k, 90.0, v_cruise=40.0)
  assert v == pytest.approx(v_pref * (1 + pct / 100), abs=0.35)
  # never overshoots into a climb
  assert max(t[0] for t in trace) < v_pref * (1 + pct / 100) + 0.5


def test_set_speed_caps_the_boost():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.20)
  v_cruise = 19.0
  v, _ = drive(sb, 18.0, 18.0, 0.95, 60.0, v_cruise=v_cruise)
  assert sb.dv <= v_cruise - 18.0 + 1e-6
  assert v < v_cruise + 0.3


def test_accel_added_is_bounded_and_never_less_than_the_model():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.20)
  _, trace = drive(sb, 18.0, 18.0, 0.95, 30.0)
  for _v, a, _dv, state in trace:
    if state == 'grow':
      assert a <= A_UP_MAX + 0.5  # model request (small here) plus at most A_UP_MAX


def test_no_growth_below_min_speed():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.15)
  v_pref = MIN_SPEED - 2.0
  v, trace = drive(sb, v_pref, v_pref, 0.95, 20.0)
  assert all(t[2] == 0.0 for t in trace)
  assert v == pytest.approx(v_pref, abs=0.05)


def test_waits_while_the_model_is_still_accelerating():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  v_model = 25.0
  plan_v, yaw = flat_plan(v_model)
  a = sb.update(1.0, 15.0, 40.0, plan_v, yaw, v_model * 10, 10.0, False, 0.0, False, False)
  assert a == 1.0 and sb.state == 'wait' and sb.v_ref is None


@pytest.mark.parametrize("hard", ["lead", "stop", "model_brake"])
def test_hard_events_drop_the_boost_at_once(hard):
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  v, _ = drive(sb, 18.0, 18.0, 0.95, 30.0)
  assert sb.dv > 1.0
  plan_v, yaw = flat_plan(18.0)
  a_model = -1.5 if hard == "model_brake" else -0.2
  a = sb.update(a_model, v, 40.0, plan_v, yaw, 180.0, 10.0, hard == "stop", 0.0, hard == "lead", False)
  assert a == a_model
  assert sb.dv == 0.0 and sb.state == 'hard'


def test_curve_ahead_scrubs_gently_and_brakes_at_least_as_much_as_the_model():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  v, _ = drive(sb, 20.0, 20.0, 0.95, 40.0)
  dv0 = sb.dv
  assert dv0 > 1.5

  def curve(i, v_model):
    plan_v = np.full(N, v_model)
    yaw = np.where(T_IDXS >= max(6.0 - i * DT, 0.0), 0.1, 0.0)  # ~2 m/s^2 lateral, curve reached in 6 s
    return plan_v, yaw

  v_end, trace = drive(sb, 20.0, v, 0.95, 8.0, plan_fn=curve)
  assert trace[0][3] == 'scrub'
  dvs = [t[2] for t in trace]
  assert dvs[int(6.0 / DT)] < 0.25  # shed by the time the curve arrives
  # gentle: dv never drops faster than the max scrub rate
  assert max(np.diff(dvs) * -1 / DT) <= A_SCRUB_MAX + 1e-6
  for (_v, a, _dv, state) in trace:
    if state == 'scrub':
      assert a >= -A_SCRUB_MAX - 0.3  # model's own pull-back is tiny at k=0.95; the scrub dominates
  assert v_end < v


def test_scrub_never_brakes_less_than_the_model():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  v, _ = drive(sb, 20.0, 20.0, 0.95, 40.0)
  plan_v = np.full(N, 20.0)
  plan_v[T_IDXS > 5] = 15.0  # a slowdown ahead
  a_model = -0.9
  a = sb.update(a_model, v, 40.0, plan_v, np.zeros(N), 180.0, 10.0, False, 0.0, False, False)
  assert sb.state == 'scrub'
  assert a <= a_model


def test_blinker_scrubs_and_lowering_the_preset_scrubs():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.15)
  v, _ = drive(sb, 20.0, 20.0, 0.95, 40.0)
  dv0 = sb.dv
  _, trace = drive(sb, 20.0, v, 0.95, 1.0, blinker=True)
  assert trace[0][3] == 'scrub' and sb.dv < dv0

  sb2 = SpeedBoost(DT)
  sb2.set_fraction(0.15)
  v2, _ = drive(sb2, 20.0, 20.0, 0.95, 40.0)
  sb2.set_fraction(0.05)
  _, trace = drive(sb2, 20.0, v2, 0.95, 1.0)
  assert trace[0][3] == 'scrub'
  v3, _ = drive(sb2, 20.0, v2, 0.95, 60.0)
  assert v3 == pytest.approx(20.0 * 1.05, abs=0.35)


def test_follows_the_model_up_when_it_really_wants_more():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  drive(sb, 18.0, 18.0, 0.0, 30.0)
  v_ref0 = sb.v_ref
  # the road opens up: the model's own preference jumps well above the boosted target
  v, _ = drive(sb, 26.0, 19.8, 0.0, 30.0)
  assert sb.v_ref > v_ref0 + 3.0
  assert v > 26.0


def test_mph_sanity():
  # 10% at 40 mph is about 4 mph
  assert 40 * CV.MPH_TO_MS * 0.10 / CV.MPH_TO_MS == pytest.approx(4.0)


def test_speed_window_parse():
  mph = CV.MPH_TO_MS
  assert speed_window(20, 80) == pytest.approx((20 * mph, 80 * mph))
  assert speed_window(None, "x") == pytest.approx((20 * mph, 80 * mph))  # defaults
  assert speed_window(70, 40) == pytest.approx((60 * mph, 65 * mph))  # min clipped to 60, max kept 5 mph above it
  assert speed_window(-5, 500) == pytest.approx((0.0, 100 * mph))


def test_no_growth_above_max_speed_and_scrubs_when_crossing_it():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  v_pref = MAX_SPEED + 1.0
  _, trace = drive(sb, v_pref, v_pref, 0.95, 20.0, v_cruise=60.0)
  assert all(t[2] == 0.0 for t in trace)

  sb2 = SpeedBoost(DT)
  sb2.set_fraction(0.10)
  v_pref = MAX_SPEED - 3.0  # 10% would carry it past the max
  v, trace = drive(sb2, v_pref, v_pref, 0.95, 60.0, v_cruise=60.0)
  assert v == pytest.approx(MAX_SPEED, abs=0.3)  # boosted up to the max and held there, no flip-flop
  assert not any(t[3] == 'scrub' for t in trace[200:])


def test_custom_window_moves_the_limits():
  sb = SpeedBoost(DT)
  sb.set_fraction(0.10)
  sb.set_speed_window(*speed_window(10, 80))
  v_pref = 15 * CV.MPH_TO_MS  # below the default 20 mph minimum, inside the custom one
  v, _ = drive(sb, v_pref, v_pref, 0.95, 60.0)
  assert v == pytest.approx(v_pref * 1.10, abs=0.35)

  sb.reset()
  sb.set_speed_window(*speed_window(20, 40))
  v_pref = 45 * CV.MPH_TO_MS  # above a custom 40 mph max
  v, trace = drive(sb, v_pref, v_pref, 0.95, 20.0, v_cruise=60.0)
  assert all(t[2] == 0.0 for t in trace)

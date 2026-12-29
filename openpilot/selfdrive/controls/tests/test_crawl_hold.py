import numpy as np
import pytest

from openpilot.selfdrive.controls.lib.drive_helpers import (CrawlHold, plan_is_straight, plan_curvature, CRAWL_BLEND_S,
                                                            CRAWL_BLEND_BEND_S, CRAWL_TRACK_TAU)

DT = 0.05
X = np.linspace(0.0, 20.0, 33)
STRAIGHT = np.zeros(33)
BEND = 0.02 * X ** 2 / 2  # a 50 m radius turn: 1 m off at 10 m
SHORT_X = np.linspace(0.0, 1.0, 33)  # a stopping plan
MID_X = np.linspace(0.0, 6.0, 33)  # straight but too short to track


def gentle(k):  # a path that stays under the straight threshold but has a curvature of k
  return k * X ** 2 / 2


class TestPlanIsStraight:
  def test_straight(self):
    assert plan_is_straight(X, STRAIGHT)
    assert plan_is_straight(X, np.full(33, 0.2))

  def test_bend(self):
    assert not plan_is_straight(X, BEND)
    assert not plan_is_straight(X, -BEND)

  def test_short_plan_counts_as_straight(self):
    assert plan_is_straight(SHORT_X, 5.0 * SHORT_X)


class TestPlanCurvature:
  def test_fits_a_circle(self):
    assert plan_curvature(X, gentle(0.004)) == pytest.approx(0.004, rel=1e-6)
    assert plan_curvature(X, STRAIGHT) == 0.0

  def test_short_plan_has_none(self):
    assert plan_curvature(MID_X, np.zeros(33)) is None
    assert plan_curvature(SHORT_X, np.zeros(33)) is None


class TestCrawlHold:
  def test_off_passes_through(self):
    h = CrawlHold()
    assert h.update(0.03, 0.0, 1.0, X, STRAIGHT, 0.0, True) == 0.03

  def test_above_hold_speed_passes_through(self):
    h = CrawlHold()
    assert h.update(0.03, 0.0, 3.5, X, STRAIGHT, 3.0, True) == 0.03

  def test_lat_inactive_passes_through_and_resets(self):
    h = CrawlHold()
    assert h.update(0.03, 0.001, 1.0, MID_X, STRAIGHT, 3.0, True) == 0.001
    assert h.update(0.03, 0.001, 1.0, MID_X, STRAIGHT, 3.0, False) == 0.03
    assert h.hold is None and not h.holding

  def test_short_plan_holds_the_entry_value_through_crawl_noise(self):
    h = CrawlHold()
    out = [h.update(k, 0.0015 if i == 0 else 0.0, 2.9 - 0.1 * i, MID_X, STRAIGHT, 3.0, True)
           for i, k in enumerate([0.02, -0.03, 0.05, -0.04])]
    assert out == [0.0015] * 4

  def test_entry_settles_on_the_approach_average_not_the_last_instant(self):
    h = CrawlHold()
    for _ in range(100):  # 5 s approach averaging ~0.001
      h.update(0.001, 0.001, 4.0, X, STRAIGHT, 3.0, True)
    # the request wiggles to 0.006 just before the hold speed; the hold enters from there
    out = [h.update(0.03, 0.006, 2.9, MID_X, STRAIGHT, 3.0, True) for _ in range(40)]
    assert out[0] == pytest.approx(0.006 + (0.001 - 0.006) * (1 - np.exp(-DT / 0.5)), rel=1e-6)
    assert out[-1] == pytest.approx(0.001, abs=1e-4)

  def test_moving_on_a_long_plan_eases_toward_the_path_curvature(self):
    h = CrawlHold()
    out = [h.update(0.04 * (-1) ** i, 0.005, 2.0, X, gentle(0.001), 3.0, True) for i in range(int(3 * CRAWL_TRACK_TAU / DT))]
    assert abs(out[1] - out[0]) < 0.001  # calm: no crawl noise gets through
    assert out[-1] == pytest.approx(0.001, abs=0.0003)

  def test_standstill_holds_still_even_on_a_long_plan(self):
    h = CrawlHold()
    out = [h.update(0.04, 0.005, 0.0, X, gentle(0.002), 3.0, True) for _ in range(100)]
    assert out == [0.005] * 100

  def test_release_above_speed_crossfades(self):
    h = CrawlHold()
    h.update(0.0, 0.0, 2.0, MID_X, STRAIGHT, 3.0, True)
    n = int(round(CRAWL_BLEND_S / DT))
    out = [h.update(0.01, 0.0, 3.2, X, STRAIGHT, 3.0, True) for _ in range(n + 2)]
    assert out[0] == pytest.approx(0.01 * DT / CRAWL_BLEND_S)
    assert np.all(np.diff(out[:n]) > 0)
    assert out[n:] == [0.01, 0.01]  # then the live request, unchanged
    assert h.update(-0.02, 0.01, 3.2, X, STRAIGHT, 3.0, True) == -0.02

  def test_bend_leaves_quickly_and_the_hold_restarts_from_where_the_command_is(self):
    h = CrawlHold()
    assert h.update(0.02, 0.0, 2.0, MID_X, STRAIGHT, 3.0, True) == 0.0
    n = int(round(CRAWL_BLEND_BEND_S / DT))
    out = [h.update(0.02, 0.0, 2.0, X, BEND, 3.0, True) for _ in range(n + 1)]
    assert out[-1] == 0.02  # a turn from a stop gets the model within the short crossfade
    assert h.update(-0.03, 0.02, 2.0, MID_X, STRAIGHT, 3.0, True) == 0.02  # back to straight: hold where the turn left it

  def test_reentering_mid_crossfade_has_no_jump(self):
    h = CrawlHold()
    h.update(0.0, 0.0, 2.0, MID_X, STRAIGHT, 3.0, True)
    k = h.update(0.01, 0.0, 3.2, X, STRAIGHT, 3.0, True)
    k = h.update(0.01, k, 3.2, X, STRAIGHT, 3.0, True)
    assert h.update(0.05, k, 2.9, MID_X, STRAIGHT, 3.0, True) == k


def test_always_returns_a_plain_float():
  # modeld assigns the result to a capnp field, which raises on numpy scalars (crashed modeld on the bench)
  h = CrawlHold()
  seq = [(np.float32(0.004), 4.0, X, STRAIGHT), (np.float32(0.03), 2.9, MID_X, STRAIGHT), (np.float32(0.03), 2.0, X, gentle(0.001)),
         (np.float32(0.03), 0.0, X, gentle(0.001)), (np.float32(0.01), 3.2, X, STRAIGHT), (np.float32(0.02), 2.0, X, BEND)]
  prev = 0.0
  for k, v, px, py in seq * 5:
    prev = h.update(k, prev, v, px, py, 3.0, True)
    assert type(prev) is float
  assert type(CrawlHold().update(np.float32(0.01), 0.0, 1.0, X, STRAIGHT, 0.0, True)) is float

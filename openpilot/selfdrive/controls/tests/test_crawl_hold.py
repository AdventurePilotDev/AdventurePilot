import numpy as np

from openpilot.selfdrive.controls.lib.drive_helpers import CrawlHold, plan_is_straight

X = np.linspace(0.0, 20.0, 33)
STRAIGHT = np.zeros(33)
BEND = 0.02 * X ** 2 / 2  # a 50 m radius turn: 1 m off at 10 m
SHORT_X = np.linspace(0.0, 1.0, 33)  # a stopping plan


class TestPlanIsStraight:
  def test_straight(self):
    assert plan_is_straight(X, STRAIGHT)
    assert plan_is_straight(X, np.full(33, 0.2))

  def test_bend(self):
    assert not plan_is_straight(X, BEND)
    assert not plan_is_straight(X, -BEND)

  def test_short_plan_counts_as_straight(self):
    assert plan_is_straight(SHORT_X, 5.0 * SHORT_X)


class TestCrawlHold:
  def test_off_passes_through(self):
    h = CrawlHold()
    assert h.update(0.03, 0.0, 1.0, X, STRAIGHT, 0.0, True) == 0.03

  def test_above_hold_speed_passes_through(self):
    h = CrawlHold()
    assert h.update(0.03, 0.0, 3.5, X, STRAIGHT, 3.0, True) == 0.03

  def test_lat_inactive_passes_through_and_resets(self):
    h = CrawlHold()
    assert h.update(0.03, 0.001, 1.0, X, STRAIGHT, 3.0, True) == 0.001
    assert h.update(0.03, 0.001, 1.0, X, STRAIGHT, 3.0, False) == 0.03
    assert h.hold is None

  def test_straight_path_holds_the_entry_value_through_crawl_noise(self):
    h = CrawlHold()
    out = [h.update(k, 0.0015 if i == 0 else 0.0, 2.9 - 0.1 * i, X, STRAIGHT, 3.0, True)
           for i, k in enumerate([0.02, -0.03, 0.05, -0.04])]
    assert out == [0.0015] * 4

  def test_bend_passes_and_the_hold_follows_it(self):
    h = CrawlHold()
    assert h.update(0.02, 0.0, 2.0, X, STRAIGHT, 3.0, True) == 0.0
    assert h.update(0.02, 0.0, 2.0, X, BEND, 3.0, True) == 0.02  # a turn from a stop gets the model
    assert h.update(-0.03, 0.02, 2.0, X, STRAIGHT, 3.0, True) == 0.02  # back to straight: hold where the turn left it

  def test_hold_released_above_speed(self):
    h = CrawlHold()
    h.update(0.02, 0.0, 2.0, X, STRAIGHT, 3.0, True)
    assert h.update(0.01, 0.0, 3.0, X, STRAIGHT, 3.0, True) == 0.01
    assert h.hold is None

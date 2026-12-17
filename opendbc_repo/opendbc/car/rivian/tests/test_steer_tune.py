"""Steering tunes (steer_tune.py): every tune the settings can produce stays inside the panda's limits for that drive,
only torque-control trucks get one, and the controller never uses more than the panda allows."""
import re
from pathlib import Path
from types import SimpleNamespace

import numpy as np
import pytest

from opendbc.car import structs
from opendbc.car.rivian import steer_tune
from opendbc.car.rivian.ext_controller import ExternalController
from opendbc.car.rivian.tests.test_harness_configs import _get_cp, _mock_cs
from opendbc.car.rivian.values import CRAWL_HOLD_SPEED, LAT_SMOOTH_SECONDS
from opendbc.sunnypilot.car.interfaces import _initialize_rivian_steer_tune
from opendbc.sunnypilot.car.rivian.values import RivianSafetyFlagsSP

RIVIAN_H = Path(__file__).parents[3] / "safety" / "modes" / "rivian.h"


def _panda_limits(name: str):
  """(lookup x, lookup y, rate up, rate down) of a TorqueSteeringLimits block in rivian.h, read from the source."""
  src = RIVIAN_H.read_text()
  block = re.search(r"TorqueSteeringLimits " + name + r" = \{(.*?)\n  \};", src, re.S).group(1)
  lookup = re.search(r"\.max_torque_lookup = \{\s*\{([^}]*)\},\s*\{([^}]*)\}", block)
  xs = [float(v.strip().rstrip("f")) for v in lookup.group(1).split(",") if v.strip()]
  ys = [float(v.strip().rstrip("f")) for v in lookup.group(2).split(",") if v.strip()]
  up = int(re.search(r"\.max_rate_up = (\d+)", block).group(1))
  down = int(re.search(r"\.max_rate_down = (\d+)", block).group(1))
  return xs, ys, up, down


STOCK_PANDA = _panda_limits("RIVIAN_STEERING_LIMITS")
EXTENDED_PANDA = _panda_limits("RIVIAN_EXTENDED_STEERING_LIMITS")
SPEEDS = np.arange(0.0, 40.0, 0.1)


def _settings(**kw):
  return lambda key: kw.get(key)


def _all_tunes():
  yield from steer_tune.PRESETS.values()
  for low in range(0, 101, 10):
    for high in range(0, 101, 10):
      for up in range(steer_tune.DELTA_UP_RANGE[0], steer_tune.DELTA_UP_RANGE[1] + 1):
        for down in range(steer_tune.DELTA_DOWN_RANGE[0], steer_tune.DELTA_DOWN_RANGE[1] + 1):
          yield steer_tune.SteerTune(low, high, up, down)


def _panda_max_torque(panda, speed):
  """lateral.h steer_torque_cmd_checks with dynamic_max_torque: the lookup 1 m/s slower plus 1, truncated, capped at
  .max_torque (the lookup's peak here)."""
  xs, ys, _, _ = panda
  return np.minimum(np.trunc(np.interp(speed - 1.0, xs, ys) + 1.0), max(ys))


def _within(tune, panda):
  _, _, up, down = panda
  bp, v = tune.lookup
  software = np.round(np.interp(SPEEDS, bp, v))  # ext_controller: round(np.interp(vEgoRaw, lookup))
  return bool(np.all(software <= _panda_max_torque(panda, SPEEDS))) and tune.delta_up <= up and tune.delta_down <= down


class TestSteerTuneLimits:
  def test_every_tune_within_extended_panda(self):
    for tune in _all_tunes():
      assert _within(tune, EXTENDED_PANDA), tune

  def test_stock_within_stock_panda(self):
    assert _within(steer_tune.STOCK, STOCK_PANDA)
    assert steer_tune.STOCK.lookup[1] == steer_tune.STOCK_V

  def test_ceiling_is_reachable(self):
    # the extended panda limits are no looser than they need to be at the 13/25/27 m/s points
    top = steer_tune.SteerTune(100, 100, 4, 7)
    assert top.lookup[1] == steer_tune.CEILING_V
    xs, ys, up, down = EXTENDED_PANDA
    assert (up, down) == (top.delta_up, top.delta_down)
    for x, y in zip(xs, ys, strict=True):
      assert round(float(np.interp(x, *top.lookup))) <= y
    assert round(float(np.interp(25.0, *top.lookup))) == 325 and round(float(np.interp(27.0, *top.lookup))) == 305

  def test_extended_means_past_stock(self):
    for tune in _all_tunes():
      assert tune.extended == (not _within(tune, STOCK_PANDA)), tune


class TestSteerTuneSettings:
  def test_presets(self):
    assert steer_tune.resolve(_settings()) == steer_tune.STOCK
    assert steer_tune.resolve(_settings(RivianSteerTune=1)).lookup[1] == (385, 350, 325, 305)
    aggressive = steer_tune.resolve(_settings(RivianSteerTune=2))
    assert aggressive.lookup[1] == steer_tune.CEILING_V and (aggressive.delta_up, aggressive.delta_down) == (4, 7)
    assert aggressive.smoothing
    assert not steer_tune.STOCK.extended

  def test_custom_ignored_unless_custom(self):
    kw = dict(RivianSteerLowBoost=100, RivianSteerHighBoost=100, RivianSteerDeltaUp=4, RivianSteerDeltaDown=7, RivianSteerSmoothing=True)
    assert steer_tune.resolve(_settings(RivianSteerTune=0, **kw)) == steer_tune.STOCK
    assert steer_tune.resolve(_settings(RivianSteerTune=3, **kw)) == steer_tune.SteerTune(100, 100, 4, 7, True)

  def test_custom_clipped(self):
    tune = steer_tune.resolve(_settings(RivianSteerTune=3, RivianSteerLowBoost=500, RivianSteerHighBoost=-20,
                                        RivianSteerDeltaUp=9, RivianSteerDeltaDown=1))
    assert tune == steer_tune.SteerTune(100, 0, 4, 5)

  def test_bad_values_fall_back(self):
    for raw in (None, "", b"x", "nan", object()):
      assert steer_tune.resolve(_settings(RivianSteerTune=raw)) == steer_tune.STOCK
    assert steer_tune.resolve(_settings(RivianSteerTune=b"2")) == steer_tune.PRESETS[2]
    assert steer_tune.resolve(_settings(RivianSteerTune=99)) == steer_tune.STOCK

  def test_controller_needs_the_panda_flag(self):
    get = _settings(RivianSteerTune=2)
    assert steer_tune.for_controller(True, get) == steer_tune.PRESETS[2]
    held = steer_tune.for_controller(False, get)
    assert not held.extended and held.smoothing
    assert steer_tune.for_controller(True, None) == steer_tune.STOCK


class TestSteerTuneSetup:
  def _setup(self, preset, xnor_box=False, **kw):
    CP = _get_cp(xnor_box=xnor_box)
    CP_SP = structs.CarParamsSP()
    _initialize_rivian_steer_tune(CP, CP_SP, {"RivianSteerTune": preset, **kw})
    return CP, CP_SP

  def test_stock_changes_nothing(self):
    CP, CP_SP = self._setup(0)
    assert not CP_SP.safetyParam & RivianSafetyFlagsSP.EXTENDED_TORQUE
    assert CP.lateralSmoothSeconds == 0 and CP.lateralCrawlHoldSpeed == 0

  def test_aggressive_sets_flag_and_smoothing(self):
    CP, CP_SP = self._setup(2)
    assert CP_SP.safetyParam & RivianSafetyFlagsSP.EXTENDED_TORQUE
    assert CP.lateralSmoothSeconds == pytest.approx(LAT_SMOOTH_SECONDS) and CP.lateralCrawlHoldSpeed == pytest.approx(CRAWL_HOLD_SPEED)

  def test_smoothing_alone_needs_no_flag(self):
    CP, CP_SP = self._setup(3, RivianSteerSmoothing=True)
    assert not CP_SP.safetyParam & RivianSafetyFlagsSP.EXTENDED_TORQUE
    assert CP.lateralSmoothSeconds == pytest.approx(LAT_SMOOTH_SECONDS)

  def test_angle_harness_never_gets_a_tune(self):
    stock_cp = _get_cp(xnor_box=True)
    CP, CP_SP = self._setup(2, xnor_box=True)
    assert not CP_SP.safetyParam & RivianSafetyFlagsSP.EXTENDED_TORQUE
    assert (CP.lateralSmoothSeconds, CP.lateralCrawlHoldSpeed) == (stock_cp.lateralSmoothSeconds, stock_cp.lateralCrawlHoldSpeed)

  def test_other_brands_ignored(self):
    CP = structs.CarParams(brand='tesla')
    CP_SP = structs.CarParamsSP()
    _initialize_rivian_steer_tune(CP, CP_SP, {"RivianSteerTune": 2})
    assert CP_SP.safetyParam == 0


class TestSteerTuneTorqueChannel:
  """The torque channel ramps at the tune's step and settles at the tune's cap, on a torque-control truck."""

  def _ramp(self, tune, speed, frames=200):
    cp = _get_cp()
    erc = ExternalController(cp, tune)
    cs = _mock_cs(cp, v_ego=speed)
    actuators = SimpleNamespace(torque=1.0, curvature=0.0)
    sent = []
    for _ in range(frames):
      erc.update(cs, True, actuators)
      sent.append(erc.torque_limited)
    return sent

  @pytest.mark.parametrize("preset", sorted(steer_tune.PRESETS))
  @pytest.mark.parametrize("speed", [9.0, 13.0, 20.0, 27.0])
  def test_ramp_and_cap(self, preset, speed):
    tune = steer_tune.PRESETS[preset]
    sent = self._ramp(tune, speed)
    steps = np.diff([0] + sent)
    assert steps.max() <= tune.delta_up
    assert max(sent) == round(float(np.interp(speed, *tune.lookup)))


class TestSteerTuneTorqueFilter:
  """Extended tunes low-pass the requested torque at low and mid speed (the 2026 aggressive tune's filter); stock
  passes it through untouched."""

  def _chatter(self, tune, speed, hz=2.0, frames=600):
    # a request swinging +-0.1 around 0.5 at a few Hz: the controller chatter seen on Aggressive at 11-16 m/s. (A
    # frame-to-frame flip is no test: the rate limiter already flattens that.)
    cp = _get_cp()
    erc = ExternalController(cp, tune)
    cs = _mock_cs(cp, v_ego=speed)
    sent = []
    for i in range(frames):
      erc.update(cs, True, SimpleNamespace(torque=0.5 + 0.1 * np.sin(2 * np.pi * hz * i / 100), curvature=0.0))
      sent.append(erc.torque_limited)
    return np.ptp(sent[-200:])

  def test_only_extended_tunes_filter(self):
    assert ExternalController(_get_cp(), steer_tune.STOCK).torque_filter is None
    assert ExternalController(_get_cp(), steer_tune.SteerTune(smoothing=True)).torque_filter is None
    for preset in (1, 2):
      assert ExternalController(_get_cp(), steer_tune.PRESETS[preset]).torque_filter is not None

  @pytest.mark.parametrize("speed", [6.0, 9.0, 12.0, 15.0])
  @pytest.mark.parametrize("hz", [2.0, 3.0])
  def test_no_more_chatter_than_stock(self, speed, hz):
    # the higher cap scales the swing up 14-20 % here; the filter has to win that back
    assert self._chatter(steer_tune.PRESETS[2], speed, hz) <= self._chatter(steer_tune.STOCK, speed, hz)

  def test_off_at_highway_speed(self):
    # unfiltered from 20 m/s: the swing grows with the cap, nothing else
    tune = steer_tune.PRESETS[2]
    ratio = np.interp(25.0, *tune.lookup) / np.interp(25.0, *steer_tune.STOCK.lookup)
    assert self._chatter(tune, 25.0) == pytest.approx(ratio * self._chatter(steer_tune.STOCK, 25.0), abs=2)

  def test_reset_on_disengage(self):
    cp = _get_cp()
    erc = ExternalController(cp, steer_tune.PRESETS[2])
    cs = _mock_cs(cp, v_ego=8.0)
    for _ in range(200):
      erc.update(cs, True, SimpleNamespace(torque=1.0, curvature=0.0))
    assert erc.torque_filter.x > 0.9
    erc.update(cs, False, SimpleNamespace(torque=0.0, curvature=0.0))
    assert erc.torque_filter.x == 0.0

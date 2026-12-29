"""Driver-selectable steering tunes for Rivians on torque control (stock or longitudinal harness, no angle box).

Advanced Controls offers a preset (Stock / Highway / Aggressive / Custom). Custom exposes five settings:
  low-speed boost   0-100 %  moves the 9 and 13 m/s points of the torque cap from stock toward the ceiling
  highway boost     0-100 %  moves the 25 and 27 m/s points the same way (the lookup blends between them)
  step up           3-4      torque increase per 10 ms frame
  step down         5-7      torque decrease per 10 ms frame
  smoothing         on/off   the curvature smoothing and crawl hold the angle harness uses (values.py)

Every tune stays at or below CEILING, the last limits from the 2026 R1T tuning work (p90-sized low/mid cap, highway
floored at stock + 10 %, rates 4/7). A tune other than stock sets RivianSafetyFlagsSP.EXTENDED_TORQUE, and the panda
then allows exactly the ceiling (rivian.h RIVIAN_EXTENDED_STEERING_LIMITS); without the flag it keeps the stock limits,
and so does the controller (for_controller), whatever the settings say. The angle harness never gets a tune.
"""
from dataclasses import dataclass
from collections.abc import Callable
from typing import Any

from opendbc.car.rivian.values import CarControllerParams

PARAM_PRESET = "RivianSteerTune"
PARAM_LOW_BOOST = "RivianSteerLowBoost"
PARAM_HIGH_BOOST = "RivianSteerHighBoost"
PARAM_DELTA_UP = "RivianSteerDeltaUp"
PARAM_DELTA_DOWN = "RivianSteerDeltaDown"
PARAM_SMOOTHING = "RivianSteerSmoothing"
PARAMS = (PARAM_PRESET, PARAM_LOW_BOOST, PARAM_HIGH_BOOST, PARAM_DELTA_UP, PARAM_DELTA_DOWN, PARAM_SMOOTHING)

PRESET_STOCK, PRESET_HIGHWAY, PRESET_AGGRESSIVE, PRESET_CUSTOM = 0, 1, 2, 3

LOOKUP_BP = tuple(CarControllerParams.STEER_MAX_LOOKUP[0])  # 9, 13, 25, 27 m/s
STOCK_V = tuple(CarControllerParams.STEER_MAX_LOOKUP[1])    # 385, 350, 295, 275
CEILING_V = (440, 420, 325, 305)
LOW_POINTS = (0, 1)   # 9 and 13 m/s: the low-speed boost
HIGH_POINTS = (2, 3)  # 25 and 27 m/s: the highway boost
DELTA_UP_RANGE = (CarControllerParams.STEER_DELTA_UP, 4)        # 3-4
DELTA_DOWN_RANGE = (CarControllerParams.STEER_DELTA_DOWN, 7)    # 5-7
# low-pass on the requested torque for every extended tune, rc (s) by speed (m/s): the 2026 aggressive tune's filter,
# which that tune was driven with. The torque controller's output is scaled by the cap, so a higher cap is also a
# higher loop gain; unfiltered, the extended tunes chatter at low and mid speed (seen at 11-16 m/s on Aggressive,
# 2026-12). Off from 20 m/s, where the cap barely moves.
TORQUE_FILTER_RC = ((5., 10., 20.), (0.2, 0.1, 0.0))


@dataclass(frozen=True)
class SteerTune:
  low_boost: int = 0
  high_boost: int = 0
  delta_up: int = DELTA_UP_RANGE[0]
  delta_down: int = DELTA_DOWN_RANGE[0]
  smoothing: bool = False

  @property
  def lookup(self) -> tuple[tuple[float, ...], tuple[int, ...]]:
    v = []
    for i, (stock, ceiling) in enumerate(zip(STOCK_V, CEILING_V, strict=True)):
      boost = self.low_boost if i in LOW_POINTS else self.high_boost
      v.append(stock + round((ceiling - stock) * boost / 100))
    return LOOKUP_BP, tuple(v)

  @property
  def extended(self) -> bool:
    """Needs the panda's extended limits: anything past stock torque or rates (smoothing alone does not)."""
    return bool(self.low_boost or self.high_boost or self.delta_up != DELTA_UP_RANGE[0] or self.delta_down != DELTA_DOWN_RANGE[0])


STOCK = SteerTune()
PRESETS = {
  PRESET_STOCK: STOCK,
  # the measured win from the tuning work: highway under-steer gone, nothing changed at low speed
  PRESET_HIGHWAY: SteerTune(high_boost=100),
  # the whole ceiling, with the smoothing for the low-speed oscillation the faster rates make more visible
  PRESET_AGGRESSIVE: SteerTune(low_boost=100, high_boost=100, delta_up=DELTA_UP_RANGE[1], delta_down=DELTA_DOWN_RANGE[1], smoothing=True),
}


def _int(value: Any, default: int) -> int:
  if isinstance(value, bytes):
    value = value.decode()
  try:
    return int(value)
  except (TypeError, ValueError):
    return default


def _bool(value: Any) -> bool:
  if isinstance(value, bytes):
    value = value.decode()
  return value is True or str(value) in ("1", "True", "true")


def _clip(value: int, lo: int, hi: int) -> int:
  return max(lo, min(hi, value))


def resolve(get: Callable[[str], Any]) -> SteerTune:
  """The tune the settings ask for, clipped to the allowed ranges. `get(key)` returns the stored value or None."""
  preset = _int(get(PARAM_PRESET), PRESET_STOCK)
  if preset != PRESET_CUSTOM:
    return PRESETS.get(preset, STOCK)
  return SteerTune(
    low_boost=_clip(_int(get(PARAM_LOW_BOOST), 0), 0, 100),
    high_boost=_clip(_int(get(PARAM_HIGH_BOOST), 0), 0, 100),
    delta_up=_clip(_int(get(PARAM_DELTA_UP), DELTA_UP_RANGE[0]), *DELTA_UP_RANGE),
    delta_down=_clip(_int(get(PARAM_DELTA_DOWN), DELTA_DOWN_RANGE[0]), *DELTA_DOWN_RANGE),
    smoothing=_bool(get(PARAM_SMOOTHING)),
  )


def for_controller(extended_allowed: bool, get: Callable[[str], Any] | None) -> SteerTune:
  """The tune the controller may use: the settings' only when the panda has the extended limits for this drive,
  otherwise stock torque and rates (the panda would refuse anything more)."""
  if get is None:
    return STOCK
  tune = resolve(get)
  if tune.extended and not extended_allowed:
    return SteerTune(smoothing=tune.smoothing)
  return tune

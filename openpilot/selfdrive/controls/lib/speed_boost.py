"""Model Speed Boost: let the driving model cruise a set percentage faster than it picks on its own.

The model still decides every slowdown; the boost only raises its steady cruising speed, and the set speed stays the
cap (the cruise candidate in the planner's min() enforces it). Design and offline / lsim evidence:
APPCB model_speed_boost_plan.md (2026-12-16).

Why a captured reference and not "model speed x (1 + s)": while the truck is pushed faster, the model adopts the new
speed (its cruise speed followed a driver's gas prods about 1:1). A target re-read from the model every frame would
feed on itself and climb to the set speed. So the boost captures the model's cruise speed when it starts growing
(v_ref) and holds v_ref + dv, dv <= s * v_ref. v_ref only moves up when the model keeps asking for more than the
boosted target.

Easing off:
  hard (dv dropped at once): the model asks to stop or brakes harder than HARD_DECEL, a lead binds the follow
    planner, or a lead is close or closing. The other planner candidates win these anyway; dropping dv keeps the boost
    from pushing back afterwards.
  soft (dv scrubbed over several seconds): the plan shows a slowdown or a curve, curve speed control is acting, a turn
    signal is on, the speed leaves the min / max window (default 20-80 mph), or the setting was lowered. Because the model has adopted the
    boosted speed it won't shed the excess by itself, so the boost tracks its own shrinking target and may ask for
    up to A_SCRUB_MAX below the model's request. Never less braking than the model asks for.
"""
import numpy as np

from openpilot.common.constants import CV
from openpilot.selfdrive.modeld.constants import ModelConstants

PRESETS = (0, 5, 10, 15, 20)       # percent; the ModelSpeedBoost param holds one of these
PARAM_REFRESH_FRAMES = 10          # 0.5 s at 20 Hz

# speed window the boost works in, mph (params ModelSpeedBoostMinSpeed / ModelSpeedBoostMaxSpeed). Outside it the boost
# scrubs off like any soft event. Defaults: city crawl and stop-and-go stay pure model; no boost above 80 mph.
MIN_SPEED_MPH_DEFAULT = 20
MAX_SPEED_MPH_DEFAULT = 80
MIN_SPEED_MPH_RANGE = (0, 60)
MAX_SPEED_MPH_RANGE = (30, 100)
MIN_SPEED = MIN_SPEED_MPH_DEFAULT * CV.MPH_TO_MS
MAX_SPEED = MAX_SPEED_MPH_DEFAULT * CV.MPH_TO_MS
MAX_SPEED_MARGIN = 0.5  # m/s over max before the boost scrubs off (the target itself never goes past max)
GROW_RATE = 0.3                    # m/s per s: how fast dv may grow
A_UP_MAX = 0.4                     # m/s^2: most extra acceleration the boost adds
A_SCRUB_MIN = 0.15                 # m/s^2: slowest scrub
A_SCRUB_MAX = 0.5                  # m/s^2: most the boost may brake below the model's own request
KP = 0.4                           # 1/s: speed error -> accel
HARD_DECEL = -1.2                  # m/s^2: a model request harder than this drops the boost at once
PLAN_DROP = 1.5                    # m/s: a planned slowdown at least this big is a soft event
PLAN_DROP_ONSET = 0.3              # m/s: where that slowdown starts in the plan
PLAN_LAT_ACCEL = 1.0               # m/s^2: planned lateral accel that counts as a curve ahead
FOLLOW_UP_MARGIN = 0.3             # m/s: model above the boosted target by this ...
FOLLOW_UP_FRAMES = 40              # ... for 2 s: it genuinely wants more, move v_ref up
CURVE_OFFSET_HORIZON = 3.0         # s: event time assumed while curve speed control is acting
CATCH_UP_GAP = 2.0                 # m/s: model cruise this far above v_ego = still accelerating, don't start yet

T_IDXS = np.array(ModelConstants.T_IDXS)


def preset_fraction(raw) -> float:
  try:
    pct = int(raw)
  except (TypeError, ValueError):
    return 0.0
  return float(np.clip(pct, 0, PRESETS[-1])) / 100.


def speed_window(raw_min, raw_max) -> tuple[float, float]:
  """(min, max) in m/s from the two mph params; bad values fall back to the defaults, max is kept above min."""
  def _mph(raw, default, lo, hi):
    try:
      return float(np.clip(int(raw), lo, hi))
    except (TypeError, ValueError):
      return float(default)
  lo = _mph(raw_min, MIN_SPEED_MPH_DEFAULT, *MIN_SPEED_MPH_RANGE)
  hi = _mph(raw_max, MAX_SPEED_MPH_DEFAULT, *MAX_SPEED_MPH_RANGE)
  hi = max(hi, lo + 5.)
  return lo * CV.MPH_TO_MS, hi * CV.MPH_TO_MS


class SpeedBoost:
  def __init__(self, dt: float = 0.05):
    self.dt = dt
    self.frac = 0.0
    self.dv = 0.0
    self.v_ref: float | None = None
    self.state = 'off'
    self.follow_up_frames = 0
    self.min_speed = MIN_SPEED
    self.max_speed = MAX_SPEED

  def reset(self) -> None:
    self.dv = 0.0
    self.v_ref = None
    self.state = 'off'
    self.follow_up_frames = 0

  def set_fraction(self, frac: float) -> None:
    self.frac = max(float(frac), 0.0)

  def set_speed_window(self, min_speed: float, max_speed: float) -> None:
    self.min_speed, self.max_speed = float(min_speed), float(max_speed)

  @staticmethod
  def model_cruise_speed(pos_x_last: float, pos_t_last: float, v_ego: float) -> float:
    # the plan's average speed over its horizon: distance / time
    return pos_x_last / pos_t_last if pos_t_last > 0 else v_ego

  @staticmethod
  def soft_event_time(plan_v, plan_yaw_rate) -> float:
    """Seconds until the plan shows a slowdown or a curve, inf if none in the horizon."""
    t = np.inf
    plan_v = np.asarray(plan_v, dtype=float)
    if len(plan_v) == len(T_IDXS):
      if plan_v[0] - plan_v.min() > PLAN_DROP:
        t = float(T_IDXS[np.argmax(plan_v < plan_v[0] - PLAN_DROP_ONSET)])
      yaw = np.asarray(plan_yaw_rate, dtype=float)
      if len(yaw) == len(T_IDXS):
        lat = np.abs(plan_v * yaw)
        if (lat > PLAN_LAT_ACCEL).any():
          t = min(t, float(T_IDXS[np.argmax(lat > PLAN_LAT_ACCEL)]))
    return t

  def update(self, a_model: float, v_ego: float, v_cruise: float, plan_v, plan_yaw_rate, pos_x_last: float,
             pos_t_last: float, should_stop: bool, curve_offset: float, lead_block: bool, blinker: bool) -> float:
    """Returns the e2e accel request with the boost applied. a_model is the model's request (with the curve offset
    and the personality accel boost already in)."""
    if self.frac <= 0.0 and self.dv <= 0.0:
      self.reset()
      return a_model

    v_model = self.model_cruise_speed(pos_x_last, pos_t_last, v_ego)
    hard = should_stop or a_model < HARD_DECEL or lead_block
    t_event = self.soft_event_time(plan_v, plan_yaw_rate)
    if curve_offset != 0.0:
      t_event = min(t_event, CURVE_OFFSET_HORIZON)
    # the target is also capped at max_speed below, so this only trips when the model itself goes past it
    outside = v_ego < self.min_speed or v_ego > self.max_speed + MAX_SPEED_MARGIN
    soft = np.isfinite(t_event) or blinker or outside or self.frac <= 0.0

    if hard:
      self.reset()
      self.state = 'hard'
      return a_model

    if self.v_ref is None:
      if soft or v_model - v_ego > CATCH_UP_GAP:
        # nothing to scrub, and either an event is ahead or the model is still speeding up to its own cruise speed:
        # wait, so v_ref is captured at a real cruise speed and launches keep the model's own feel
        self.state = 'wait'
        return a_model
      self.v_ref = v_model
    dv_cap = max(min(self.frac * self.v_ref, v_cruise - self.v_ref, self.max_speed - self.v_ref), 0.0)

    if soft or self.dv > dv_cap + 1e-6:
      rate = A_SCRUB_MIN
      if np.isfinite(t_event):
        rate = float(np.clip(self.dv / max(t_event, 1.0), A_SCRUB_MIN, A_SCRUB_MAX))
      floor = 0.0 if soft else dv_cap
      self.dv = max(self.dv - rate * self.dt, floor)
      self.follow_up_frames = 0
      if self.dv <= 0.0:
        self.reset()
        return a_model
      self.state = 'scrub'
      target = self.v_ref + self.dv
      # shed our own excess by tracking the shrinking target; never less braking than the model asks for
      return min(a_model, float(np.clip(KP * (target - v_ego), -A_SCRUB_MAX, 0.0)))

    # clear road: grow toward the cap; follow the model up only if it keeps asking for more than we give
    if v_model > self.v_ref + self.dv + FOLLOW_UP_MARGIN:
      self.follow_up_frames += 1
      if self.follow_up_frames >= FOLLOW_UP_FRAMES:
        self.v_ref = v_model - self.dv
        self.follow_up_frames = 0
        dv_cap = max(min(self.frac * self.v_ref, v_cruise - self.v_ref, self.max_speed - self.v_ref), 0.0)
    else:
      self.follow_up_frames = 0
    self.dv = min(self.dv + GROW_RATE * self.dt, dv_cap)
    self.state = 'grow'
    target = self.v_ref + self.dv
    # hold the boosted target, also against the model easing back toward its own speed
    extra = float(np.clip(KP * (target - v_ego), 0.0, A_UP_MAX))
    return max(a_model + extra, min(KP * (target - v_ego), A_UP_MAX))

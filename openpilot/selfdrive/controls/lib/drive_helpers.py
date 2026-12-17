import numpy as np
from openpilot.common.constants import ACCELERATION_DUE_TO_GRAVITY
from openpilot.common.realtime import DT_CTRL, DT_MDL

MIN_SPEED = 1.0
CONTROL_N = 17
# This is a turn radius smaller than most cars can achieve
MAX_CURVATURE = 0.2
MIN_STABLE_DELAY = 0.3

# EU guidelines
MAX_LATERAL_JERK = 5.0  # m/s^3
MAX_LATERAL_ACCEL_NO_ROLL = 3.0  # m/s^2


def should_stop(v_ego: float, a_target: float) -> bool:
  return bool(v_ego < 0.3 and a_target < 0.1)

def clamp(val, min_val, max_val):
  clamped_val = float(np.clip(val, min_val, max_val))
  return clamped_val, clamped_val != val

def smooth_value(val, prev_val, tau, dt=DT_MDL):
  alpha = 1 - np.exp(-dt/tau) if tau > 0 else 1
  return alpha * val + (1 - alpha) * prev_val

def clip_curvature(v_ego, prev_curvature, new_curvature, roll) -> tuple[float, bool]:
  # This function respects ISO lateral jerk and acceleration limits + a max curvature
  v_ego = max(v_ego, MIN_SPEED)
  max_curvature_rate = MAX_LATERAL_JERK / (v_ego ** 2)  # inexact calculation, check https://github.com/commaai/openpilot/pull/24755
  new_curvature = np.clip(new_curvature,
                          prev_curvature - max_curvature_rate * DT_CTRL,
                          prev_curvature + max_curvature_rate * DT_CTRL)

  roll_compensation = roll * ACCELERATION_DUE_TO_GRAVITY
  max_lat_accel = MAX_LATERAL_ACCEL_NO_ROLL + roll_compensation
  min_lat_accel = -MAX_LATERAL_ACCEL_NO_ROLL + roll_compensation
  new_curvature, limited_accel = clamp(new_curvature, min_lat_accel / v_ego ** 2, max_lat_accel / v_ego ** 2)

  new_curvature, limited_max_curv = clamp(new_curvature, -MAX_CURVATURE, MAX_CURVATURE)
  return float(new_curvature), limited_accel or limited_max_curv


def get_accel_from_plan(speeds, accels, t_idxs, action_t=DT_MDL):
  if len(speeds) == len(t_idxs):
    v_now = speeds[0]
    a_now = accels[0]
    if action_t < MIN_STABLE_DELAY:
      v_target = v_now + (action_t / MIN_STABLE_DELAY) * (np.interp(MIN_STABLE_DELAY, t_idxs, speeds) - v_now)
    else:
      v_target = np.interp(action_t, t_idxs, speeds)
    a_target = 2 * (v_target - v_now) / (action_t) - a_now
  else:
    a_target = 0.0
  return a_target

def curv_from_psis(psi_target, psi_rate, vego, action_t):
  vego = np.clip(vego, MIN_SPEED, np.inf)
  curv_from_psi = psi_target / (vego * action_t)
  return 2*curv_from_psi - psi_rate / vego

def get_curvature_from_plan(yaws, yaw_rates, t_idxs, vego, action_t):
  if action_t < MIN_STABLE_DELAY:
    psi_target = (action_t / MIN_STABLE_DELAY) * np.interp(MIN_STABLE_DELAY, t_idxs, yaws)
  else:
    psi_target = np.interp(action_t, t_idxs, yaws)
  psi_rate = yaw_rates[0]
  return curv_from_psis(psi_target, psi_rate, vego, action_t)

# Speed-scheduled lateral curvature smoothing time: `max_seconds` at crawl, fading to 0 by LAT_SMOOTH_BP[1].
# Driven per-car by CarParams.lateralSmoothSeconds (0 => off, so other cars are unchanged). The caller
# delay-compensates (lat_delay += the returned value), so the smoothing adds no net steering lag.
LAT_SMOOTH_BP = [2.0, 8.0]  # m/s

def get_lat_smooth_seconds(v_ego: float, max_seconds: float) -> float:
  return float(np.interp(v_ego, LAT_SMOOTH_BP, [max_seconds, 0.0]))


# Crawl hold, driven per-car by CarParams.lateralCrawlHoldSpeed (0 => off, so other cars are unchanged).
# Below that speed a model's curvature request is mostly noise: on the R1 with Chronos 1.1 it swings by
# +-0.03-0.05 (30-100 deg of wheel on an angle car) while the model's own planned path stays within 0.1 m of
# straight, so the wheel ends up turned at a stop and swings side to side on the pull-away. While the planned
# path is straight the hold replaces the request with a calm value:
#  - on entry it eases from the last command to the request's average over the approach (CRAWL_AVG_TAU), so it
#    does not freeze one instant of a wiggle (Dec 16: latched 5.5 deg off centre and kept it for a 25 s stop);
#  - while moving it eases (CRAWL_TRACK_TAU) toward the curvature of the planned path itself, fitted
#    CRAWL_FIT_X ahead, when the plan is long enough to trust (CRAWL_TRACK_MIN_PLAN). The path is far steadier than
#    the curvature output; on a short plan (stopping) a few cm of path noise is a large curvature, so it just holds.
#    At a standstill it holds, so the wheel stays still at a stop;
#  - on the way out (speed back above the hold speed) it crossfades to the live request over CRAWL_BLEND_S rather
#    than stepping (Dec 16: the step swung the wheel 31 deg in 0.6 s at 7-10 mph). A path that bends (a turn from a
#    stop) leaves the hold the same way, over the shorter CRAWL_BLEND_BEND_S.
# Offline on four comma 4 drives (mreplay/crawlhold_eval.py): launch swing median 15-28 -> 5-14 deg, the Dec 16
# approach wheel 6.2 -> 3.6 deg and its frozen crawl 9.8 -> 5 s, turns from a stop unchanged (<0.2% lag).
CRAWL_STRAIGHT_Y = 0.3  # m, |planned lateral offset| at min(10 m, end of plan) that still counts as straight
CRAWL_PLAN_X = 10.0  # m
CRAWL_MIN_PLAN_X = 3.0  # m, a plan shorter than this (stopping) has no direction to follow: hold
CRAWL_AVG_TAU = 1.5  # s, approach average the hold eases to on entry
CRAWL_LATCH_TAU = 0.5  # s, how fast it eases there
CRAWL_TRACK_TAU = 2.0  # s
CRAWL_FIT_X = (4.0, 15.0)  # m
CRAWL_TRACK_MIN_PLAN = 10.0  # m
CRAWL_TRACK_MIN_SPEED = 0.3  # m/s, hold still below this
CRAWL_BLEND_S = 2.0  # s
CRAWL_BLEND_BEND_S = 0.5  # s


def plan_is_straight(plan_x: np.ndarray, plan_y: np.ndarray) -> bool:
  if plan_x[-1] < CRAWL_MIN_PLAN_X:
    return True
  return bool(abs(np.interp(min(CRAWL_PLAN_X, plan_x[-1]), plan_x, plan_y)) < CRAWL_STRAIGHT_Y)


def plan_curvature(plan_x: np.ndarray, plan_y: np.ndarray) -> float | None:
  """Least-squares curvature of the planned path (y = k x^2 / 2) over CRAWL_FIT_X; None if the plan is too short."""
  if plan_x[-1] < CRAWL_TRACK_MIN_PLAN:
    return None
  m = (plan_x >= CRAWL_FIT_X[0]) & (plan_x <= CRAWL_FIT_X[1])
  if m.sum() < 3:
    return None
  x2 = plan_x[m] ** 2
  return float(2.0 * np.sum(plan_y[m] * x2) / np.sum(x2 * x2))


def _ease(val: float, target: float, tau: float, dt: float) -> float:
  return float(val + (1.0 - np.exp(-dt / tau)) * (target - val))


class CrawlHold:
  def __init__(self):
    self.hold: float | None = None  # the held curvature while holding, and the crossfade's start on the way out
    self.holding = False
    self.weight = 0.0  # of the hold value in the output: 1 while holding, falls to 0 over the crossfade
    self.blend_step = 0.0
    self.avg: float | None = None  # average of the request while above the hold speed
    self.latch_to: float | None = None
    self.was_above = False

  def reset(self) -> None:
    self.__init__()

  def update(self, curvature: float, prev_curvature: float, v_ego: float, plan_x: np.ndarray, plan_y: np.ndarray,
             hold_speed: float, lat_active: bool, dt: float = DT_MDL) -> float:
    """curvature: this frame's request (already smoothed); prev_curvature: last frame's output.
    Always returns a plain float: modeld writes it straight into a capnp field, which rejects numpy scalars."""
    return float(self._update(curvature, prev_curvature, v_ego, plan_x, plan_y, hold_speed, lat_active, dt))

  def _update(self, curvature, prev_curvature, v_ego, plan_x, plan_y, hold_speed, lat_active, dt):
    if hold_speed <= 0.0 or not lat_active:
      self.reset()
      return curvature

    above = v_ego >= hold_speed
    if above:
      self.avg = curvature if self.avg is None else _ease(self.avg, curvature, CRAWL_AVG_TAU, dt)
    straight = plan_is_straight(plan_x, plan_y)

    if not above and straight:
      if not self.holding:
        self.hold = prev_curvature
        # coming down through the hold speed: settle on the approach average, not on the last instant
        self.latch_to = self.avg if self.was_above and self.weight <= 0.0 else None
        self.holding = True
      target = plan_curvature(plan_x, plan_y) if v_ego > CRAWL_TRACK_MIN_SPEED else None
      if target is not None:
        self.latch_to = None
        self.hold = _ease(self.hold, target, CRAWL_TRACK_TAU, dt)
      elif self.latch_to is not None:
        self.hold = _ease(self.hold, self.latch_to, CRAWL_LATCH_TAU, dt)
      self.weight = 1.0
      self.was_above = above
      return self.hold

    self.was_above = above
    if self.holding:  # just left the hold: crossfade from it to the live request
      self.holding = False
      self.blend_step = dt / (CRAWL_BLEND_S if straight else CRAWL_BLEND_BEND_S)
    if self.weight <= 0.0 or self.hold is None:
      return curvature
    self.weight = max(self.weight - self.blend_step, 0.0)
    return self.weight * self.hold + (1.0 - self.weight) * curvature

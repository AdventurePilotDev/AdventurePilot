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
# path is straight, hold the curvature the command had when speed fell below the hold speed. A path that bends
# (a turn from a stop) passes the model straight through, and the hold follows it.
CRAWL_STRAIGHT_Y = 0.3  # m, |planned lateral offset| at min(10 m, end of plan) that still counts as straight
CRAWL_PLAN_X = 10.0  # m
CRAWL_MIN_PLAN_X = 3.0  # m, a plan shorter than this (stopping) has no direction to follow: hold


def plan_is_straight(plan_x: np.ndarray, plan_y: np.ndarray) -> bool:
  if plan_x[-1] < CRAWL_MIN_PLAN_X:
    return True
  return bool(abs(np.interp(min(CRAWL_PLAN_X, plan_x[-1]), plan_x, plan_y)) < CRAWL_STRAIGHT_Y)


class CrawlHold:
  def __init__(self):
    self.hold: float | None = None

  def update(self, curvature: float, prev_curvature: float, v_ego: float, plan_x: np.ndarray, plan_y: np.ndarray,
             hold_speed: float, lat_active: bool) -> float:
    """curvature: this frame's request (already smoothed); prev_curvature: last frame's output."""
    if hold_speed <= 0.0 or not lat_active or v_ego >= hold_speed:
      self.hold = None
      return curvature
    if self.hold is None:
      self.hold = prev_curvature
    if plan_is_straight(plan_x, plan_y):
      return self.hold
    self.hold = curvature
    return curvature

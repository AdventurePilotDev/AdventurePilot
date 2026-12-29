"""
Custom speed limit offset: a "drive at" speed for each common limit (issue #23).

The driver sets, for each limit in the table, the speed to drive at: from the limit itself up to 20% above it, in
steps of 2 km/h or 1 mph. km/h and mph have separate tables because their signs differ; the display units choose.

A higher limit never gets a smaller increase than a lower one: each entry's increase (in km/h or mph) is raised to at
least the largest increase set below it. This is applied when the offset is used, not by rewriting the other settings, so it
behaves the same whichever order the values are set in, on the device or from Sunnylink.

A limit between two table entries uses the increment interpolated between them. Below the first or above the last
entry, the increment is extrapolated along the line through the two end entries, kept between no increase and 20%.
"""
import numpy as np

KPH_LIMITS = tuple(range(20, 151, 10))
MPH_LIMITS = tuple(range(10, 96, 5))
MAX_INCREASE = 0.2  # fraction of the limit
KPH_STEP = 2
MPH_STEP = 1


def table_limits(is_metric: bool) -> tuple[int, ...]:
  return KPH_LIMITS if is_metric else MPH_LIMITS


def param_name(is_metric: bool, limit: int) -> str:
  return f"SpeedLimitCustom{'Kph' if is_metric else 'Mph'}{limit}"


def max_drive_at(limit: int) -> int:
  return round(limit * (1. + MAX_INCREASE))


def effective_increments(drive_at: list[float], limits: tuple[int, ...]) -> list[float]:
  """Each entry's increase over its limit in display units, clipped to [0, MAX_INCREASE of the limit] and raised to at
  least the largest increase set for a lower limit."""
  out = []
  floor = 0.
  for limit, v in zip(limits, drive_at, strict=True):
    floor = max(floor, min(max(v - limit, 0.), limit * MAX_INCREASE))
    out.append(floor)
  return out


def lowest_drive_at(drive_at: list[float], limits: tuple[int, ...]) -> list[int]:
  """For each entry, the lowest drive-at speed that takes effect: its own limit plus the largest increase set for a
  lower limit. A setting below this is overridden, so the settings screen starts each control here."""
  out = []
  floor = 0.
  for limit, v in zip(limits, drive_at, strict=True):
    out.append(min(int(limit + floor), max_drive_at(limit)))
    floor = max(floor, min(max(v - limit, 0.), limit * MAX_INCREASE))
  return out


def offset_for(limit: float, increments: list[float], limits: tuple[int, ...]) -> float:
  """The offset to add to a limit, both in display units."""
  if limit <= 0. or not increments:
    return 0.
  if limits[0] <= limit <= limits[-1]:
    return float(np.interp(limit, limits, increments))
  i = 0 if limit < limits[0] else -2
  slope = (increments[i + 1] - increments[i]) / (limits[i + 1] - limits[i])
  increment = increments[i] + slope * (limit - limits[i])
  return float(np.clip(increment, 0., limit * MAX_INCREASE))


def load_increments(params, is_metric: bool) -> list[float]:
  limits = table_limits(is_metric)
  drive_at = []
  for limit in limits:
    try:
      value = params.get(param_name(is_metric, limit), return_default=True)
    except Exception:  # unknown key on a device that hasn't rebooted since the update: no offset
      value = None
    drive_at.append(float(value) if value is not None else float(limit))
  return effective_increments(drive_at, limits)

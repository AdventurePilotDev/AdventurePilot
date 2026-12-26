"""
The "Around Me" distance setting. The driver steps through 50 to 800 km or 25 to 500 miles; OsmRadiusKm always
stores km, so switching units keeps (nearly) the same area.
"""
KM_PER_MILE = 1.609344
RADIUS_STEP_KM = 50  # 50 to 800 km: 16 steps
RADIUS_STEP_MILES = 25  # 25 to 500 miles: 20 steps
MAX_RADIUS_KM = 800
MAX_RADIUS_MILES = 500


def radius_steps(metric: bool) -> int:
  return MAX_RADIUS_KM // RADIUS_STEP_KM if metric else MAX_RADIUS_MILES // RADIUS_STEP_MILES


def radius_km_from_step(step: int, metric: bool) -> int:
  return step * RADIUS_STEP_KM if metric else round(step * RADIUS_STEP_MILES * KM_PER_MILE)


def radius_step_from_km(km: float, metric: bool) -> int:
  per_step_km = RADIUS_STEP_KM if metric else RADIUS_STEP_MILES * KM_PER_MILE
  return min(radius_steps(metric), max(1, round(km / per_step_km)))


def radius_label(step: int, metric: bool) -> str:
  return f"{step * RADIUS_STEP_KM} km" if metric else f"{step * RADIUS_STEP_MILES} mi"


def format_bytes(size: int) -> str:
  return f"{size / 1e6:.0f} MB" if size < 1e9 else f"{size / 1e9:.1f} GB"

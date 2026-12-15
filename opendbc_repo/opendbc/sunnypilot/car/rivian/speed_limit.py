"""
The speed limit the truck's own camera shows on the dash (0x370 ACM_tsrCmd), for carStateSP.speedLimit.

That is the "car" source of the speed limit settings, which openpilot combines with map data according to the
Speed Limit Source setting. AdventurePilot issue #23; the message was decoded by pmalekian.

The value changes as the truck passes a sign, and often goes blank part way along a road (the dash blanks too), so the
last reading is held until something says it no longer applies.
"""
from opendbc.car import DT_CTRL

# ACM_tsrSpdDisClsMain: 0 = nothing recognized, 1-252 = the limit in the dash's units, 253 = unlimited,
# 254 = reserved, 255 = invalid
TSR_SPEED_MIN = 1
TSR_SPEED_MAX = 252
TSR_SPEED_UNLIMITED = 253
# ACM_tsrStatus: 0 = valid, 1 = failure, 2 = temporarily unavailable
TSR_STATUS_FAILURE = 1

# Provisional, to be set from logged drives: a held reading is dropped after this far without a new one...
HOLD_MAX_DISTANCE = 1000.  # m
# ...or when the steering wheel turns this far, as at a junction, where the truck is probably on a different road.
HOLD_DROP_STEER_DEG = 90.


class CameraSpeedLimit:
  def __init__(self):
    self.speed_limit = 0.  # m/s, 0 = no limit known
    self._held_distance = 0.

  def _clear(self) -> None:
    self.speed_limit = 0.
    self._held_distance = 0.

  def update(self, raw: float, status: float, unit_to_ms: float, v_ego: float, in_park: bool,
             steering_angle_deg: float) -> float:
    raw = int(raw)
    if in_park or int(status) == TSR_STATUS_FAILURE or raw == TSR_SPEED_UNLIMITED:
      self._clear()
    elif TSR_SPEED_MIN <= raw <= TSR_SPEED_MAX:
      self.speed_limit = raw * unit_to_ms
      self._held_distance = 0.
    elif self.speed_limit > 0.:
      # blank, reserved or invalid: hold the last reading for a while
      self._held_distance += v_ego * DT_CTRL
      if self._held_distance > HOLD_MAX_DISTANCE or abs(steering_angle_deg) > HOLD_DROP_STEER_DEG:
        self._clear()
    return self.speed_limit

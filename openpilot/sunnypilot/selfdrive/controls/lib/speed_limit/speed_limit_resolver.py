"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import time

import openpilot.cereal.messaging as messaging
from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.gps import get_gps_location_service
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot import PARAMS_UPDATE_PERIOD, get_sanitize_int_param
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE, LIMIT_MIN, APPROACH_ACCEL, APPROACH_T_LAG, \
  APPROACH_D_MARGIN, ADVISORY_RATIO, ADVISORY_MAP_REF_HOLD
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy, OffsetType
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.custom_offset import load_increments, offset_for, table_limits

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

ALL_SOURCES = tuple(SpeedLimitSource.schema.enumerants.values())


class SpeedLimitResolver:
  limit_solutions: dict[custom.LongitudinalPlanSP.SpeedLimit.Source, float]
  distance_solutions: dict[custom.LongitudinalPlanSP.SpeedLimit.Source, float]
  v_ego: float
  speed_limit: float
  speed_limit_last: float
  speed_limit_final: float
  speed_limit_final_last: float
  distance: float
  source: custom.LongitudinalPlanSP.SpeedLimit.Source
  speed_limit_offset: float
  approach_v_target: float
  next_speed_limit_final: float
  limit_event: bool

  def __init__(self):
    self.params = Params()
    self.frame = -1

    self._gps_location_service = get_gps_location_service(self.params)
    self.limit_solutions = {}  # Store for speed limit solutions from different sources
    self.distance_solutions = {}  # Store for distance to current speed limit start for different sources

    self.policy = self.params.get("SpeedLimitPolicy", return_default=True)
    self.policy = get_sanitize_int_param(
      "SpeedLimitPolicy",
      Policy.min().value,
      Policy.max().value,
      self.params
    )
    self._policy_to_sources_map = {
      Policy.car_state_only: [SpeedLimitSource.car],
      Policy.map_data_only: [SpeedLimitSource.map],
      Policy.car_state_priority: [SpeedLimitSource.car, SpeedLimitSource.map],
      Policy.map_data_priority: [SpeedLimitSource.map, SpeedLimitSource.car],
      Policy.combined: [SpeedLimitSource.car, SpeedLimitSource.map],
    }
    self.source = SpeedLimitSource.none
    for source in ALL_SOURCES:
      self._reset_limit_sources(source)

    self.is_metric = self.params.get_bool("IsMetric")
    self.offset_type = get_sanitize_int_param(
      "SpeedLimitOffsetType",
      OffsetType.min().value,
      OffsetType.max().value,
      self.params
    )
    self.offset_value = self.params.get("SpeedLimitValueOffset", return_default=True)
    self.custom_offset_increments = load_increments(self.params, self.is_metric) if self.offset_type == OffsetType.custom else []

    self.speed_limit = 0.
    self.speed_limit_last = 0.
    self.speed_limit_final = 0.
    self.speed_limit_final_last = 0.
    self.speed_limit_offset = 0.

    # Lower limit ahead (map data only). approach_v_target is the speed to hold now so that the new limit + offset
    # is reached at the change point; 0 when there is no lower limit ahead. distance is the distance to it.
    self._next_limit = 0.
    self._next_limit_distance = 0.
    self.next_speed_limit_final = 0.
    self.approach_v_target = 0.

    # True on a frame where a source the policy uses reports a new limit: a non-zero value different from its own
    # last non-zero value. A source dropping out, or coming back at the same value, is not a new limit.
    self.limit_event = False
    self._last_nonzero = {SpeedLimitSource.car: 0., SpeedLimitSource.map: 0.}

    # Advisory camera readings (see ADVISORY_RATIO).
    self._map_last = 0.
    self._map_lost_frames = 0
    self._car_accepted_prev = 0.
    self._car_ignored_raw = 0.
    self.car_limit_ignored = False

  def update_speed_limit_states(self) -> None:
    self.speed_limit_final = self.speed_limit + self.speed_limit_offset

    if self.speed_limit > 0.:
      self.speed_limit_last = self.speed_limit
      self.speed_limit_final_last = self.speed_limit_final

  @property
  def speed_limit_valid(self) -> bool:
    return self.speed_limit > 0.

  @property
  def speed_limit_last_valid(self) -> bool:
    return self.speed_limit_last > 0.

  def update_params(self):
    if self.frame % int(PARAMS_UPDATE_PERIOD / DT_MDL) == 0:
      self.policy = self.params.get("SpeedLimitPolicy", return_default=True)
      self.is_metric = self.params.get_bool("IsMetric")
      self.offset_type = self.params.get("SpeedLimitOffsetType", return_default=True)
      self.offset_value = self.params.get("SpeedLimitValueOffset", return_default=True)
      if self.offset_type == OffsetType.custom:
        self.custom_offset_increments = load_increments(self.params, self.is_metric)

  def _get_speed_limit_offset(self, speed_limit: float | None = None) -> float:
    """The offset to add to a limit. A positive offset is trimmed so the limit plus offset is a whole number of
    display units, rounded down: 35 mph + 10% drives at 38, not 38.5, so the truck, the sign's offset and the
    Adjusted box all agree. Never below the limit itself."""
    speed_limit = self.speed_limit if speed_limit is None else speed_limit
    offset = self._offset_before_rounding(speed_limit)
    if offset <= 0. or speed_limit <= 0.:
      return offset
    to_display = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
    final = math.floor((speed_limit + offset) * to_display + 0.01) / to_display  # 0.01: unit conversion noise
    return max(final - speed_limit, 0.)

  def _offset_before_rounding(self, speed_limit: float) -> float:
    if self.offset_type == OffsetType.off:
      return 0
    elif self.offset_type == OffsetType.fixed:
      return float(self.offset_value * (CV.KPH_TO_MS if self.is_metric else CV.MPH_TO_MS))
    elif self.offset_type == OffsetType.percentage:
      return float(self.offset_value * 0.01 * speed_limit)
    elif self.offset_type == OffsetType.custom:
      to_display = CV.MS_TO_KPH if self.is_metric else CV.MS_TO_MPH
      offset = offset_for(speed_limit * to_display, self.custom_offset_increments, table_limits(self.is_metric))
      return float(offset / to_display)
    else:
      raise NotImplementedError("Offset not supported")

  def _reset_limit_sources(self, source: custom.LongitudinalPlanSP.SpeedLimit.Source) -> None:
    self.limit_solutions[source] = 0.
    self.distance_solutions[source] = 0.

  def _get_from_car_state(self, sm: messaging.SubMaster) -> None:
    self._reset_limit_sources(SpeedLimitSource.car)
    car = float(sm['carStateSP'].speedLimit)
    self.limit_solutions[SpeedLimitSource.car] = self._filter_advisory(car if car >= LIMIT_MIN else 0.)
    self.distance_solutions[SpeedLimitSource.car] = 0.

  def _filter_advisory(self, car: float) -> float:
    """Drop a car reading far below the limit in force unless the map agrees: on the first Rivian road test the camera
    read a slip road's yellow advisory sign (25 km/h) as the limit. Runs after the map has been read this frame."""
    map_limit = self.limit_solutions[SpeedLimitSource.map]
    self._map_lost_frames = 0 if map_limit > 0. else self._map_lost_frames + 1
    if map_limit > 0.:
      self._map_last = map_limit
    map_ref = self._map_last if self._map_lost_frames * DT_MDL < ADVISORY_MAP_REF_HOLD else 0.

    if car <= 0. or car != self._car_ignored_raw:
      self._car_ignored_raw = 0.
    unit = CV.KPH_TO_MS if self.is_metric else CV.MPH_TO_MS
    map_agrees = map_limit > 0. and abs(map_limit - car) < unit
    reference = map_ref if map_ref > 0. else self._car_accepted_prev

    ignore = car > 0. and not map_agrees and (car == self._car_ignored_raw or car < ADVISORY_RATIO * reference - 0.01)
    # An ignored reading stays ignored until the car reports a different value, even once the reference has gone.
    self._car_ignored_raw = car if ignore else 0.
    self.car_limit_ignored = ignore
    accepted = 0. if ignore else car
    self._car_accepted_prev = accepted
    return accepted

  def _get_from_map_data(self, sm: messaging.SubMaster) -> None:
    self._reset_limit_sources(SpeedLimitSource.map)
    self._next_limit = 0.
    self._next_limit_distance = 0.
    self._process_map_data(sm)

  def _gps_fix_age(self, sm: messaging.SubMaster) -> float:
    # Seconds since the last GPS message, measured on one clock: logMonoTime is stamped with time.monotonic()
    # when the GPS daemon publishes. unixTimestampMillis is calendar time and must not be compared with
    # time.monotonic(): doing so gave about -1.8e9 s, so the stale check never fired and the distance to the
    # next limit was always huge (the early switch below never happened). No GPS message yet: logMonoTime is
    # 0, so the age is the time since boot and the data counts as stale.
    return time.monotonic() - sm.logMonoTime[self._gps_location_service] * 1e-9

  def _process_map_data(self, sm: messaging.SubMaster) -> None:
    map_data = sm['liveMapDataSP']

    if self._gps_fix_age(sm) > LIMIT_MAX_MAP_DATA_AGE:
      return

    speed_limit = map_data.speedLimit if map_data.speedLimitValid and map_data.speedLimit >= LIMIT_MIN else 0.
    next_speed_limit = map_data.speedLimitAhead if map_data.speedLimitAheadValid and map_data.speedLimitAhead >= LIMIT_MIN else 0.

    self._calculate_map_data_limits(sm, speed_limit, next_speed_limit)

  def _calculate_map_data_limits(self, sm: messaging.SubMaster, speed_limit: float, next_speed_limit: float) -> None:
    map_data = sm['liveMapDataSP']

    distance_since_fix = self.v_ego * self._gps_fix_age(sm)
    distance_to_speed_limit_ahead = max(0., map_data.speedLimitAheadDistance - distance_since_fix)

    # The map limit is always the limit in force here. Upstream switched it to the next, lower limit once inside
    # an ideal 1 m/s^2 braking distance; that left no room for delays and arrived above the new limit. A lower
    # limit ahead is now handled by the approach profile (_update_approach) instead.
    self.limit_solutions[SpeedLimitSource.map] = speed_limit
    self.distance_solutions[SpeedLimitSource.map] = 0.

    if next_speed_limit > 0.:
      self._next_limit = next_speed_limit
      self._next_limit_distance = distance_to_speed_limit_ahead

  def _get_source_solution_according_to_policy(self) -> custom.LongitudinalPlanSP.SpeedLimit.Source:
    sources_for_policy = self._policy_to_sources_map[Policy(self.policy)]

    if Policy(self.policy) != Policy.combined:
      # They are ordered in the order of preference, so we pick the first that's non-zero
      for source in sources_for_policy:
        if self.limit_solutions[source] > 0.:
          return source
      return SpeedLimitSource.none

    sources_with_limits = [(s, limit) for s, limit in [(s, self.limit_solutions[s]) for s in sources_for_policy] if limit > 0.]
    if sources_with_limits:
      return min(sources_with_limits, key=lambda x: x[1])[0]

    return SpeedLimitSource.none

  def _resolve_limit_sources(self, sm: messaging.SubMaster) -> tuple[float, float, custom.LongitudinalPlanSP.SpeedLimit.Source]:
    """Get limit solutions from each data source"""
    self._get_from_map_data(sm)
    self._get_from_car_state(sm)  # after the map: the advisory check compares with it
    self._update_limit_event()

    source = self._get_source_solution_according_to_policy()
    speed_limit = self.limit_solutions[source] if source else 0.
    distance = self.distance_solutions[source] if source else 0.

    return speed_limit, distance, source

  def _update_limit_event(self) -> None:
    self.limit_event = False
    for source in self._policy_to_sources_map[Policy(self.policy)]:
      value = self.limit_solutions[source]
      if value > 0.:
        if abs(value - self._last_nonzero[source]) > 0.01:
          self.limit_event = True
        self._last_nonzero[source] = value

  def _update_approach(self) -> None:
    self.next_speed_limit_final = 0.
    self.approach_v_target = 0.

    # Only a lower limit ahead, only from map data the policy uses, and only with a limit in force to compare with.
    map_in_policy = SpeedLimitSource.map in self._policy_to_sources_map[Policy(self.policy)]
    if not (map_in_policy and self.speed_limit > 0. and 0. < self._next_limit < self.speed_limit):
      return

    self.next_speed_limit_final = self._next_limit + self._get_speed_limit_offset(self._next_limit)
    d_eff = self._next_limit_distance - self.v_ego * APPROACH_T_LAG - APPROACH_D_MARGIN
    self.approach_v_target = math.sqrt(self.next_speed_limit_final ** 2 + 2. * APPROACH_ACCEL * max(0., d_eff))
    self.distance = self._next_limit_distance

  def update(self, v_ego: float, sm: messaging.SubMaster) -> None:
    self.v_ego = v_ego
    self.update_params()

    self.speed_limit, self.distance, self.source = self._resolve_limit_sources(sm)
    self.speed_limit_offset = self._get_speed_limit_offset()

    self.update_speed_limit_states()
    self._update_approach()

    self.frame += 1

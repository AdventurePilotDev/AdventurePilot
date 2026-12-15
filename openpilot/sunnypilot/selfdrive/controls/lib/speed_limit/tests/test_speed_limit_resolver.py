"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math
import random
import time

from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE, APPROACH_ACCEL, APPROACH_T_LAG, \
  APPROACH_D_MARGIN, ADVISORY_MAP_REF_HOLD
from openpilot.common.realtime import DT_MDL

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, ALL_SOURCES
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy
from openpilot.common.test import OpenpilotTestCase

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source

# A realistic calendar time (December 2026) for unixTimestampMillis, as the GPS daemons publish it.
GPS_UNIX_MILLIS = 1_797_000_000_000


def create_mock(properties, mocker):
  mock = mocker.MagicMock()
  for _property, value in properties.items():
    setattr(mock, _property, value)
  return mock


def setup_sm_mock(mocker):
  # Within a factor of two of each other, so the advisory-sign check never drops the car's limit here.
  cruise_speed_limit = random.uniform(60, 120)
  live_map_data_limit = random.uniform(60, 120)

  car_state = create_mock({
    'gasPressed': False,
    'brakePressed': False,
    'standstill': False,
  }, mocker)
  car_state_sp = create_mock({
    'speedLimit': cruise_speed_limit,
  }, mocker)
  live_map_data = create_mock({
    'speedLimit': live_map_data_limit,
    'speedLimitValid': True,
    'speedLimitAhead': 0.,
    'speedLimitAheadValid': 0.,
    'speedLimitAheadDistance': 0.,
  }, mocker)
  # Real GPS messages carry calendar time in unixTimestampMillis and are stamped with time.monotonic() in
  # logMonoTime. Use both as they really are: a stub with monotonic time in unixTimestampMillis hid a bug.
  gps_data = create_mock({
    'unixTimestampMillis': GPS_UNIX_MILLIS,
  }, mocker)
  sm_mock = mocker.MagicMock()
  sm_mock.__getitem__.side_effect = lambda key: {
    'carState': car_state,
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
    'gpsLocation': gps_data,
  }[key]
  sm_mock.logMonoTime = {'gpsLocation': int(time.monotonic() * 1e9)}
  return sm_mock


parametrized_policies = parameterized.expand(
  [
    (Policy.car_state_only, 'carStateSP', SpeedLimitSource.car),
    (Policy.car_state_priority, 'carStateSP', SpeedLimitSource.car),
    (Policy.map_data_only, 'liveMapDataSP', SpeedLimitSource.map),
    (Policy.map_data_priority, 'liveMapDataSP', SpeedLimitSource.map),
  ],
  names=["policy", "sm_key", "function_key"]
)


def resolver_class():
  return SpeedLimitResolver


class TestSpeedLimitResolverValidation(OpenpilotTestCase):

  @parameterized.expand(list(Policy), names=["policy"])
  def test_initial_state(self, resolver_class, policy):
    resolver = resolver_class()
    resolver.policy = policy
    for source in ALL_SOURCES:
      if source in resolver.limit_solutions:
        assert resolver.limit_solutions[source] == 0.
        assert resolver.distance_solutions[source] == 0.

  @parametrized_policies
  def test_resolver(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the resolver
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.speed_limit == source_speed_limit
    assert resolver.source == ALL_SOURCES[function_key]

  def test_resolver_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    sm_mock = setup_sm_mock(mocker)
    socket_to_source = {'carStateSP': SpeedLimitSource.car, 'liveMapDataSP': SpeedLimitSource.map}
    minimum_key, minimum_speed_limit = min(
      ((key, sm_mock[key].speedLimit) for key in
       socket_to_source.keys()), key=lambda x: x[1])

    # Assert the resolver
    resolver.update(minimum_speed_limit, sm_mock)
    assert resolver.speed_limit == minimum_speed_limit
    assert resolver.source == socket_to_source[minimum_key]

  @parametrized_policies
  def test_parser(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the parsing
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.limit_solutions[ALL_SOURCES[function_key]] == source_speed_limit
    assert resolver.distance_solutions[ALL_SOURCES[function_key]] == 0.

  @parameterized.expand(list(Policy), names=["policy"])
  def test_resolve_interaction_in_update(self, resolver_class, policy, mocker):
    v_ego = 50
    resolver = resolver_class()
    resolver.policy = policy

    sm_mock = setup_sm_mock(mocker)
    resolver.update(v_ego, sm_mock)

    # After resolution
    assert resolver.speed_limit is not None
    assert resolver.distance is not None
    assert resolver.source is not None

  @parameterized.expand(list(Policy), names=["policy"])
  def test_old_map_data_ignored(self, resolver_class, policy, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    gps_age = 2 * LIMIT_MAX_MAP_DATA_AGE
    sm_mock['gpsLocation'].unixTimestampMillis = GPS_UNIX_MILLIS - gps_age * 1e3
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - gps_age) * 1e9)}
    resolver._get_from_map_data(sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == 0.
    assert resolver.distance_solutions[SpeedLimitSource.map] == 0.

  def test_recent_map_data_used(self, resolver_class, mocker):
    # A fresh fix (published 0.5 s ago) with calendar time in unixTimestampMillis must count as fresh.
    resolver = resolver_class()
    resolver.policy = Policy.map_data_only
    sm_mock = setup_sm_mock(mocker)
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    resolver.update(20., sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == sm_mock['liveMapDataSP'].speedLimit

  def _approach_setup(self, resolver_class, mocker, distance, current=80 / 3.6, ahead=60 / 3.6, policy=Policy.map_data_only):
    resolver = resolver_class()
    resolver.policy = policy
    resolver.offset_type = 0
    sm_mock = setup_sm_mock(mocker)
    lmd = sm_mock['liveMapDataSP']
    lmd.speedLimit, lmd.speedLimitValid = current, True
    lmd.speedLimitAhead, lmd.speedLimitAheadValid, lmd.speedLimitAheadDistance = ahead, True, distance
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    return resolver, sm_mock

  def test_limit_in_force_does_not_switch_early(self, resolver_class, mocker):
    # The map limit stays the one in force; a lower limit ahead is handled by the approach profile.
    resolver, sm_mock = self._approach_setup(resolver_class, mocker, distance=20.)
    resolver.update(80 / 3.6, sm_mock)
    assert resolver.speed_limit == 80 / 3.6

  @parameterized.expand([(2000.,), (300.,), (100.,), (10.,)], names=["distance"])
  def test_approach_profile(self, resolver_class, distance, mocker):
    # The profile is never below the new limit, falls as the change point gets closer, and is exactly the new limit
    # inside the margin. It is computed from a fresh fix (0.5 s old); before the clock fix the distance came out huge.
    v_ego = 80 / 3.6
    resolver, sm_mock = self._approach_setup(resolver_class, mocker, distance=distance)
    resolver.update(v_ego, sm_mock)
    measured = max(0., distance - v_ego * 0.5)
    d_eff = measured - v_ego * APPROACH_T_LAG - APPROACH_D_MARGIN
    expected = math.sqrt((60 / 3.6) ** 2 + 2 * APPROACH_ACCEL * max(0., d_eff))
    assert resolver.next_speed_limit_final == 60 / 3.6
    assert math.isclose(resolver.approach_v_target, expected, rel_tol=1e-3)
    assert math.isclose(resolver.distance, measured, rel_tol=1e-2, abs_tol=0.5)
    if d_eff <= 0:
      assert resolver.approach_v_target == 60 / 3.6

  def test_approach_includes_offset(self, resolver_class, mocker):
    resolver, sm_mock = self._approach_setup(resolver_class, mocker, distance=10.)
    resolver.update(80 / 3.6, sm_mock)
    resolver.offset_type, resolver.offset_value, resolver.is_metric = 1, 5, True
    resolver.frame = 1  # not a params re-read frame, so the offset set above stays
    resolver.update(80 / 3.6, sm_mock)
    assert math.isclose(resolver.next_speed_limit_final, (60 + 5) / 3.6)
    assert math.isclose(resolver.approach_v_target, (60 + 5) / 3.6)

  @parameterized.expand([
    ("higher_ahead", 90 / 3.6, Policy.map_data_only),
    ("same_ahead", 80 / 3.6, Policy.map_data_only),
    ("car_state_only", 60 / 3.6, Policy.car_state_only),
  ], names=["case", "ahead", "policy"])
  def test_no_approach(self, resolver_class, case, ahead, policy, mocker):
    resolver, sm_mock = self._approach_setup(resolver_class, mocker, distance=50., ahead=ahead, policy=policy)
    resolver.update(80 / 3.6, sm_mock)
    assert resolver.approach_v_target == 0.

  def test_no_approach_with_stale_gps(self, resolver_class, mocker):
    resolver, sm_mock = self._approach_setup(resolver_class, mocker, distance=50.)
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 2 * LIMIT_MAX_MAP_DATA_AGE) * 1e9)}
    resolver.update(80 / 3.6, sm_mock)
    assert resolver.approach_v_target == 0.


KPH = 1 / 3.6
MPH = 0.44704


class TestAdvisoryAndLimitEvents(OpenpilotTestCase):
  """First Rivian road test (route 00000115, 2026-12-13): a slip road's advisory 25 km/h read as the limit, and
  Assist woken mid-section by a source dropping out."""

  def _setup(self, mocker, policy=Policy.combined):
    resolver = SpeedLimitResolver()
    resolver.policy = policy
    resolver.offset_type = 0
    resolver.is_metric = True
    resolver.frame = 1  # keep the values set above: no params re-read on the frames these tests run
    sm_mock = setup_sm_mock(mocker)
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    return resolver, sm_mock

  @staticmethod
  def _run(resolver, sm_mock, car, map_limit, n=1):
    sm_mock['carStateSP'].speedLimit = car
    lmd = sm_mock['liveMapDataSP']
    lmd.speedLimit, lmd.speedLimitValid = map_limit, map_limit > 0.
    events = 0
    for _ in range(n):
      resolver.frame = 1
      resolver.update(20., sm_mock)
      events += resolver.limit_event
    return events

  def test_slip_road_advisory_ignored(self, mocker):
    resolver, sm = self._setup(mocker)
    self._run(resolver, sm, 0., 80 * KPH, 10)
    self._run(resolver, sm, 25 * KPH, 80 * KPH, 10)
    assert resolver.car_limit_ignored
    assert resolver.speed_limit == 80 * KPH
    # The map then stops giving a limit: the last one is the reference for a while, then the reading stays ignored
    # because it hasn't changed.
    self._run(resolver, sm, 25 * KPH, 0., int(ADVISORY_MAP_REF_HOLD / DT_MDL) + 20)
    assert resolver.car_limit_ignored
    assert resolver.speed_limit == 0.
    # A different reading (the 80 sign on the highway) is used again.
    self._run(resolver, sm, 80 * KPH, 0.)
    assert not resolver.car_limit_ignored
    assert resolver.speed_limit == 80 * KPH

  @parameterized.expand([("half", 40.), ("to_50", 50.)], names=["case", "new"])
  def test_real_drop_accepted(self, case, new, mocker):
    resolver, sm = self._setup(mocker, Policy.car_state_only)
    self._run(resolver, sm, 80 * KPH, 0., 5)
    self._run(resolver, sm, new * KPH, 0.)
    assert resolver.speed_limit == new * KPH

  def test_big_drop_accepted_when_map_agrees(self, mocker):
    resolver, sm = self._setup(mocker)
    self._run(resolver, sm, 80 * KPH, 80 * KPH, 5)
    self._run(resolver, sm, 30 * KPH, 30 * KPH)
    assert not resolver.car_limit_ignored
    assert resolver.speed_limit == 30 * KPH

  def test_no_reference_reading_used(self, mocker):
    resolver, sm = self._setup(mocker, Policy.car_state_only)
    self._run(resolver, sm, 25 * KPH, 0.)
    assert resolver.speed_limit == 25 * KPH

  def test_map_gap_returning_same_value_is_not_new(self, mocker):
    resolver, sm = self._setup(mocker, Policy.map_data_only)
    assert self._run(resolver, sm, 0., 80 * KPH) == 1
    assert self._run(resolver, sm, 0., 0., 300) == 0
    assert self._run(resolver, sm, 0., 80 * KPH, 5) == 0
    assert self._run(resolver, sm, 0., 60 * KPH) == 1

  def test_held_camera_expiring_is_not_new(self, mocker):
    resolver, sm = self._setup(mocker)
    self._run(resolver, sm, 60 * KPH, 80 * KPH, 5)
    assert resolver.speed_limit == 60 * KPH
    assert self._run(resolver, sm, 0., 80 * KPH, 5) == 0
    assert resolver.speed_limit == 80 * KPH

  def test_new_camera_reading_is_new(self, mocker):
    resolver, sm = self._setup(mocker)
    self._run(resolver, sm, 60 * KPH, 80 * KPH, 5)
    assert self._run(resolver, sm, 80 * KPH, 80 * KPH) == 1

  def test_source_outside_policy_is_not_new(self, mocker):
    resolver, sm = self._setup(mocker, Policy.map_data_only)
    self._run(resolver, sm, 60 * KPH, 80 * KPH, 5)
    assert self._run(resolver, sm, 70 * KPH, 80 * KPH) == 0


class TestCustomOffsetInResolver(OpenpilotTestCase):
  def test_custom_offset_applied_in_display_units(self, mocker):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.map_data_only
    resolver.is_metric = True
    resolver.offset_type = 3
    resolver.custom_offset_increments = [0.] * 4 + [6., 7., 8., 9., 10., 11., 12., 13., 14., 15.]  # 20-50 km/h: none, then +6 up
    resolver.frame = 1
    sm_mock = setup_sm_mock(mocker)
    sm_mock.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    lmd = sm_mock['liveMapDataSP']
    lmd.speedLimit, lmd.speedLimitValid = 80 * KPH, True
    resolver.update(20., sm_mock)
    assert math.isclose(resolver.speed_limit_final, 88 * KPH)
    lmd.speedLimit = 55 * KPH  # halfway between +0 at 50 and +6 at 60
    resolver.frame = 1
    resolver.update(20., sm_mock)
    assert math.isclose(resolver.speed_limit_final, 58 * KPH)


class TestOffsetRoundingAndMinimum(OpenpilotTestCase):
  def _resolver(self, mocker, offset_type, value, is_metric, map_limit, car_limit=0.):
    resolver = SpeedLimitResolver()
    resolver.policy = Policy.combined
    resolver.is_metric = is_metric
    resolver.offset_type, resolver.offset_value = offset_type, value
    resolver.frame = 1
    sm = setup_sm_mock(mocker)
    sm.logMonoTime = {'gpsLocation': int((time.monotonic() - 0.5) * 1e9)}
    sm['liveMapDataSP'].speedLimit = map_limit
    sm['carStateSP'].speedLimit = car_limit
    resolver.update(20., sm)
    return resolver

  def test_percentage_offset_rounds_down(self, mocker):
    r = self._resolver(mocker, 2, 10, False, 35 * MPH)
    assert math.isclose(r.speed_limit_final, 38 * MPH)  # 38.5 drives at 38

  def test_rounds_in_display_units(self, mocker):
    r = self._resolver(mocker, 2, 10, True, 55 * MPH)  # 88.5 km/h + 10% = 97.4: 97 km/h
    assert math.isclose(r.speed_limit_final, 97 * KPH)

  def test_whole_offsets_unchanged(self, mocker):
    r = self._resolver(mocker, 1, 5, False, 45 * MPH)
    assert math.isclose(r.speed_limit_final, 50 * MPH)

  def test_never_below_the_limit(self, mocker):
    r = self._resolver(mocker, 2, 1, True, 55 * MPH)  # 88.5 km/h + 0.9 = 89.4: 89, still above 88.5
    assert r.speed_limit_final >= r.speed_limit
    r = self._resolver(mocker, 0, 0, True, 55 * MPH)
    assert r.speed_limit_offset == 0

  def test_tiny_map_limit_ignored(self, mocker):
    r = self._resolver(mocker, 0, 0, False, 4 * MPH)
    assert r.speed_limit == 0.
    r = self._resolver(mocker, 0, 0, False, 4 * MPH, car_limit=45 * MPH)
    assert math.isclose(r.speed_limit, 45 * MPH)  # the camera's limit stands

  def test_tiny_car_limit_ignored(self, mocker):
    r = self._resolver(mocker, 0, 0, False, 45 * MPH, car_limit=3 * MPH)
    assert math.isclose(r.speed_limit, 45 * MPH)

  def test_real_low_limits_kept(self, mocker):
    assert math.isclose(self._resolver(mocker, 0, 0, True, 10 * KPH).speed_limit, 10 * KPH)
    assert math.isclose(self._resolver(mocker, 0, 0, False, 10 * MPH).speed_limit, 10 * MPH)

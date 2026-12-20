"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Rivian openpilot-longitudinal set speed: what the stalk and the steering-wheel speed buttons do to it.
"""
import pytest

from opendbc.car import Bus, structs
from opendbc.car.common.conversions import Conversions as CV
from opendbc.sunnypilot.car.rivian.carstate_ext import CarStateExt, MAX_SET_SPEED
from opendbc.sunnypilot.car.rivian.values import MIN_SET_SPEED, RivianFlagsSP, max_cruise_speed

IDLE, DOWN_1, DOWN_2 = 0, 3, 4


class FakeParams:
  def __init__(self, **values):
    self.values = values

  def get_bool(self, key):
    return bool(self.values.get(key, False))

  def get(self, key, return_default=False):
    return self.values.get(key, 0)


class _Parser:
  def __init__(self, vl):
    self.vl = vl


def _make(true_speed=False, live_correction=False, offset_kph=0, comma4=False, kit=True, op_long=True, **params):
  # built without __init__, which reads openpilot Params and the hardware type
  cs = CarStateExt.__new__(CarStateExt)
  cs.CP = structs.CarParams(brand='rivian', openpilotLongitudinalControl=op_long)
  cs.CP_SP = structs.CarParamsSP(flags=RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE.value if kit else 0)
  cs.set_speed = 10.0
  cs.increase_button = cs.decrease_button = False
  cs.distance_button = 0
  cs.increase_counter = cs.decrease_counter = 0
  cs._resume_enabled = False
  cs.last_active_set_speed = None
  cs._prev_cruise_enabled = False
  cs._resume_eligible = False
  cs._resume_acc_counter = 0
  cs._prev_stalk_down2 = cs._prev_stalk_down = False
  cs._frames_since_acc_on = 0
  cs._increase_long_pressed = cs._decrease_long_pressed = False
  cs.cruise_button_offset = params.pop("button_offset", 0)
  metric_setting = params.pop("metric_setting", False)
  cs.max_set_speed = MAX_SET_SPEED if kit else max_cruise_speed(params.pop("max_setting", 0), metric_setting)  # as __init__ does
  cs._params = FakeParams(TrueVEgoUI=true_speed, SPLiveSpeedCorrectionEnabled=live_correction,
                          SPCruiseSpeedOffset=offset_kph, **params)
  cs._speed_pref_counter = 0
  cs._shows_true_speed_setting = not comma4
  cs._resume_enabled = params.pop("resume", False)
  cs._refresh_speed_prefs()
  return cs


def _frame(cs, v_ego=30.0, v_cluster=None, cruise=True, vdm=IDLE, inc=False, dec=False, metric=False):
  kit = bool(cs.CP_SP.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE)
  parsers = {
    Bus.alt: _Parser({"WheelButtons_Fwd": {"RightButton_Scroll": 255, "RightButton_RightClick": 2 if inc else 0,
                                           "RightButton_LeftClick": 2 if dec else 0},
                      "BSM_BlindSpotIndicator_Fwd": {"BSM_BlindSpotIndicator_Left": 0, "BSM_BlindSpotIndicator_Right": 0}}),
    Bus.adas: _Parser({"Cluster": {"Cluster_Unit": 0 if metric else 1}}),
    Bus.pt: _Parser({"VDM_AdasSts": {"VDM_UserAdasRequest": vdm}}),
  }
  if not kit:
    del parsers[Bus.alt]  # no kit, no alt bus: reading it would raise KeyError
  ret = structs.CarState(vEgo=v_ego, vEgoCluster=v_ego + 1.0 if v_cluster is None else v_cluster)
  ret.cruiseState.enabled = cruise
  ret.cruiseState.speed = -1.
  cs.update_set_speed(ret, parsers)
  return ret


def _stalk_down(cs, **kwargs):
  _frame(cs, vdm=IDLE, **kwargs)
  _frame(cs, vdm=DOWN_1, **kwargs)
  _frame(cs, vdm=IDLE, **kwargs)


class TestSetSpeedSnap:
  # the dash cluster reads 1 m/s above the wheel speed in these cases, as a Rivian's does
  def test_cluster_speed_when_true_speed_is_off(self):
    cs = _make()
    _stalk_down(cs, v_ego=30.0, v_cluster=31.0)
    assert cs.set_speed == pytest.approx(31.0)

  def test_shown_true_speed_when_true_speed_is_on(self):
    cs = _make(true_speed=True)
    _stalk_down(cs, v_ego=30.0, v_cluster=31.0)
    assert cs.set_speed == pytest.approx(30.0)

  def test_corrected_speed_with_live_learning(self):
    cs = _make(true_speed=True, live_correction=True, offset_kph=3)
    _stalk_down(cs, v_ego=30.0, v_cluster=31.0)
    assert cs.set_speed == pytest.approx(30.0 - 3 * CV.KPH_TO_MS)

  def test_comma_4_always_uses_the_cluster_speed_it_shows(self):
    cs = _make(true_speed=True, live_correction=True, offset_kph=3, comma4=True)
    _stalk_down(cs, v_ego=30.0, v_cluster=31.0)
    assert cs.set_speed == pytest.approx(31.0)

  def test_follows_the_shown_speed_while_cruise_is_off(self):
    cs = _make(true_speed=True)
    _frame(cs, v_ego=25.0, v_cluster=26.0, cruise=False)
    assert cs.set_speed == pytest.approx(25.0)

  def test_tap_never_lowers_the_set_speed(self):
    cs = _make(true_speed=True)
    cs.set_speed = 33.0
    _stalk_down(cs, v_ego=30.0, v_cluster=31.0)
    assert cs.set_speed == pytest.approx(33.0)

  def test_setting_change_is_picked_up_within_a_second(self):
    cs = _make()
    cs._params.values["TrueVEgoUI"] = True
    for _ in range(100):
      _frame(cs, v_ego=25.0, v_cluster=26.0, cruise=False)
    assert cs.set_speed == pytest.approx(25.0)


def _press(cs, frames, inc=True, **kwargs):
  # hold a button for this many 100 Hz frames, then let go; returns the set speed while held and after release
  for _ in range(frames):
    _frame(cs, inc=inc, dec=not inc, **kwargs)
  held = cs.set_speed
  _frame(cs, **kwargs)
  return held, cs.set_speed


class TestShortPressOnRelease:
  # imperial cluster: one step is 1 mph, a long press lands on a multiple of 5 mph
  def test_short_press_steps_once_on_release(self):
    cs = _make()
    cs.set_speed = 60 * CV.MPH_TO_MS
    held, after = _press(cs, 20)
    assert held == pytest.approx(60 * CV.MPH_TO_MS)  # nothing yet while the button is down
    assert after == pytest.approx(61 * CV.MPH_TO_MS)

  def test_short_press_down(self):
    cs = _make()
    cs.set_speed = 60 * CV.MPH_TO_MS
    assert _press(cs, 20, inc=False)[1] == pytest.approx(59 * CV.MPH_TO_MS)

  def test_long_press_does_not_add_the_single_step(self):
    cs = _make()
    cs.set_speed = 61 * CV.MPH_TO_MS
    held, after = _press(cs, 70)
    assert held == pytest.approx(65 * CV.MPH_TO_MS)
    assert after == pytest.approx(65 * CV.MPH_TO_MS)  # used to end on 66

  def test_long_press_down_does_not_take_the_single_step(self):
    cs = _make()
    cs.set_speed = 64 * CV.MPH_TO_MS
    assert _press(cs, 70, inc=False)[1] == pytest.approx(60 * CV.MPH_TO_MS)

  def test_metric_steps(self):
    cs = _make()
    cs.set_speed = 100 * CV.KPH_TO_MS
    assert _press(cs, 20, metric=True)[1] == pytest.approx(101 * CV.KPH_TO_MS)
    assert _press(cs, 70, metric=True)[1] == pytest.approx(110 * CV.KPH_TO_MS)

  def test_two_quick_presses_step_twice(self):
    cs = _make()
    cs.set_speed = 60 * CV.MPH_TO_MS
    _press(cs, 10)
    assert _press(cs, 10)[1] == pytest.approx(62 * CV.MPH_TO_MS)


class TestCruiseButtonOffset:
  @pytest.mark.parametrize("start, offset, up, down", [
    (31, 3, 33, 28),  # offset 3: long presses land on 28, 33, 38 ...
    (33, 3, 38, 28),
    (60, 0, 65, 55),  # 0 keeps the plain multiples of 5
    (60, 4, 64, 59),
  ])
  def test_long_press_lands_on_the_shifted_grid_mph(self, start, offset, up, down):
    cs = _make(button_offset=offset)
    cs.set_speed = start * CV.MPH_TO_MS
    assert _press(cs, 70)[1] == pytest.approx(up * CV.MPH_TO_MS)
    cs.set_speed = start * CV.MPH_TO_MS
    assert _press(cs, 70, inc=False)[1] == pytest.approx(down * CV.MPH_TO_MS)

  def test_metric_grid(self):
    cs = _make(button_offset=6)
    cs.set_speed = 100 * CV.KPH_TO_MS
    assert _press(cs, 70, metric=True)[1] == pytest.approx(106 * CV.KPH_TO_MS)

  def test_short_press_is_unaffected(self):
    cs = _make(button_offset=3)
    cs.set_speed = 60 * CV.MPH_TO_MS
    assert _press(cs, 20)[1] == pytest.approx(61 * CV.MPH_TO_MS)


class TestCommaHarness:
  # No longitudinal kit: the stalk alone sets the speed. Before, the set speed stayed at the 90 mph maximum, so
  # with no speed limit known the truck cruised toward 90 (route 59cf9188505e2ef3/000001cc--ee51c05eba, 82 mph).
  def test_engaging_sets_the_current_speed(self):
    cs = _make(kit=False)
    _frame(cs, v_ego=30.0, v_cluster=31.0, cruise=False)
    ret = _frame(cs, v_ego=30.0, v_cluster=31.0, cruise=True)
    assert ret.cruiseState.speed == pytest.approx(31.0)
    ret = _frame(cs, v_ego=35.0, v_cluster=36.0, cruise=True)
    assert ret.cruiseState.speed == pytest.approx(31.0)  # holds while cruising, does not follow the truck

  def test_tap_down_raises_to_the_current_speed(self):
    cs = _make(kit=False)
    _frame(cs, v_ego=30.0, v_cluster=31.0, cruise=False)
    _frame(cs, v_ego=30.0, v_cluster=31.0)
    _stalk_down(cs, v_ego=33.0, v_cluster=34.0)
    assert cs.set_speed == pytest.approx(34.0)

  def test_tap_down_never_lowers(self):
    cs = _make(kit=False)
    cs.set_speed = 33.0
    _stalk_down(cs, v_ego=28.0, v_cluster=29.0)
    assert cs.set_speed == pytest.approx(33.0)

  def test_clamped_at_85_mph(self):
    cs = _make(kit=False)
    ret = _frame(cs, v_ego=45.0, v_cluster=46.0, cruise=False)
    assert ret.cruiseState.speed == pytest.approx(MAX_SET_SPEED)

  def test_maximum_speed_caps_engaging(self):
    # towing at 65: engaging at 70 brings the truck down to 65
    cs = _make(kit=False, max_setting=65)
    _frame(cs, v_ego=31.0, v_cluster=31.3, cruise=False)
    ret = _frame(cs, v_ego=31.0, v_cluster=31.3)
    assert ret.cruiseState.speed == pytest.approx(65 * CV.MPH_TO_MS)

  def test_maximum_speed_caps_a_tap(self):
    cs = _make(kit=False, max_setting=65)
    _frame(cs, v_ego=25.0, v_cluster=25.5, cruise=False)
    _frame(cs, v_ego=25.0, v_cluster=25.5)
    _stalk_down(cs, v_ego=31.0, v_cluster=31.3)
    assert cs.set_speed == pytest.approx(65 * CV.MPH_TO_MS)

  def test_below_the_maximum_speed_nothing_changes(self):
    cs = _make(kit=False, max_setting=65)
    _frame(cs, v_ego=25.0, v_cluster=25.5, cruise=False)
    ret = _frame(cs, v_ego=25.0, v_cluster=25.5)
    assert ret.cruiseState.speed == pytest.approx(25.5)

  def test_maximum_speed_in_kph_on_a_metric_device(self):
    cs = _make(kit=False, max_setting=100, metric_setting=True)
    _frame(cs, v_ego=31.0, v_cluster=31.3, cruise=False)
    ret = _frame(cs, v_ego=31.0, v_cluster=31.3)
    assert ret.cruiseState.speed == pytest.approx(100 * CV.KPH_TO_MS)

  def test_maximum_speed_setting_range(self):
    assert max_cruise_speed(0, False) == pytest.approx(MAX_SET_SPEED)  # off
    assert max_cruise_speed(None, True) == pytest.approx(MAX_SET_SPEED)
    assert max_cruise_speed(65, False) == pytest.approx(65 * CV.MPH_TO_MS)
    assert max_cruise_speed(100, True) == pytest.approx(100 * CV.KPH_TO_MS)
    assert max_cruise_speed(5, False) == pytest.approx(MIN_SET_SPEED)
    assert max_cruise_speed(140, False) == pytest.approx(MAX_SET_SPEED)  # 140 mph: the top
    assert max_cruise_speed(140, True) == pytest.approx(MAX_SET_SPEED)  # 140 km/h is just over 85 mph

  def test_resume_restores_the_last_speed(self):
    cs = _make(kit=False, resume=True)
    _frame(cs, v_ego=30.0, v_cluster=31.0, cruise=False)
    _frame(cs, v_ego=30.0, v_cluster=31.0)  # engaged at 31
    _frame(cs, v_ego=20.0, v_cluster=21.0, cruise=False)  # cancelled, slowed down
    _frame(cs, v_ego=20.0, v_cluster=21.0, cruise=True, vdm=DOWN_2)  # re-engage holding DOWN_2
    for _ in range(50):
      _frame(cs, v_ego=20.0, v_cluster=21.0, cruise=True, vdm=DOWN_2)
    assert cs.set_speed == pytest.approx(31.0)

  def test_no_wheel_buttons_or_blindspot_without_the_kit(self):
    cs = _make(kit=False)
    ret = _frame(cs, inc=True)  # would raise if it touched the missing alt bus
    assert not ret.leftBlindspot and not ret.rightBlindspot

  def test_stock_longitudinal_leaves_the_set_speed_alone(self):
    cs = _make(kit=False, op_long=False)
    ret = _frame(cs, v_ego=30.0, v_cluster=31.0)
    assert ret.cruiseState.speed == pytest.approx(-1.)

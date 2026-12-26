"""An unrecognized (mock) car at startup must not delete the driver's longitudinal cruise settings.

Seen on a Rivian: after one drive recorded as MOCK, the Cruise settings screen deleted Rivian Resume,
Following Distance Offset and both Stop Distance settings, and they stayed off on later drives. The same
screen also deleted ICBM, Custom ACC Speed Increments, Smart Cruise Control Vision / Map and Curve Speed Control.
"""
from types import SimpleNamespace
from unittest.mock import MagicMock

import pytest

pytest.importorskip("raylib_nb")

from opendbc.car.structs import car
from openpilot.cereal import custom
import openpilot.selfdrive.ui.sunnypilot.layouts.settings.cruise as cruise
from openpilot.selfdrive.ui.sunnypilot.tests.test_alpha_long_mock_car import FakeParams

# need openpilot longitudinal
LONG_KEYS = ("RivianResumeEnabled", "SPFollowingTimeOffset", "SPStopDistance", "SPStopDistancePersonality", "LegacySpeedControl",
             "SPLiveSpeedCorrectionEnabled", "SPCruiseSpeedOffset", "RivianCruiseButtonOffset")
# need openpilot longitudinal or ICBM
CRUISE_KEYS = ("CustomAccIncrementsEnabled", "SmartCruiseControlVision", "SmartCruiseControlMap", "CurveSpeedControl")
ICBM = "IntelligentCruiseButtonManagement"  # only without openpilot longitudinal, on a car that offers it
KEPT = LONG_KEYS + CRUISE_KEYS + (ICBM,)


class _Layout(cruise.CruiseLayout):
  def __getattr__(self, name):  # every widget the screen touches becomes a mock, so a new toggle cannot break the test
    widget = MagicMock()
    setattr(self, name, widget)
    return widget


def _update(monkeypatch, brand, has_long):
  params = FakeParams(**dict.fromkeys(KEPT, True))
  fake_ui_state = SimpleNamespace(
    CP=car.CarParams.new_message(brand=brand),
    CP_SP=custom.CarParamsSP.new_message(),
    has_icbm=False,
    has_longitudinal_control=has_long,
    params=params,
    is_offroad=lambda: True,
    is_metric=False,
  )
  monkeypatch.setattr(cruise, "ui_state", fake_ui_state)
  monkeypatch.setattr(cruise.Widget, "_update_state", lambda self: None)
  _Layout.__new__(_Layout)._update_state()
  return params


def test_mock_car_keeps_longitudinal_settings(monkeypatch):
  params = _update(monkeypatch, "mock", has_long=False)
  for key in KEPT:
    assert params.get_bool(key), key


def test_recognized_car_without_long_clears_them(monkeypatch):
  params = _update(monkeypatch, "rivian", has_long=False)
  for key in KEPT:
    assert not params.get_bool(key), key


def test_rivian_with_long_keeps_them(monkeypatch):
  params = _update(monkeypatch, "rivian", has_long=True)
  for key in LONG_KEYS + CRUISE_KEYS:
    assert params.get_bool(key), key
  assert not params.get_bool(ICBM)  # ICBM is for cars without openpilot longitudinal

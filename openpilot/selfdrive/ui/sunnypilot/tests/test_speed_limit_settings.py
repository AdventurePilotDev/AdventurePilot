"""Speed Limit settings on the comma four, and the Assist availability rule it shares with the comma 3X page.

Before this, the comma four had no Speed Limit page: Assist could only be turned on from Sunnylink (issue #23).
"""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

from opendbc.car.structs import car
from openpilot.cereal import custom
import openpilot.selfdrive.ui.sunnypilot.layouts.settings.cruise_sub_layouts.speed_limit_availability as availability
import openpilot.selfdrive.ui.sunnypilot.mici.layouts.speed_limit as speed_limit
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.widgets.param_step_button import ParamStepButton
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode

DEFAULTS = {"SpeedLimitMode": 1, "SpeedLimitPolicy": 3, "SpeedLimitOffsetType": 0, "SpeedLimitValueOffset": 0}


class FakeParams:
  """Like the real Params: a put without block=True is written later, so a get right after it still sees the old value."""
  def __init__(self, **values):
    self.values = dict(values)

  def get(self, key, return_default=False):
    return self.values.get(key, DEFAULTS.get(key) if return_default else None)

  def put(self, key, value, block=False):
    if block:
      self.values[key] = value


def _ui(monkeypatch, brand="rivian", has_long=True, has_icbm=False, release=False, known=True, metric=False, **params):
  ui = SimpleNamespace(
    CP=car.CarParams.new_message(brand=brand) if known else None,
    CP_SP=custom.CarParamsSP.new_message() if known else None,
    has_longitudinal_control=has_long,
    has_icbm=has_icbm,
    is_sp_release=release,
    is_metric=metric,
    params=FakeParams(**params),
  )
  monkeypatch.setattr(availability, "ui_state", ui)
  monkeypatch.setattr(speed_limit, "ui_state", ui)
  return ui


@pytest.mark.parametrize("kwargs, expected", [
  ({"brand": "rivian", "has_long": True}, True),
  ({"brand": "rivian", "has_long": False}, False),
  ({"brand": "hyundai", "has_long": False, "has_icbm": True}, True),
  ({"brand": "tesla", "has_long": True, "release": True}, False),
  ({"brand": "tesla", "has_long": True, "release": False}, True),
  ({"known": False}, None),
])
def test_assist_available(monkeypatch, kwargs, expected):
  _ui(monkeypatch, **kwargs)
  assert availability.speed_limit_assist_available() is expected


def test_assist_turned_back_to_warning_where_unavailable(monkeypatch):
  ui = _ui(monkeypatch, has_long=False, SpeedLimitMode=int(Mode.assist))
  assert availability.enforce_speed_limit_assist_availability() is False
  assert ui.params.get("SpeedLimitMode") == int(Mode.warning)


@pytest.mark.parametrize("kwargs", [
  {"has_long": True},                     # available
  {"brand": "mock", "has_long": False},   # one failed fingerprint must not downgrade the driver's setting
  {"known": False},                       # car not known yet
])
def test_assist_kept(monkeypatch, kwargs):
  ui = _ui(monkeypatch, SpeedLimitMode=int(Mode.assist), **kwargs)
  availability.enforce_speed_limit_assist_availability()
  assert ui.params.get("SpeedLimitMode") == int(Mode.assist)


def test_mode_values_offer_assist_only_where_available(monkeypatch):
  _ui(monkeypatch, has_long=True)
  assert speed_limit.mode_values() == (0, 1, 2, 3)
  _ui(monkeypatch, has_long=False)
  assert speed_limit.mode_values() == (0, 1, 2)
  _ui(monkeypatch, known=False)
  assert speed_limit.mode_values() == (0, 1, 2)


@pytest.mark.parametrize("offset_type, metric, value, expected", [
  (1, False, 5, "+5 mph"),
  (1, True, -5, "-5 km/h"),
  (2, False, 10, "+10%"),
])
def test_offset_value_label(monkeypatch, offset_type, metric, value, expected):
  _ui(monkeypatch, metric=metric, SpeedLimitOffsetType=offset_type)
  assert speed_limit.offset_value_label(value) == expected


def _step(monkeypatch, values, current, on_change=None):
  """One tap on a ParamStepButton, without drawing it."""
  monkeypatch.setattr(BigButton, "_handle_mouse_release", lambda self, pos: None)
  btn = ParamStepButton.__new__(ParamStepButton)
  btn._step_param, btn._step_values, btn._step_default, btn._step_label = "SpeedLimitMode", values, 1, str
  btn._step_params = FakeParams(SpeedLimitMode=current)
  btn._step_on_change = (lambda: on_change(btn._step_params)) if on_change else None
  btn.set_value = lambda value: None
  btn._handle_mouse_release(None)
  return btn._step_params.get("SpeedLimitMode")


def test_mode_tap_skips_assist_where_unavailable(monkeypatch):
  _ui(monkeypatch, has_long=False)
  assert _step(monkeypatch, speed_limit.mode_values, int(Mode.warning)) == int(Mode.off)


def test_mode_tap_reaches_assist_where_available(monkeypatch):
  _ui(monkeypatch, has_long=True)
  assert _step(monkeypatch, speed_limit.mode_values, int(Mode.warning)) == int(Mode.assist)
  assert _step(monkeypatch, speed_limit.mode_values, int(Mode.assist)) == int(Mode.off)


def test_on_change_sees_the_new_value(monkeypatch):
  # the offset value and the custom note are shown or hidden from the param as soon as the offset type is tapped
  seen = []
  _step(monkeypatch, (0, 1, 2, 3), 0, on_change=lambda params: seen.append(params.get("SpeedLimitMode")))
  assert seen == [1]


def test_offset_tap_from_value_set_elsewhere(monkeypatch):
  # 13 can be set on Sunnylink; the next tap goes to the next listed value
  assert _step(monkeypatch, speed_limit.OFFSET_VALUES, 13) == 15
  assert _step(monkeypatch, speed_limit.OFFSET_VALUES, 30) == -10

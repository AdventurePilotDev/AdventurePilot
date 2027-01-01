"""The speed limit sign as the switch that pauses Speed Limit Assist for this drive (Rivian, big UI): when a tap is
taken, what it writes, and the amber SLA OFF badge.

The button is built without a window, so nothing is drawn. Only Params is replaced, by a dict with the same
get_bool/put_bool calls.
"""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

from openpilot.selfdrive.ui.sunnypilot.onroad import speed_limit as sl
from openpilot.selfdrive.ui.sunnypilot.onroad.sla_pause_button import PAUSE_PARAM, SlaPauseButton
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode


class DictParams:
  def __init__(self, **values):
    self.values = dict(values)

  def get_bool(self, key):
    return bool(self.values.get(key, False))

  def put_bool(self, key, value):
    self.values[key] = bool(value)


def _button(**params):
  btn = SlaPauseButton.__new__(SlaPauseButton)
  btn._params = DictParams(**params)
  btn.paused = btn._params.get_bool(PAUSE_PARAM)
  btn._last_read = 0.0
  btn._click_delay = None
  btn._click_callback = None
  return btn


@pytest.fixture
def drive(monkeypatch):
  def _set(brand="rivian", op_long=True, mode=Mode.assist, onroad=True):
    monkeypatch.setattr(ui_state, "CP", SimpleNamespace(brand=brand, openpilotLongitudinalControl=op_long))
    monkeypatch.setattr(ui_state, "speed_limit_mode", mode)
    monkeypatch.setattr(ui_state, "received_since_started", lambda s: onroad)
  return _set


def test_tap_pauses_and_resumes(drive):
  drive()
  btn = _button()
  btn._handle_mouse_release(None)
  assert btn.paused and btn._params.values[PAUSE_PARAM] is True
  btn._handle_mouse_release(None)
  assert not btn.paused and btn._params.values[PAUSE_PARAM] is False


@pytest.mark.parametrize("why, setup", [
  ("another brand", {"brand": "toyota"}),
  ("no openpilot longitudinal", {"op_long": False}),
  ("Warning mode: a tap must never turn Assist on", {"mode": Mode.warning}),
  ("Information mode", {"mode": Mode.information}),
  ("parked, before the drive starts", {"onroad": False}),
])
def test_tap_is_ignored(drive, why, setup):
  drive(**setup)
  btn = _button()
  btn._handle_mouse_release(None)
  assert not btn.paused, why
  assert PAUSE_PARAM not in btn._params.values, why


def test_no_car_yet(monkeypatch):
  monkeypatch.setattr(ui_state, "CP", None)
  assert not SlaPauseButton.visible()


def test_picks_up_the_flag_cleared_at_the_start_of_a_drive(drive):
  drive()
  btn = _button(**{PAUSE_PARAM: True})
  assert btn.paused
  btn._params.values[PAUSE_PARAM] = False
  btn._update_state()
  assert not btn.paused


class Recorder:
  def __init__(self, real):
    self._real = real
    self.texts = []
    self.colors = []
    self.rects = []

  def draw_text_ex(self, font, text, pos, size, spacing, color):
    self.texts.append(text)

  def draw_rectangle_rounded(self, rect, roundness, segments, color):
    self.rects.append(rect)
    self.colors.append((color.r, color.g, color.b, color.a))

  def __getattr__(self, name):
    if name.startswith("draw_"):
      return lambda *args, **kwargs: None
    return getattr(self._real, name)


@pytest.fixture
def badge(monkeypatch):
  rec = Recorder(sl.rl)
  monkeypatch.setattr(sl, "rl", rec)
  monkeypatch.setattr(sl, "measure_text_cached", lambda font, text, size: SimpleNamespace(x=len(text) * size * 0.6, y=size))
  monkeypatch.setattr(ui_state, "speed_limit_mode", Mode.assist)
  monkeypatch.setattr(ui_state, "is_metric", False)

  def _draw(paused):
    r = sl.SpeedLimitRenderer.__new__(sl.SpeedLimitRenderer)
    r.font_bold = None
    r.sla_paused = paused
    rec.texts.clear()
    rec.colors.clear()
    rec.rects.clear()
    bottom = r._draw_sla_badge(500., 300.)
    return rec, bottom
  return _draw


def test_badge_green_sla_when_active(badge):
  rec, bottom = badge(False)
  assert rec.texts == ["SLA"] and rec.colors == [(0, 255, 0, 255)]
  assert bottom == rec.rects[0].y + rec.rects[0].height


def test_badge_amber_sla_off_when_paused(badge):
  rec, _ = badge(True)
  assert rec.texts == ["SLA OFF"] and rec.colors == [(255, 176, 0, 255)]
  # wide enough for the longer word, still centered under the sign
  box = rec.rects[0]
  assert box.width >= 7 * 36 * 0.6
  assert box.x + box.width / 2 == 500.

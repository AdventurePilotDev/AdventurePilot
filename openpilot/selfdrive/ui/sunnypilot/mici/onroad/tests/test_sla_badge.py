"""The comma 4 SLA badge: green SLA / amber SLA OFF at the top right of the camera view, and a tap on it pauses or
resumes Speed Limit Assist for this drive.

The HUD is built without a window; the raylib draw calls are captured, and Params is a dict with the same calls.
"""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

import raylib_nb as rl

from openpilot.selfdrive.ui.sunnypilot.mici.onroad import hud_renderer as hud_mod
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.hud_renderer import HudRendererSP
from openpilot.selfdrive.ui.sunnypilot.onroad.sla_pause_button import PAUSE_PARAM, SlaPauseButton
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.system.ui.lib.application import MousePos

CAMERA = (72, 0, 464, 240)  # the camera view beside the side panel
CAMERA_WITH_NAV = (0, 0, 275, 240)
ON_BADGE = MousePos(440, 30)
OFF_BADGE = MousePos(300, 180)
GREEN, AMBER = (0, 255, 0), (255, 176, 0)


class DictParams:
  def __init__(self, **values):
    self.values = dict(values)

  def get_bool(self, key):
    return bool(self.values.get(key, False))

  def put_bool(self, key, value):
    self.values[key] = bool(value)


@pytest.fixture
def drive(monkeypatch):
  def _set(brand="rivian", op_long=True, mode=Mode.assist, onroad=True):
    monkeypatch.setattr(ui_state, "CP", SimpleNamespace(brand=brand, openpilotLongitudinalControl=op_long))
    monkeypatch.setattr(ui_state, "speed_limit_mode", mode)
    monkeypatch.setattr(ui_state, "received_since_started", lambda s: onroad)
  _set()
  return _set


@pytest.fixture
def drawn(monkeypatch):
  calls = SimpleNamespace(boxes=[], texts=[])
  monkeypatch.setattr(hud_mod, "measure_text_cached", lambda font, text, size: SimpleNamespace(x=len(text) * size * 0.6, y=size))
  monkeypatch.setattr(hud_mod.rl, "draw_rectangle_rounded", lambda rect, roundness, segments, color: calls.boxes.append((rect, (color.r, color.g, color.b))))
  monkeypatch.setattr(hud_mod.rl, "draw_text_ex", lambda font, text, pos, size, spacing, color: calls.texts.append(text))
  return calls


def _hud(paused=False):
  hud = HudRendererSP.__new__(HudRendererSP)
  hud._rect = rl.Rectangle(*CAMERA)
  hud._font_bold = None
  hud._can_draw_top_icons = True
  hud._show_personality = False
  hud._set_speed_alpha = 0.0
  hud._wheel_hit_rect = None
  hud._angle_tap_armed = hud._angle_tap_consumed = False
  hud._max_tap_armed = hud._max_was_showing = hud._hud_tap_consumed = False
  hud._sla_tap_rect = None
  hud._sla_press_pos = None
  # the MAX target must never be reached by a tap on the badge
  hud._max_tap_ctx = lambda: True
  hud._max_showing = lambda: True
  hud.set_speed_tint = None
  hud._set_speed_changed_time = 0.0
  hud.model_speed_button = SimpleNamespace(model_on=True, toggles=0)
  hud.model_speed_button.toggle = lambda: setattr(hud.model_speed_button, "toggles", hud.model_speed_button.toggles + 1)

  btn = SlaPauseButton.__new__(SlaPauseButton)
  btn._params = DictParams(**{PAUSE_PARAM: paused})
  btn.paused = paused
  btn._last_read = 0.0
  hud.sla_pause_button = btn
  return hud


def _draw(hud, rect=CAMERA):
  hud._draw_sla_badge(rl.Rectangle(*rect))


def _tap(hud, press=ON_BADGE, release=None):
  hud._handle_mouse_press(press)
  hud._handle_mouse_release(release if release is not None else press)


@pytest.mark.parametrize("paused, text, color", [(False, "SLA", GREEN), (True, "SLA OFF", AMBER)])
def test_badge_shows_the_state_clear_of_the_confidence_ball(drive, drawn, paused, text, color):
  _draw(_hud(paused))
  assert drawn.texts == [text]
  box, rgb = drawn.boxes[0]
  assert rgb == color
  assert box.x > 72 + hud_mod.MAX_DRAWN_WIDTH
  assert box.x + box.width <= 536 - 42  # the ball: 10 px margin, 32 px wide


def test_tap_pauses_and_resumes_without_going_home(drive, drawn):
  hud = _hud()
  for paused in (True, False):
    _draw(hud)
    _tap(hud)
    assert hud.sla_pause_button.paused is paused
    assert hud.sla_pause_button._params.values[PAUSE_PARAM] is paused
    assert hud.hud_tap_consumed()
    assert not hud.hud_tap_consumed()  # read once
  assert hud.model_speed_button.toggles == 0


@pytest.mark.parametrize("why, setup", [
  ("another brand", {"brand": "toyota"}),
  ("no openpilot longitudinal", {"op_long": False}),
  ("Warning mode: a tap must never turn Assist on", {"mode": Mode.warning}),
  ("Off", {"mode": Mode.off}),
  ("before the drive starts", {"onroad": False}),
])
def test_no_badge_and_no_tap(drive, drawn, why, setup):
  drive(**setup)
  hud = _hud()
  _draw(hud)
  _tap(hud)
  assert not drawn.boxes, why
  assert not hud.sla_pause_button.paused, why
  assert not hud.hud_tap_consumed(), why


def test_hidden_under_an_alert(drive, drawn):
  hud = _hud()
  _draw(hud)
  hud._can_draw_top_icons = False
  drawn.boxes.clear()
  _draw(hud)
  _tap(hud)
  assert not drawn.boxes and not hud.sla_pause_button.paused


def test_steps_aside_for_the_personality_text(drive, drawn):
  hud = _hud()
  hud._show_personality, hud._set_speed_alpha = True, 1.0
  _draw(hud)
  assert not drawn.boxes
  hud._set_speed_alpha = 0.0  # faded out
  _draw(hud)
  assert drawn.boxes


def test_set_speed_hides_the_badge_only_beside_navigation(drive, drawn):
  hud = _hud(paused=True)
  hud._set_speed_alpha = 1.0
  _draw(hud)
  assert len(drawn.boxes) == 1
  _draw(hud, CAMERA_WITH_NAV)
  assert len(drawn.boxes) == 1
  hud._set_speed_alpha = 0.0
  _draw(hud, CAMERA_WITH_NAV)
  assert len(drawn.boxes) == 2


def test_badge_wins_over_the_max_target_beside_navigation(drive, drawn):
  hud = _hud(paused=True)
  hud._rect = rl.Rectangle(*CAMERA_WITH_NAV)
  _draw(hud, CAMERA_WITH_NAV)
  _tap(hud, press=MousePos(120, 30))  # inside both targets
  assert not hud.sla_pause_button.paused
  assert hud.model_speed_button.toggles == 0


def test_a_swipe_that_starts_on_the_badge_is_not_a_tap(drive, drawn):
  hud = _hud(paused=True)
  _draw(hud)
  _tap(hud, press=MousePos(520, 30), release=MousePos(420, 30))
  assert hud.sla_pause_button.paused
  assert not hud.hud_tap_consumed()


def test_tap_elsewhere_passes_through(drive, drawn):
  hud = _hud()
  _draw(hud)
  _tap(hud, press=OFF_BADGE)
  assert not hud.sla_pause_button.paused
  assert not hud.hud_tap_consumed()

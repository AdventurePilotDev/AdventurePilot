"""The bottom center of the big UI: the steering arc or lane centering, one at a time, and the tap that swaps them.

Built without a window, so nothing is drawn. Params is replaced by a dict with the same put_bool call.
"""
from types import SimpleNamespace

import pytest

rl = pytest.importorskip("raylib_nb")

from openpilot.selfdrive.ui.onroad.alert_renderer import AlertSize
from openpilot.selfdrive.ui.sunnypilot.onroad import bottom_display as bd
from openpilot.selfdrive.ui.sunnypilot.onroad import hud_renderer as hud
from openpilot.selfdrive.ui.sunnypilot.onroad import lane_centering_indicator as lci
from openpilot.selfdrive.ui.sunnypilot.onroad.bottom_display import BottomDisplay, BottomDisplayButton, shown_bottom_display
from openpilot.selfdrive.ui.ui_state import ui_state

SCREEN = rl.Rectangle(30, 30, 2100, 1020)


@pytest.fixture
def settings(monkeypatch):
  def _set(arc, display, enabled=True):
    monkeypatch.setattr(ui_state, "torque_bar", arc)
    monkeypatch.setattr(ui_state, "lane_centering_display", display)
    monkeypatch.setattr(ui_state, "lane_centering_enabled", enabled)
  return _set


def _button():
  btn = BottomDisplayButton.__new__(BottomDisplayButton)
  btn.saved = {}
  btn._params = SimpleNamespace(put_bool=btn.saved.__setitem__)
  btn._chosen = BottomDisplay.NONE
  btn._chosen_at = float('-inf')
  btn._font = None
  btn._click_delay = None
  btn._click_callback = None
  return btn


@pytest.mark.parametrize("arc, display, enabled, shown, tappable", [
  (False, False, True, BottomDisplay.NONE, False),
  (True, False, True, BottomDisplay.STEERING_ARC, True),
  (False, True, True, BottomDisplay.LANE_CENTERING, True),
  (True, True, True, BottomDisplay.LANE_CENTERING, True),
  # Lane Centering itself off: nothing to swap to, so the tap is left to the sidebar
  (True, True, False, BottomDisplay.STEERING_ARC, False),
  (False, True, False, BottomDisplay.NONE, False),
])
def test_what_is_shown(settings, arc, display, enabled, shown, tappable):
  settings(arc, display, enabled)
  assert shown_bottom_display() == shown
  assert BottomDisplayButton.visible() == tappable


def test_a_tap_swaps_and_is_saved(settings):
  settings(arc=True, display=True)
  btn = _button()
  btn._handle_mouse_release(None)
  assert shown_bottom_display() == BottomDisplay.STEERING_ARC
  assert btn.saved == {"LaneCenteringDisplay": False, "TorqueBar": True}
  btn._handle_mouse_release(None)
  assert shown_bottom_display() == BottomDisplay.LANE_CENTERING
  assert btn.saved == {"LaneCenteringDisplay": True, "TorqueBar": False}


@pytest.mark.parametrize("arc, display, enabled", [(False, False, True), (True, True, False)])
def test_a_tap_with_nothing_to_swap_to_saves_nothing(settings, arc, display, enabled):
  settings(arc, display, enabled)
  btn = _button()
  btn._handle_mouse_release(None)
  assert btn.saved == {}


def test_a_late_read_of_the_old_settings_does_not_flash_the_old_choice(settings, monkeypatch):
  now = [100.0]
  monkeypatch.setattr(bd.time, "monotonic", lambda: now[0])
  settings(arc=True, display=False)
  btn = _button()
  btn.swap()
  settings(arc=True, display=False)
  btn.update()
  assert shown_bottom_display() == BottomDisplay.LANE_CENTERING
  # after that the settings decide again, so a change in the settings screen is followed
  now[0] += bd.HOLD_S
  settings(arc=True, display=False)
  btn.update()
  assert shown_bottom_display() == BottomDisplay.STEERING_ARC


def test_a_tap_names_the_new_display_for_a_moment(settings, monkeypatch):
  now = [100.0]
  monkeypatch.setattr(bd.time, "monotonic", lambda: now[0])
  settings(arc=True, display=False)
  btn = _button()
  assert btn.label() == ""
  btn.swap()
  assert btn.label() == "Lane Centering"
  now[0] += 1
  btn.swap()
  assert btn.label() == "Steering Arc"
  now[0] += bd.LABEL_S - 0.1
  assert btn.label() == "Steering Arc"
  now[0] += 0.1
  assert btn.label() == ""


def test_the_name_goes_away_when_lane_centering_is_turned_off(settings):
  settings(arc=True, display=False)
  btn = _button()
  btn.swap()
  settings(arc=True, display=True, enabled=False)
  assert btn.label() == ""


def test_the_name_is_centered_and_clear_of_the_display_below(settings, monkeypatch):
  settings(arc=True, display=False)
  btn = _button()
  pills, texts = [], []
  monkeypatch.setattr(bd, "measure_text_cached", lambda font, text, size: rl.Vector2(300, 46))
  monkeypatch.setattr(bd, "rl", SimpleNamespace(
    Rectangle=rl.Rectangle, Vector2=rl.Vector2, Color=rl.Color,
    draw_rectangle_rounded=lambda r, *args: pills.append(r), draw_text_ex=lambda font, text, *args: texts.append(text)))
  btn.draw_label(SCREEN)
  assert pills == [] and texts == []
  btn.swap()
  btn.draw_label(SCREEN)
  pill, = pills
  assert texts == ["Lane Centering"]
  assert pill.x + pill.width / 2 == pytest.approx(SCREEN.x + SCREEN.width / 2)
  assert pill.y + pill.height < SCREEN.y + SCREEN.height - lci.PILL_BOTTOM_GAP - lci.PILL_H


def test_the_tap_target_is_the_bottom_center():
  r = BottomDisplayButton.place(SCREEN)
  assert r.x + r.width / 2 == SCREEN.x + SCREEN.width / 2
  assert r.y + r.height == pytest.approx(SCREEN.y + SCREEN.height)
  # clear of the driver monitoring face in either bottom corner
  assert r.x - SCREEN.x > 400


def _space(monkeypatch, developer_ui, alert_size=None, alert_y=700):
  monkeypatch.setattr(ui_state, "developer_ui", developer_ui)
  monkeypatch.setattr(hud, "get_alert", lambda sm: None if alert_size is None else SimpleNamespace(size=alert_size))
  h = hud.HudRendererSP.__new__(hud.HudRendererSP)
  h._alert_layout = SimpleNamespace(_get_alert_rect=lambda rect, size: rl.Rectangle(0, alert_y, 100, 100))
  r = h._above_bottom_bars(SCREEN)
  assert (r.x, r.y, r.width) == (SCREEN.x, SCREEN.y, SCREEN.width)
  return r.y + r.height


def test_lane_centering_stays_above_the_developer_bar_and_an_alert(monkeypatch):
  assert _space(monkeypatch, 0) == 1050
  assert _space(monkeypatch, 3) == 990
  assert _space(monkeypatch, 3, AlertSize.small) == 700
  assert _space(monkeypatch, 3, AlertSize.mid) == 700
  # a full alert covers the screen anyway
  assert _space(monkeypatch, 3, AlertSize.full) == 990


def test_lane_centering_sits_at_the_bottom_of_its_space(monkeypatch):
  ind = lci.LaneCenteringIndicator.__new__(lci.LaneCenteringIndicator)
  ind._font_bold = None
  ind._shown_state, ind._shown_single_line, ind._shown_color = lci.GATED, False, lci.GRAY
  bars = []
  monkeypatch.setattr(ind, "_draw_text", lambda *args: None, raising=False)
  monkeypatch.setattr(ind, "_draw_offset", lambda *args: None, raising=False)
  monkeypatch.setattr(ind, "_draw_bar", lambda x, y, w, h: bars.append((x + w / 2, y + h)), raising=False)
  ind._render_pill(SCREEN)
  (center, bottom), = bars
  assert center == SCREEN.x + SCREEN.width / 2
  assert SCREEN.y + SCREEN.height - 60 < bottom < SCREEN.y + SCREEN.height

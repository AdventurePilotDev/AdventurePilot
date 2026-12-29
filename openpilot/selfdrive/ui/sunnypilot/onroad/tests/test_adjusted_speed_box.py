"""The "Adjusted" box under MAX on the big UI (issue #23): the speed Speed Limit Assist is holding the vehicle to,
shown only while Assist is active and below the set speed.

Built without a window: the drawing calls are replaced by a recorder, longitudinalPlanSP is a real capnp message.
"""
from types import SimpleNamespace

import pytest

pytest.importorskip("raylib_nb")

from openpilot.cereal import messaging
from openpilot.common.constants import CV
from openpilot.selfdrive.ui.sunnypilot.onroad import hud_renderer as hud
from openpilot.selfdrive.ui.ui_state import ui_state


class Recorder:
  def __init__(self, real):
    self._real = real
    self.texts = []

  def draw_text_ex(self, font, text, pos, size, spacing, color):
    self.texts.append(text)

  def draw_rectangle_rounded(self, *args):
    pass

  def draw_rectangle_rounded_lines_ex(self, *args):
    pass

  def __getattr__(self, name):
    return getattr(self._real, name)


class FakeSubMaster:
  def __init__(self, active, v_target):
    msg = messaging.new_message('longitudinalPlanSP')
    msg.longitudinalPlanSP.speedLimit.assist.active = active
    msg.longitudinalPlanSP.speedLimit.assist.vTarget = v_target
    self._lp = msg.as_reader().longitudinalPlanSP

  def __getitem__(self, s):
    assert s == "longitudinalPlanSP"
    return self._lp


@pytest.fixture
def draw(monkeypatch):
  rec = Recorder(hud.rl)
  monkeypatch.setattr(hud, "rl", rec)
  monkeypatch.setattr(hud, "measure_text_cached", lambda font, text, size: SimpleNamespace(x=len(text) * size * 0.5, y=size))
  monkeypatch.setattr(ui_state, "is_metric", True)

  def _draw(*, active=True, v_target_kph=60., set_speed=90., cruise_set=True):
    monkeypatch.setattr(ui_state, "sm", FakeSubMaster(active, v_target_kph * CV.KPH_TO_MS))
    r = hud.HudRendererSP.__new__(hud.HudRendererSP)
    r._font_semi_bold = r._font_bold = None
    r.is_cruise_set, r.set_speed, r.speed_conv = cruise_set, set_speed, CV.MS_TO_KPH
    rec.texts.clear()
    r._draw_adjusted_speed(hud.rl.Rectangle(60, 45, 200, 204), False)
    return list(rec.texts)
  return _draw


def test_shown_while_assist_lowers_the_speed(draw):
  assert draw(v_target_kph=63.) == ["ADJUSTED", "63"]


@pytest.mark.parametrize("kwargs", [
  {"active": False},
  {"cruise_set": False},
  {"v_target_kph": 90.},  # at the set speed: nothing adjusted
  {"v_target_kph": 255.},  # Assist's "no target" value
])
def test_hidden_otherwise(draw, kwargs):
  assert draw(**kwargs) == []

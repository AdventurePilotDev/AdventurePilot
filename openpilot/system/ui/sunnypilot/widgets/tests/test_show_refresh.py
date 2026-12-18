"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Reopening a settings page shows each setting's current value, not the one it had when the page was built:
a value changed meanwhile (from Sunnylink, or by the car) must not keep showing the old position.
"""
import pytest

pytest.importorskip("raylib_nb")

from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.sunnypilot.widgets.list_view import toggle_item_sp, option_item_sp, multiple_button_item_sp


@pytest.fixture(autouse=True)
def _no_fonts(monkeypatch):
  # fonts are only loaded once the real UI opens its window; nothing here draws
  monkeypatch.setattr(gui_app, "font", lambda *args, **kwargs: None)


class FakeParams:
  def __init__(self, **values):
    self.values = values

  def get_bool(self, key):
    return bool(self.values[key])

  def get(self, key, return_default=False):
    return self.values[key]


def test_toggle_rereads_on_show():
  item = toggle_item_sp("Mads", param="Mads")
  item.action_item.toggle.params = FakeParams(Mads=not item.action_item.get_state())
  expected = item.action_item.toggle.params.values["Mads"]
  item.show_event()
  assert item.action_item.get_state() == expected


def test_option_rereads_on_show():
  item = option_item_sp("Stop distance", param="SPStopDistance", min_value=45, max_value=60)
  item.action_item.params = FakeParams(SPStopDistance=47)
  item.show_event()
  assert item.action_item.get_value() == 47


def test_multiple_button_rereads_on_show():
  item = multiple_button_item_sp("Personality", "", buttons=["Aggressive", "Standard", "Relaxed"], param="LongitudinalPersonality")
  item.action_item.params = FakeParams(LongitudinalPersonality=2)
  item.show_event()
  assert item.action_item.selected_button == 2

"""A Rivian ACC press withheld from the ACM must not arm MADS lateral the panda never allowed.

Route 4440a486580ed7c6/0000012f--a54acf9012 seg 0: ACC press with the belt unlatched put MADS in "paused"; when the belt
latched, MADS resumed lateral, the panda (which never saw an engage) rejected every steering frame, and MADS raised
controlsMismatchLateral.
"""
import ast
import inspect
from types import SimpleNamespace

from openpilot.cereal import custom, log
from openpilot.common.realtime import DT_CTRL
from openpilot.selfdrive.selfdrived import rivian_enable
from openpilot.selfdrive.selfdrived.events import Events, ET
from openpilot.selfdrive.selfdrived.rivian_enable import filter_blocked_enable_for_selfdrive, filter_blocked_enable_for_mads
from openpilot.sunnypilot.mads.state import StateMachine, SOFT_DISABLE_TIME
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP

EventName = log.OnroadEvent.EventName
MadsState = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState


def _mads():
  selfdrive = SimpleNamespace(events=Events(), events_sp=EventsSP(), enabled=False,
                              state_machine=SimpleNamespace(soft_disable_timer=int(SOFT_DISABLE_TIME / DT_CTRL),
                                                            current_alert_types=[]))
  return StateMachine(SimpleNamespace(selfdrive=selfdrive)), selfdrive.events, selfdrive.events_sp


def _step(sm, events, events_sp, brand, names, filtered=True):
  events.clear()
  events_sp.clear()
  for n in names:
    events.add(n)
  if filtered:
    filter_blocked_enable_for_selfdrive(events, brand)
    # the openpilot state machine runs here and shows the noEntry alert
    filter_blocked_enable_for_mads(events, brand)
  sm.update()
  return sm.state


BLOCKED_PRESS = (EventName.buttonEnable, EventName.seatbeltNotLatched)


def test_setup_reproduces_the_unfiltered_hazard():
  # Without the filter, MADS takes the blocked press as "engage lateral, paused" and resumes once the belt latches.
  sm, ev, ev_sp = _mads()
  assert _step(sm, ev, ev_sp, 'rivian', BLOCKED_PRESS, filtered=False) == MadsState.paused


def test_rivian_blocked_press_does_not_arm_mads():
  sm, ev, ev_sp = _mads()
  assert _step(sm, ev, ev_sp, 'rivian', BLOCKED_PRESS) == MadsState.disabled
  # belt latches: nothing to resume
  assert _step(sm, ev, ev_sp, 'rivian', ()) == MadsState.disabled


def test_rivian_press_still_surfaces_no_entry_to_selfdrive():
  ev = Events()
  for n in BLOCKED_PRESS:
    ev.add(n)
  filter_blocked_enable_for_selfdrive(ev, 'rivian')
  assert ev.has(EventName.buttonEnable) and ev.contains(ET.NO_ENTRY)


def test_rivian_press_without_no_entry_is_dropped():
  ev = Events()
  ev.add(EventName.buttonEnable)
  filter_blocked_enable_for_selfdrive(ev, 'rivian')
  assert not ev.has(EventName.buttonEnable)


def test_other_brands_unchanged():
  sm, ev, ev_sp = _mads()
  assert _step(sm, ev, ev_sp, 'hyundai', BLOCKED_PRESS) == MadsState.paused


def test_selfdrived_filters_before_mads_update():
  # selfdrived.py imports msgq, so check the call order in its source instead of importing it.
  path = inspect.getfile(rivian_enable).replace('rivian_enable.py', 'selfdrived.py')
  tree = ast.parse(open(path).read())
  step = next(n for n in ast.walk(tree) if isinstance(n, ast.FunctionDef) and n.name == 'step')
  lines = {ast.unparse(n.func): n.lineno for n in ast.walk(step) if isinstance(n, ast.Call)}
  assert 'filter_blocked_enable_for_mads' in lines and 'self.mads.update' in lines
  assert lines['self.state_machine.update'] < lines['filter_blocked_enable_for_mads'] < lines['self.mads.update']

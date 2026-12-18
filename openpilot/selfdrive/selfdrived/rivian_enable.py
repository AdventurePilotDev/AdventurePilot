"""Rivian: what a blocked ACC press may do.

Rivian is pcmCruise, so a real engage arrives as pcmEnable (the stock cruise ECU engaged). card only sets
buttonEnable for an ACC press it kept from the cruise ECU (or the ECU refused), so the driver sees the usual
noEntry alert with the reason. That press must never engage anything:

- selfdrived: drop it unless a NO_ENTRY event is present (it is only there to surface that alert).
- MADS: drop it before MADS sees it, always. With unified engagement, MADS reads buttonEnable + a "paused" noEntry
  reason (seatbelt, door, gear, park brake, brake hold) as "engage lateral, paused", and silently resumes lateral
  once the reason clears. The panda never saw an engage (the press was withheld from the cruise ECU, and it is not
  the MADS stalk gesture), so it keeps lateral blocked, rejects every steering frame, and after 2 s MADS raises
  controlsMismatchLateral (route 4440a486580ed7c6/0000012f--a54acf9012 seg 0: ACC press at 23.7 s with the belt
  unlatched, belt latched at 30.5 s, red alert at 32.5 s).
"""
from openpilot.cereal import log
from openpilot.selfdrive.selfdrived.events import Events, ET

EventName = log.OnroadEvent.EventName


def filter_blocked_enable_for_selfdrive(events: Events, brand: str) -> None:
  if brand == 'rivian' and not events.contains(ET.NO_ENTRY):
    events.remove(EventName.buttonEnable)


def filter_blocked_enable_for_mads(events: Events, brand: str) -> None:
  if brand == 'rivian':
    events.remove(EventName.buttonEnable)

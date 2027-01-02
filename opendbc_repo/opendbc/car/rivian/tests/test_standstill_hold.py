"""The truck must not nudge forward while stopped behind a car.

The replay is route 4440a486580ed7c6/00000108--aebbe70d47 segment 23, t=40-60 s: a stop 5 m behind a stationary car
where openpilot flipped between "stopping" and "pid" about twice a second and asked for up to +0.17 m/s^2 while the
truck stood still. See standstill_hold.py.
"""
import gzip
import json
import os
import unittest
from types import SimpleNamespace
from unittest import mock

from opendbc.car import structs
from opendbc.car.rivian.carcontroller import CarController
from opendbc.car.rivian.tests.test_rivian import _long_cp
from opendbc.car.rivian.standstill_hold import LEAD_MOVING_FRAMES, RELEASE_ACCEL, RELEASE_FRAMES, TAP_GRACE_FRAMES, StandstillHold

LongCtrlState = structs.CarControl.Actuators.LongControlState
FIXTURE = os.path.join(os.path.dirname(__file__), "data", "rivian_standstill_chatter.json.gz")
STOP_ACCEL = -0.2
STOPPING, PID = LongCtrlState.stopping, LongCtrlState.pid


def load_frames():
  with gzip.open(FIXTURE, "rt") as f:
    fixture = json.load(f)
  return [dict(zip(fixture["fields"], frame, strict=True)) for frame in fixture["frames"]]


def run(hold, steps):
  # steps: (accel, longControlState, standstill, vEgo, long_allowed) per frame
  return [hold.update(*step) for step in steps]


class TestStandstillHoldReplay(unittest.TestCase):
  @classmethod
  def setUpClass(cls):
    cls.frames = load_frames()

  def _replay(self, hold):
    out = []
    for f in self.frames:
      allowed = f["longActive"] and f["cruiseEnabled"] and not f["gasPressed"] and not f["brakePressed"]
      accel = f["accel"] if hold is None else hold.update(f["accel"], getattr(LongCtrlState, f["longControlState"]),
                                                              f["standstill"], f["vEgo"], allowed)
      out.append((f, accel))
    return out

  def test_recording_shows_the_nudging(self):
    # without the hold, openpilot asked to move off while the truck stood still behind the car
    stopped = [accel for f, accel in self._replay(None) if f["standstill"]]
    self.assertGreater(max(stopped), 0.1)

  def test_hold_keeps_the_brake_on(self):
    stopped = [accel for f, accel in self._replay(StandstillHold(STOP_ACCEL)) if f["standstill"]]
    self.assertGreater(len(stopped), 1000)
    self.assertLessEqual(max(stopped), STOP_ACCEL)

  def test_hold_never_brakes_less_than_openpilot(self):
    for f, accel in self._replay(StandstillHold(STOP_ACCEL)):
      self.assertLessEqual(accel, f["accel"])


class TestStandstillHold(unittest.TestCase):
  def setUp(self):
    self.hold = StandstillHold(STOP_ACCEL)
    run(self.hold, [(-0.27, STOPPING, True, 0.0, True)])  # stopped: the hold is on
    self.assertTrue(self.hold.active)

  def test_not_latched_while_driving(self):
    hold = StandstillHold(STOP_ACCEL)
    self.assertEqual(run(hold, [(0.5, PID, False, 10.0, True), (0.15, PID, True, 0.0, True)]), [0.5, 0.15])
    self.assertFalse(hold.active)

  def test_releases_on_a_steady_move_off(self):
    out = run(self.hold, [(RELEASE_ACCEL, PID, True, 0.0, True)] * RELEASE_FRAMES)
    self.assertEqual(out[:-1], [STOP_ACCEL] * (RELEASE_FRAMES - 1))
    self.assertEqual(out[-1], RELEASE_ACCEL)
    self.assertFalse(self.hold.active)

  def test_a_dip_restarts_the_count(self):
    steps = [(0.5, PID, True, 0.0, True)] * (RELEASE_FRAMES - 1) + [(0.1, PID, True, 0.0, True)]
    steps += [(0.5, PID, True, 0.0, True)] * (RELEASE_FRAMES - 1)
    self.assertTrue(all(a == STOP_ACCEL for a in run(self.hold, steps)))
    self.assertTrue(self.hold.active)

  def test_stopping_frames_do_not_count_towards_release(self):
    steps = [(0.5, STOPPING, True, 0.0, True)] * (RELEASE_FRAMES * 2)
    self.assertTrue(all(a == STOP_ACCEL for a in run(self.hold, steps)))

  def test_keeps_harder_braking(self):
    self.assertEqual(run(self.hold, [(-1.0, STOPPING, True, 0.0, True)]), [-1.0])

  def test_lets_go_when_long_is_not_allowed(self):
    # brake, gas or disengage: the controller zeroes the request itself; the hold must not stick around after
    self.assertEqual(run(self.hold, [(0.0, PID, True, 0.0, False)]), [0.0])
    self.assertFalse(self.hold.active)
    self.assertEqual(run(self.hold, [(0.15, PID, True, 0.0, True)]), [0.15])

  def test_lets_go_when_moving(self):
    self.assertEqual(run(self.hold, [(0.15, PID, False, 0.5, True)]), [0.15])
    self.assertFalse(self.hold.active)

  def test_gentle_go_releases_only_when_the_lead_moves(self):
    # the model can sit at 0.12 m/s^2 for a second: let go when the car ahead is leaving, keep the brake when it is not
    for lead_speed, released in [(0.0, False), (0.4, False), (1.0, True)]:
      with self.subTest(lead_speed=lead_speed):
        self.setUp()
        out = run(self.hold, [(0.12, PID, True, 0.0, True, False, False, lead_speed)] * 100)
        self.assertEqual(out[:LEAD_MOVING_FRAMES - 1], [STOP_ACCEL] * (LEAD_MOVING_FRAMES - 1))
        self.assertEqual(out[-1], 0.12 if released else STOP_ACCEL)

  def test_moving_lead_does_not_release_while_openpilot_says_stop(self):
    out = run(self.hold, [(-0.1, STOPPING, True, 0.0, True, False, False, 3.0)] * 100)
    self.assertTrue(all(a == STOP_ACCEL for a in out))

  def test_tap_does_not_bring_the_brake_back(self):
    run(self.hold, [(0.0, PID, True, 0.0, False, True)] * 10)  # gas
    # the planner starts over: a few frames of "stopping", then "go" again
    out = run(self.hold, [(-0.01, STOPPING, True, 0.0, True)] * 5 + [(0.1, PID, True, 0.0, True)] * 20)
    self.assertEqual(out, [-0.01] * 5 + [0.1] * 20)

  def test_hold_comes_back_after_a_tap_if_openpilot_still_says_stop(self):
    run(self.hold, [(0.0, PID, True, 0.0, False, True)])
    out = run(self.hold, [(-0.05, STOPPING, True, 0.0, True)] * TAP_GRACE_FRAMES)
    self.assertEqual(out[-2:], [-0.05, STOP_ACCEL])

  def test_brake_ends_the_tap_grace(self):
    run(self.hold, [(0.0, PID, True, 0.0, False, True), (0.0, PID, True, 0.0, False, False, True)])
    self.assertEqual(run(self.hold, [(-0.05, STOPPING, True, 0.0, True)]), [STOP_ACCEL])


class TestCarControllerHold(unittest.TestCase):
  def _sent(self, lead):
    CP = _long_cp()  # a real Rivian CarParams: the angle controller's vehicle model needs mass, wheelbase and so on
    self.assertAlmostEqual(CP.stopAccel, STOP_ACCEL, places=5)
    controller = CarController({"pt": "rivian_primary_actuator"}, CP, structs.CarParamsSP())
    CS = SimpleNamespace(acm_lka_hba_cmd={"ACM_hbaSysState": 0, "ACM_hbaLamp": 0, "ACM_hbaOnOffState": 0, "ACM_slifOnOffState": 0},
                         sccm_wheel_touch={"SCCM_WheelTouch_Counter": 0, "SCCM_WheelTouch_HandsOn": 0,
                                           "SCCM_WheelTouch_CapacitiveValue": 0, "SCCM_WheelTouch_Calibration": 100,
                                           "SCCM_WheelTouch_ResistiveValue": 0},
                         toi_fault=False, torque_tx_refused=False, hands_on_level=1, eac_status=1, eac_error_code=0,
                         acm_fault_supervisor_state=0, vdm_adas_status=[])
    sent = []
    for accel, state in [(-0.27, STOPPING)] + [(0.15, PID)] * (LEAD_MOVING_FRAMES + 1):
      CS.out = structs.CarState(vEgo=0.0, standstill=True, cruiseState=structs.CarState.CruiseState(enabled=True))
      CC = structs.CarControl(enabled=True, longActive=True,
                              actuators=structs.CarControl.Actuators(accel=accel, longControlState=state))
      with mock.patch("opendbc.car.rivian.carcontroller.create_longitudinal", return_value=None) as create:
        controller.update(CC.as_reader(), structs.CarControlSP(leadOne=lead), CS, 0)
      sent.append(create.call_args.args[2])
    return sent

  def test_controller_sends_the_hold(self):
    # no lead, a stationary radar lead, and a moving "lead" only the camera sees all keep the brake on
    for lead in (structs.LeadData(), structs.LeadData(status=True, radar=True, vLead=0.0), structs.LeadData(status=True, radar=False, vLead=3.0),
                 structs.LeadData(status=False, radar=True, vLead=3.0)):
      with self.subTest(lead=lead):
        sent = self._sent(lead)
        self.assertAlmostEqual(sent[0], -0.27, places=3)
        self.assertTrue(all(abs(a - STOP_ACCEL) < 1e-3 for a in sent[1:]), sent)

  def test_controller_lets_go_behind_a_departing_lead(self):
    sent = self._sent(structs.LeadData(status=True, radar=True, vLead=1.0))
    self.assertAlmostEqual(sent[1], STOP_ACCEL, places=3)
    self.assertAlmostEqual(sent[-1], 0.15, places=3)


if __name__ == "__main__":
  unittest.main()

#!/usr/bin/env python3
"""Torque equivalence: the main proof of the unification invariant.

On a truck with no 0x1310 (base harness), the unified build must behave the way upcoming/dev does
today. This drives upcoming/dev's CarController (frozen under tests/legacy_dev_carcontroller.py)
and the unified CarController with a base-harness CarParams over the same synthetic-but-realistic
CarState/CarControl sequence - lat on/off, ramps, a ToiFlt latch, a ToiActive dropout, panda
refusals, steering past 90 deg, driver torque, brake, gear changes, standstill, openpilot long with
a stock-ACC cancel - and asserts the emitted 0x120 bytes and the 0x162/0x321/0x160 frames are
identical frame by frame, that no 0x100/0x110 is emitted, and that carOutput matches.

The one allowed difference exercised here is "brake drops lateral on the same frame" (MADS set to
drop/pause lateral on the brake): the unified controller drops lat_active on the brake frame the
panda reads off the bus, dev does not. test_brake_same_frame_difference asserts exactly that
difference - the unified 0x120 at zero torque and request, dev's still carrying torque - and that
every frame before it is identical. The MADS drive-gear gate (allowed difference 1) is shared code
(mads.py), so both controllers see the same gated lat_active; the gear-change frames are compared
for identity like everything else.
"""
import unittest

from opendbc.car import structs
from opendbc.car.rivian.carcontroller import CarController
from opendbc.car.rivian.interface import CarInterface
from opendbc.car.rivian.tests.legacy_dev_carcontroller import CarController as LegacyCarController
from opendbc.car.rivian.values import CAR
from opendbc.safety import ALTERNATIVE_EXPERIENCE

GearShifter = structs.CarState.GearShifter
LongCtrlState = structs.CarControl.Actuators.LongControlState

DBC_NAMES = {"pt": "rivian_primary_actuator"}
ANGLE_ADDRS = (0x100, 0x110)


def _base_cp():
  # a real base-harness CarParams: no 0x1310 (no xnor box), no 0x131a. After the unification this
  # is a full torque config, never dashcam. openpilot long is set per test below.
  fp = {i: {} for i in range(8)}
  fp[0][0x321] = 7  # SCCM_WheelTouch (not GEN2)
  return CarInterface.get_params(CAR.RIVIAN_R1, fp, [], alpha_long=False, is_release=False, docs=False)


def _vdm(counter):
  return dict(VDM_AdasStatus_Checksum=0, VDM_AdasStatus_Counter=counter % 15, VDM_AdasDecelLimit=0,
              VDM_AdasDriverAccelPriorityStatus=0, VDM_AdasFaultStatus=0, VDM_AdasAccelLimit=0,
              VDM_AdasDriverModeStatus=0, VDM_AdasUnkown1=0, VDM_AdasInterfaceStatus=0,
              VDM_AdasVehicleHoldStatus=0, VDM_UserAdasRequest=0)


def _frames():
  """One dict per 10 ms frame: (lat, torque demand, curvature, v_ego, wheel angle, driver torque,
  pressed, gear, brake, standstill, cruise enabled, toi_fault, toi_active, refused, cancel,
  long_active, accel). Deterministic; covers every mechanism the two controllers share."""
  frames = []

  def add(**kw):
    frames.append(kw)

  # A: standstill, lateral off
  for _ in range(20):
    add(lat=False, torque=0.0, curv=0.0, v=0.0, angle=0.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=True, cruise=False,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=False, accel=0.0)

  # B: engage; speed and torque ramp; a stock-ACC cancel mid-drive; openpilot long running
  for i in range(250):
    n = i
    v = min(n * 0.12, 12.0)
    torque = min(n * 0.01, 0.8)
    angle = min(n * 0.5, 40.0)
    add(lat=True, torque=torque, curv=0.002, v=v, angle=angle, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=False, cruise=n >= 10,
        toi_fault=False, toi_active=True, refused=False, cancel=100 <= n < 108,
        long_active=n >= 10, accel=0.5 * ((n % 40) / 40.0 - 0.5))

  # C: wheel past 90 deg - both controllers must blip the TOI request on the same frames
  for i in range(120):
    add(lat=True, torque=0.9, curv=0.004, v=12.0, angle=min(40.0 + i * 2.0, 150.0), drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=False, cruise=True,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=True, accel=0.0)

  # D: a latched EPAS ToiFlt - the controller releases the request to clear it, then it clears
  for i in range(80):
    add(lat=True, torque=0.7, curv=0.002, v=12.0, angle=30.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=False, cruise=True,
        toi_fault=i < 40, toi_active=True, refused=False, cancel=False, long_active=True, accel=0.0)

  # E: the EPAS stops taking torque with no ToiFlt (dropout): release, re-arm, then back
  for i in range(120):
    add(lat=True, torque=0.6, curv=0.001, v=11.0, angle=20.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=False, cruise=True,
        toi_fault=False, toi_active=i >= 80, refused=False, cancel=False, long_active=True, accel=0.0)

  # F: the panda refuses torque frames: both restart their rate-limit memory from zero
  for i in range(30):
    add(lat=True, torque=0.6, curv=0.001, v=11.0, angle=20.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=False, cruise=True,
        toi_fault=False, toi_active=True, refused=i < 5, cancel=False, long_active=True, accel=0.0)

  # G: driver overpowers (torsion + pressed), then lets go
  for i in range(60):
    add(lat=True, torque=0.5, curv=0.001, v=11.0, angle=20.0, drv_torque=6.0 if i < 30 else 0.0,
        pressed=i < 30, gear=GearShifter.drive, brake=False, standstill=False, cruise=True,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=True, accel=0.0)

  # H: brake press with the default MADS mode (no same-frame drop): lat stays, long zeroes
  for i in range(20):
    add(lat=True, torque=0.5, curv=0.001, v=10.0, angle=20.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=i < 10, standstill=False, cruise=True,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=True, accel=0.2)

  # I: gear changes - the shared MADS drive-gear gate drops lat in R/P for both controllers
  for i in range(25):
    gear = GearShifter.reverse if i < 10 else (GearShifter.park if i < 15 else GearShifter.drive)
    add(lat=True, torque=0.5, curv=0.001, v=2.0, angle=5.0, drv_torque=0.0, pressed=False,
        gear=gear, brake=False, standstill=False, cruise=True,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=True, accel=0.0)

  # J: lateral off, coasting down to a stop
  for i in range(30):
    add(lat=False, torque=0.0, curv=0.0, v=max(12.0 - i * 0.4, 0.0), angle=0.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=(i >= 29), cruise=True,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=False, accel=0.0)

  # K: standstill under openpilot long: the brake hold, both controllers' StandstillHold
  for _ in range(20):
    add(lat=False, torque=0.0, curv=0.0, v=0.0, angle=0.0, drv_torque=0.0, pressed=False,
        gear=GearShifter.drive, brake=False, standstill=True, cruise=True,
        toi_fault=False, toi_active=True, refused=False, cancel=False, long_active=True, accel=-1.0)

  return frames


class _Recorder:
  __slots__ = ("by_addr", "torque", "torque_output", "steering_angle", "toi_dropout_warn")

  def __init__(self):
    self.by_addr = {}
    self.torque = None
    self.torque_output = None
    self.steering_angle = None
    self.toi_dropout_warn = None

  def add(self, can_sends, new_actuators, cs):
    for addr, _dat, bus in can_sends:
      self.by_addr.setdefault(addr, []).append((bus, bytes(_dat)))
    self.torque = new_actuators.torque
    self.torque_output = new_actuators.torqueOutputCan
    self.steering_angle = new_actuators.steeringAngleDeg
    self.toi_dropout_warn = cs.toi_dropout_warn


def _run_both(frames, alternative_experience=0, openpilot_long=True):
  cp = _base_cp()
  cp.openpilotLongitudinalControl = openpilot_long
  cp.alternativeExperience = alternative_experience
  cc_sp = structs.CarControlSP()
  cc_sp.mads.available = True
  legacy = LegacyCarController(DBC_NAMES, cp, cc_sp)
  unified = CarController(DBC_NAMES, cp, cc_sp)

  legacy_recs, unified_recs = [], []
  for i, f in enumerate(frames):
    cc = structs.CarControl()
    cc.latActive = f["lat"]
    cc.enabled = f["lat"]
    cc.longActive = f["long_active"]
    cc.actuators.torque = f["torque"]
    cc.actuators.curvature = f["curv"]
    cc.actuators.accel = f["accel"]
    cc.actuators.longControlState = LongCtrlState.pid
    cc.cruiseControl.cancel = f["cancel"]
    cc = cc.as_reader()

    for ctrl, recs in ((legacy, legacy_recs), (unified, unified_recs)):
      out = structs.CarState()
      out.gearShifter = f["gear"]
      out.vEgo = f["v"]
      out.vEgoRaw = f["v"]
      out.aEgo = 0.0
      out.steeringAngleDeg = f["angle"]
      out.steeringRateDeg = 0.0
      out.steeringTorque = f["drv_torque"]
      out.steeringPressed = f["pressed"]
      out.brakePressed = f["brake"]
      out.standstill = f["standstill"]
      out.cruiseState = structs.CarState.CruiseState(enabled=f["cruise"])
      cs = type("CS", (object,), {})()
      cs.out = out
      cs.acm_lka_hba_cmd = {"ACM_hbaSysState": 0, "ACM_hbaLamp": 0, "ACM_hbaOnOffState": 0, "ACM_slifOnOffState": 0}
      cs.sccm_wheel_touch = {"SCCM_WheelTouch_Counter": 0, "SCCM_WheelTouch_HandsOn": 0,
                             "SCCM_WheelTouch_CapacitiveValue": 0, "SCCM_WheelTouch_Calibration": 100,
                             "SCCM_WheelTouch_ResistiveValue": 0}
      cs.vdm_adas_status = [_vdm(i)]
      cs.toi_fault = f["toi_fault"]
      cs.toi_active = f["toi_active"]
      cs.torque_tx_refused = f["refused"]
      cs.hands_on_level = 1
      cs.eac_status = 1
      cs.eac_error_code = 0
      cs.acm_fault_supervisor_state = 0

      new_actuators, can_sends = ctrl.update(cc, cc_sp, cs, i * 10_000_000)
      rec = _Recorder()
      rec.add(can_sends, new_actuators, cs)
      recs.append(rec)
  return legacy_recs, unified_recs


def _decode_0x120(dat):
  # ACM_lkaStrToqReq (11-bit, offset 1024) and ACM_lkaActToi, as dev's tests decoded them
  return ((dat[2] << 3) | (dat[3] >> 5)) - 1024, (dat[3] >> 4) & 1


class TestTorqueEquivalence(unittest.TestCase):
  def test_base_matches_dev_frame_by_frame(self):
    frames = _frames()
    legacy_recs, unified_recs = _run_both(frames)
    self.assertGreater(len(frames), 700, "the sequence must actually cover the mechanisms")

    saw_torque_frame = saw_wheel_touch = saw_long = saw_adas = False
    for i, (lr, ur) in enumerate(zip(legacy_recs, unified_recs)):
      # no angle frames on a base truck, ever
      self.assertFalse([a for a in ur.by_addr if a in ANGLE_ADDRS], f"frame {i}: unified emitted 0x100/0x110 on a base harness")
      # the torque frame every frame, byte-identical
      self.assertIn(0x120, ur.by_addr, f"frame {i}")
      self.assertEqual(lr.by_addr.get(0x120), ur.by_addr[0x120], f"frame {i}: 0x120 differs")
      saw_torque_frame = True
      # every other emitted frame, identical per address (0x321 every 5th frame, 0x160/0x162 under long)
      for addr in set(lr.by_addr) | set(ur.by_addr):
        self.assertEqual(lr.by_addr.get(addr), ur.by_addr.get(addr), f"frame {i}: addr {addr:#x} differs")
      if 0x321 in ur.by_addr:
        saw_wheel_touch = True
      if 0x160 in ur.by_addr:
        saw_long = True
      if 0x162 in ur.by_addr:
        saw_adas = True
      # carOutput matches too (the integrator-freeze contract), and dev's 0.0 steeringAngleDeg on base
      self.assertEqual(lr.torque, ur.torque, f"frame {i}: carOutput.torque")
      self.assertEqual(lr.torque_output, ur.torque_output, f"frame {i}: carOutput.torqueOutputCan")
      self.assertEqual(ur.steering_angle, 0.0, f"frame {i}: base carOutput.steeringAngleDeg must stay dev's 0.0")
      self.assertEqual(lr.toi_dropout_warn, ur.toi_dropout_warn, f"frame {i}: toi_dropout_warn")

    self.assertTrue(saw_torque_frame and saw_wheel_touch and saw_long and saw_adas,
                    "the sequence must exercise 0x120, 0x321, 0x160 and 0x162")

  def test_brake_same_frame_difference(self):
    """Allowed difference 2, asserted exactly: with MADS set to drop lateral on the brake, the
    unified controller zeroes the 0x120 on the brake frame itself (the panda revokes lateral from
    the bus reading a few frames before carControl catches up); dev keeps its torque. Frames before
    the brake are identical; the 0x160/0x162 on the brake frame are identical too (both zero the
    long request on the brake). The 0x321 wheel-touch spoof follows the dropped lat_active in the
    unified controller - part of the same difference."""
    exp = ALTERNATIVE_EXPERIENCE.ENABLE_MADS | ALTERNATIVE_EXPERIENCE.MADS_DISENGAGE_LATERAL_ON_BRAKE
    frames = _frames()[:470]  # engage + ramps + latch + dropout, all before any brake
    brake_frames = [dict(f, brake=True) for f in frames[-5:]]
    all_frames = frames + brake_frames
    brake_at = len(frames)

    legacy_recs, unified_recs = _run_both(all_frames, alternative_experience=exp)

    for i in range(brake_at):
      self.assertEqual(legacy_recs[i].by_addr, unified_recs[i].by_addr, f"frame {i}: differs before the brake")

    for j, i in enumerate(range(brake_at, len(all_frames))):
      lr, ur = legacy_recs[i], unified_recs[i]
      l_torque, l_toi = _decode_0x120(lr.by_addr[0x120][0][1])
      u_torque, u_toi = _decode_0x120(ur.by_addr[0x120][0][1])
      self.assertEqual((u_torque, u_toi), (0, 0), f"brake frame {j}: unified must drop the torque request on the frame itself")
      self.assertNotEqual(l_torque, 0, f"brake frame {j}: dev kept its torque (the difference this test pins)")
      # the long frames agree: both zero the request on the brake
      self.assertEqual(lr.by_addr.get(0x160), ur.by_addr.get(0x160), f"brake frame {j}: 0x160")
      self.assertEqual(lr.by_addr.get(0x162), ur.by_addr.get(0x162), f"brake frame {j}: 0x162")


if __name__ == "__main__":
  unittest.main()

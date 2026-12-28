"""
The speed limit the truck's camera shows on the dash (0x370 ACM_tsrCmd), AdventurePilot issue #23.

The frames below were recorded on bus 1 on route 00000114--4a1c74abb7 (a 2026 drive in an R1S whose dash shows km/h).
"""
import math

from opendbc.can import CANParser
from opendbc.car import DT_CTRL
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.rivian.values import CAR, DBC
from opendbc.car import Bus
from opendbc.sunnypilot.car.rivian.speed_limit import CameraSpeedLimit, HOLD_MAX_DISTANCE, HOLD_DROP_STEER_DEG

TSR_ADDR = 0x370
TSR_40 = bytes.fromhex("ea03002800000000")     # dash showing 40
TSR_BLANK = bytes.fromhex("5d0d000000000000")  # dash blank
CLUSTER_ADDR = 1265
CLUSTER_KPH = bytes.fromhex("00230005e485")

KPH = CV.KPH_TO_MS
DBC_NAME = DBC[CAR.RIVIAN_R1][Bus.pt]


def _parser():
  return CANParser(DBC_NAME, [("ACM_tsrCmd", float('nan')), ("Cluster", float('nan'))], 1)


def _feed(parser, frames, t0=0):
  for i, (addr, dat) in enumerate(frames):
    parser.update([(t0 + i * 10_000_000, [(addr, dat, 1)])])


class TestRecordedFrames:
  def test_decodes_reading_and_units(self):
    p = _parser()
    _feed(p, [(CLUSTER_ADDR, CLUSTER_KPH), (TSR_ADDR, TSR_40)])
    assert p.vl["ACM_tsrCmd"]["ACM_tsrSpdDisClsMain"] == 40
    assert p.vl["ACM_tsrCmd"]["ACM_tsrStatus"] == 0
    assert p.vl["Cluster"]["Cluster_Unit"] == 0  # km/h
    assert p.can_valid

  def test_blank_frame(self):
    p = _parser()
    _feed(p, [(TSR_ADDR, TSR_BLANK)])
    assert p.vl["ACM_tsrCmd"]["ACM_tsrSpdDisClsMain"] == 0

  def test_missing_message_keeps_can_valid(self):
    # A truck that never sends 0x370 must not raise CAN errors: the message is registered with a NaN frequency.
    p = CANParser(DBC_NAME, [("ACM_tsrCmd", float('nan'))], 1)
    for i in range(200):
      p.update([(i * 10_000_000, [])])
    assert p.can_valid
    assert p.vl["ACM_tsrCmd"]["ACM_tsrSpdDisClsMain"] == 0

  def test_recorded_reading_to_speed_limit(self):
    p = _parser()
    _feed(p, [(CLUSTER_ADDR, CLUSTER_KPH), (TSR_ADDR, TSR_40)])
    sl = CameraSpeedLimit()
    conv = KPH if p.vl["Cluster"]["Cluster_Unit"] == 0 else CV.MPH_TO_MS
    tsr = p.vl["ACM_tsrCmd"]
    assert math.isclose(sl.update(tsr["ACM_tsrSpdDisClsMain"], tsr["ACM_tsrStatus"], conv, 11., False, 0.), 40 * KPH)


class TestCameraSpeedLimit:
  def setup_method(self):
    self.sl = CameraSpeedLimit()

  def step(self, raw, *, status=0, conv=KPH, v_ego=15., park=False, steer=0., n=1):
    for _ in range(n):
      out = self.sl.update(raw, status, conv, v_ego, park, steer)
    return out

  def test_no_reading_no_limit(self):
    assert self.step(0, n=100) == 0.

  def test_reading_in_dash_units(self):
    assert math.isclose(self.step(40, conv=KPH), 40 * KPH)
    assert math.isclose(self.step(25, conv=CV.MPH_TO_MS), 25 * CV.MPH_TO_MS)

  def test_holds_through_blank(self):
    self.step(40)
    # 30 s blank at 15 m/s is 450 m, inside the hold distance
    assert math.isclose(self.step(0, n=int(30 / DT_CTRL)), 40 * KPH)

  def test_new_reading_replaces_held(self):
    self.step(40)
    self.step(0, n=500)
    assert math.isclose(self.step(60), 60 * KPH)

  def test_drops_after_hold_distance(self):
    self.step(40)
    frames = int((HOLD_MAX_DISTANCE / 15.) / DT_CTRL)
    assert self.step(0, n=frames - 10) > 0.
    assert self.step(0, n=20) == 0.

  def test_drops_on_turn_while_held(self):
    self.step(40)
    self.step(0, n=10)
    assert self.step(0, steer=HOLD_DROP_STEER_DEG + 1) == 0.

  def test_turn_does_not_drop_a_live_reading(self):
    assert self.step(40, steer=HOLD_DROP_STEER_DEG + 30) > 0.

  def test_clears_on_unlimited_park_and_failure(self):
    self.step(40)
    assert self.step(253) == 0.
    self.step(40)
    assert self.step(0, park=True) == 0.
    self.step(40)
    assert self.step(40, status=1) == 0.

  def test_invalid_and_reserved_are_treated_as_blank(self):
    self.step(40)
    assert self.step(255) > 0.
    assert self.step(254) > 0.
    assert self.step(0, status=2) > 0.  # temporarily unavailable: hold

  def test_standstill_does_not_use_up_the_hold(self):
    self.step(40)
    assert self.step(0, v_ego=0., n=int(600 / DT_CTRL)) > 0.

#!/usr/bin/env python3
"""Unified-branch harness tests.

One build serves every Rivian harness: a truck with no 0x1310 (no xnor extreme angle box) runs
torque exactly as upcoming/dev does - never dashcam - and a truck with the box gets the angle
channel on top. Torque is the primary control type (xnor inversion) in both; the angle channel is
derived from curvature in ext_controller. Single panda, angle TX on bus 0 only.
"""
import math
import unittest
from types import SimpleNamespace
from unittest import mock

import numpy as np

from opendbc.can import CANPacker, CANParser
from opendbc.car import Bus, structs
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.rivian.carcontroller import CarController, LOW_SPEED_TORQUE_HYST_MS
from opendbc.car.rivian.carstate import CarState, TOI_FAULT_FRAMES
from opendbc.car.rivian.ext_controller import (ExternalController, EAC_RECOVER_FRAMES, MIN_TORQUE_FRAMES,
                                               TOI_MAX_ANGLE_FRAMES, TOI_BLIP_FRAMES, ANGLE_SAT_FRAMES)
from opendbc.car.rivian.ext_controller import TOI_CLEAR_LATCH_FRAMES, TOI_CLEAR_QUIET_FRAMES, TOI_CLEAR_RETRY_FRAMES
from opendbc.car.rivian.ext_controller import TOI_DROPOUT_FRAMES, TOI_DROPOUT_WARN_FRAMES, TOI_DROPOUT_WARN_HOLD_FRAMES, TOI_START_FRAMES
from opendbc.car.rivian.ext_controller import (TORQUE_PREARM_ABORT_LOCKOUT, TORQUE_PREARM_EXIT_FRAC, TORQUE_PREARM_MAX_FRAMES,
                                               TORQUE_PREARM_MIN_HOLD)
from opendbc.car.rivian.ext_controller import HANDS_OFF_EXIT_FRAMES, HANDOFF_MAX_ANGLE_DEG, PRESENCE_TORQUE_THRESHOLD, PANDA_STEP_MARGIN
from opendbc.car.lateral import get_max_angle_delta_vm
from opendbc.car.rivian.interface import CarInterface
from opendbc.car.rivian.torque_rt import TorqueRtLimiter, TORQUE_RT_MAX_DELTA, refused_torque_parser
from opendbc.car.rivian.values import CAR, DBC, CarControllerParams, RivianFlags, RivianSafetyFlags
from opendbc.safety import ALTERNATIVE_EXPERIENCE
from opendbc.sunnypilot.car.rivian.mads import MadsCarController
from opendbc.sunnypilot.car.rivian.carstate_ext import CarStateExt
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP

GearShifter = structs.CarState.GearShifter

ANGLE_TX_ADDRS = {0x110, 0x100}


def _fp(gen2=False, long_kit=False, xnor_box=False, dual_intercept=False):
  fp = {i: {} for i in range(8)}
  if not gen2:
    fp[0][0x321] = 7  # SCCM_WheelTouch
  if long_kit:
    fp[1][0x131a] = 8
  if xnor_box:
    fp[1][0x1310] = 8
  if dual_intercept:
    fp[4][0x390] = 7  # EPAS broadcasts visible via the ext intercept panda
  return fp


def _get_cp(**kwargs):
  return CarInterface.get_params(CAR.RIVIAN_R1, _fp(**kwargs), [], alpha_long=False, is_release=False, docs=False)


class TestHarnessDetection(unittest.TestCase):
  def test_no_angle_harness_is_torque(self):
    # the unification invariant: a truck with no 0x1310 is a valid torque config, never dashcam,
    # and keeps upcoming/dev's values exactly (no angle tuning leaks in)
    for cfg in (dict(), dict(long_kit=True), dict(gen2=True)):
      with self.subTest(cfg=cfg):
        cp = _get_cp(**cfg)
        self.assertFalse(cp.dashcamOnly)
        self.assertEqual(cp.steerControlType, structs.CarParams.SteerControlType.torque)
        self.assertFalse(cp.flags & RivianFlags.ANGLE_HARNESS)
        self.assertFalse(cp.safetyConfigs[0].safetyParam & RivianSafetyFlags.ANGLE_CONTROL)
        self.assertFalse(cp.steerAtStandstill)
        self.assertAlmostEqual(cp.lateralSmoothSeconds, 0.0, places=5)
        self.assertAlmostEqual(cp.lateralCrawlHoldSpeed, 0.0, places=5)
        self.assertAlmostEqual(cp.steerActuatorDelay, 0.15, places=5)
        self.assertAlmostEqual(cp.steerLimitTimer, 0.4, places=5)

  def test_xnor_box_unlocks_angle(self):
    for cfg in (dict(xnor_box=True), dict(gen2=True, xnor_box=True)):
      with self.subTest(cfg=cfg):
        cp = _get_cp(**cfg)
        self.assertFalse(cp.dashcamOnly)
        # torque stays the primary control type (xnor inversion)
        self.assertEqual(cp.steerControlType, structs.CarParams.SteerControlType.torque)
        self.assertTrue(cp.flags & RivianFlags.ANGLE_HARNESS)
        self.assertTrue(cp.safetyConfigs[0].safetyParam & RivianSafetyFlags.ANGLE_CONTROL)
        self.assertTrue(cp.steerAtStandstill)
        self.assertAlmostEqual(cp.lateralSmoothSeconds, 0.4, places=5)
        self.assertAlmostEqual(cp.lateralCrawlHoldSpeed, 3.0, places=5)
        self.assertAlmostEqual(cp.steerActuatorDelay, 0.1, places=5)
        self.assertAlmostEqual(cp.steerLimitTimer, 0.8, places=5)

  def test_angle_plus_long_safety_param(self):
    # the long flag is OR'd in independently of the angle helper, so angle+long gives param 5
    cp = CarInterface.get_params(CAR.RIVIAN_R1, _fp(xnor_box=True), [], alpha_long=True, is_release=False, docs=False)
    self.assertTrue(cp.flags & RivianFlags.ANGLE_HARNESS)
    self.assertTrue(cp.openpilotLongitudinalControl)
    self.assertEqual(cp.safetyConfigs[0].safetyParam,
                     RivianSafetyFlags.LONG_CONTROL.value | RivianSafetyFlags.ANGLE_CONTROL.value)

  def test_single_safety_config(self):
    cp = _get_cp(xnor_box=True)
    self.assertEqual(len(cp.safetyConfigs), 1)

  def test_gen2_detection(self):
    self.assertFalse(_get_cp().flags & RivianFlags.GEN2)
    self.assertTrue(_get_cp(gen2=True).flags & RivianFlags.GEN2)

  def test_long_kit_detection_sp(self):
    # Gen 1 is eligible for alpha long on any harness (upstream opendbc #3805); on Gen 2 only the kit makes it available
    for gen2 in (False, True):
      for long_kit in (False, True):
        with self.subTest(gen2=gen2, long_kit=long_kit):
          cp = _get_cp(gen2=gen2, long_kit=long_kit)
          cp_sp = CarInterface.get_params_sp(cp, CAR.RIVIAN_R1, _fp(gen2=gen2, long_kit=long_kit), [], alpha_long=False,
                                             is_release_sp=False, docs=False)
          self.assertEqual(bool(cp_sp.flags & RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE), long_kit)
          self.assertEqual(cp.alphaLongitudinalAvailable, long_kit or not gen2)
          self.assertFalse(cp.openpilotLongitudinalControl)  # alpha_long off: never on


def _mock_cs(cp, gen2=False, v_ego=10.0, eac_status=1):
  out = structs.CarState()
  out.gearShifter = GearShifter.drive
  out.vEgo = v_ego
  out.vEgoRaw = v_ego
  return SimpleNamespace(
    out=out,
    acm_lka_hba_cmd={"ACM_hbaSysState": 0, "ACM_hbaLamp": 0, "ACM_hbaOnOffState": 0, "ACM_slifOnOffState": 0},
    sccm_wheel_touch=None if gen2 else {"SCCM_WheelTouch_Counter": 0, "SCCM_WheelTouch_HandsOn": 0,
                                        "SCCM_WheelTouch_CapacitiveValue": 0, "SCCM_WheelTouch_Calibration": 100,
                                        "SCCM_WheelTouch_ResistiveValue": 0},
    vdm_adas_status=[],
    hands_on_level=1,
    eac_status=eac_status,
    eac_error_code=0,
  )


class TestCarControllerTxMatrix(unittest.TestCase):
  """The live stock ACM broadcasts 0x110/0x100 on torque configs; TXing our copies there
  is a counter/checksum collision. This pins exactly which configs emit them."""

  def _run_one_frame(self, cp, gen2=False, lat_active=True):
    cc = structs.CarControl()
    cc.latActive = lat_active
    cc.enabled = lat_active
    cc = cc.as_reader()
    cc_sp = structs.CarControlSP()
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    cs = _mock_cs(cp, gen2=gen2)
    _, can_sends = controller.update(cc, cc_sp, cs, 0)
    return [(msg[0], msg[2]) for msg in can_sends]

  def test_angle_tx_bus0_only(self):
    sent = self._run_one_frame(_get_cp(xnor_box=True))
    for addr in ANGLE_TX_ADDRS:
      self.assertIn((addr, 0), sent)
    # single-panda branch: no bus-4 mirroring
    self.assertFalse([m for m in sent if m[1] == 4], f"unexpected bus-4 TX: {sent}")
    self.assertIn((0x120, 0), sent)

  def test_angle_stream_continuous_while_inactive(self):
    # the harness relays cut the stock 0x110/0x100: our replacements must stream even
    # when openpilot is inactive (EacEnabled low, 0x100 mirroring stock cruise state)
    sent = self._run_one_frame(_get_cp(xnor_box=True), lat_active=False)
    for addr in ANGLE_TX_ADDRS:
      self.assertIn((addr, 0), sent)

  def test_gen2_frame_does_not_crash(self):
    # GEN2 has no SCCM_WheelTouch: carstate leaves it None; the frame must build anyway
    sent = self._run_one_frame(_get_cp(gen2=True, xnor_box=True), gen2=True)
    self.assertNotIn((0x321, 2), sent)  # and no wheel-touch spoof

  def test_gen1_wheel_touch_spoof(self):
    sent = self._run_one_frame(_get_cp(xnor_box=True))
    self.assertIn((0x321, 2), sent)

  def test_base_config_no_angle_tx(self):
    # a base harness (no xnor box) must NOT emit 0x110/0x100: the stock ACM still broadcasts
    # them and our copies would collide on counter/checksum
    sent = self._run_one_frame(_get_cp())
    for addr in ANGLE_TX_ADDRS:
      self.assertNotIn((addr, 0), sent)
    self.assertIn((0x120, 0), sent)  # torque LKA still goes out

  def test_reported_torque_is_applied_not_requested(self):
    # Regression for the angle-mode integrator "steering fight" (route 4440a486580ed7c6/...).
    # Rivian is steerControlType=torque, so controlsd sets
    #   steer_limited_by_safety = abs(CC.actuators.torque - CO.actuatorsOutput.torque) > 1e-2
    # and latcontrol_torque freezes the PID integrator on that flag. In angle mode the torque
    # channel is idle (apply_torque == 0) while the angle channel steers, so carOutput torque
    # MUST report the applied 0 -- reporting the request instead makes the flag false, unfreezes
    # the integrator against a discarded output, and it dumps near-full-scale torque on the first
    # handoff to torque mode. Rivian-only invariant, so the fix never touches shared controls code.
    cp = _get_cp(xnor_box=True)
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    cc = structs.CarControl()
    cc.latActive = True
    cc.enabled = True
    cc.actuators.torque = 1.0  # full-scale torque REQUEST that must not leak into the report
    cc = cc.as_reader()
    cc_sp = structs.CarControlSP()
    cc_sp.mads.available = True
    cs = _mock_cs(cp)  # eac_status=1 -> angle engages, torque channel idle
    new_actuators, _ = controller.update(cc, cc_sp, cs, 0)
    # nothing was applied on the torque channel...
    self.assertEqual(new_actuators.torqueOutputCan, 0)
    # ...so the reported torque must be the applied 0, never the 1.0 request
    self.assertEqual(new_actuators.torque, 0.0)

  def test_saturation_param_written(self):
    # bridge: erc.angle_saturated -> RivianAngleSaturated param (read by CarSpecificEventsSP).
    # Params() is None in the opendbc test env, so inject a fake and drive real saturation.
    cp = _get_cp(xnor_box=True)
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    writes = {"RivianEnableAngleSteering": True}  # master switch on, so the angle channel stays live

    class _FakeParams:
      def get_bool(self, k): return bool(writes.get(k, False))
      def put_bool(self, k, v): writes[k] = v
      def get(self, k, return_default=False): return "0"
      def put(self, k, v): writes[k] = v
    controller._params = _FakeParams()
    controller._angle_sat_last = None

    cc = structs.CarControl()
    cc.latActive = True
    cc.enabled = True
    cc.actuators.curvature = 0.05  # tight curve -> commanded angle exceeds the deliverable envelope
    cc = cc.as_reader()
    cc_sp = structs.CarControlSP()
    cc_sp.mads.available = True

    controller.update(cc, cc_sp, _mock_cs(cp, v_ego=15, eac_status=1), 0)  # engage on angle
    for _ in range(ANGLE_SAT_FRAMES + 5):
      controller.update(cc, cc_sp, _mock_cs(cp, v_ego=15, eac_status=2), 0)
    self.assertTrue(writes.get("RivianAngleSaturated"))


class TestBrakeDropsAngleSameFrame(unittest.TestCase):
  """With MADS set to disengage or pause lateral on the brake, the panda revokes lateral on the press it
  reads off the bus and rejects any 0x110 still asking for angle. carControl lags a few frames, and the
  rejected frames show up at the EPAS as a counter jump (EPAS_Angle_Control_Cntr_Err, latched until
  restart). The 0x110 sent on the brake frame itself must already have angle control off."""

  @staticmethod
  def _eac_enabled(can_sends):
    dat = next(m[1] for m in can_sends if m[0] == 0x110)
    return (dat[1] >> 4) & 1  # bit 12, the bit the panda reads as lka_active

  def _brake_frame(self, alternative_experience):
    cp = _get_cp(xnor_box=True)
    cp.alternativeExperience = alternative_experience
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    cc = structs.CarControl()
    cc.latActive = True  # carControl has not caught up with the brake yet
    cc.enabled = True
    cc = cc.as_reader()
    cc_sp = structs.CarControlSP()
    cc_sp.mads.available = True
    _, sends = controller.update(cc, cc_sp, _mock_cs(cp, eac_status=1), 0)  # engage on angle
    self.assertEqual(self._eac_enabled(sends), 1)
    cs = _mock_cs(cp, eac_status=2)
    cs.out.brakePressed = True
    _, sends = controller.update(cc, cc_sp, cs, 0)
    return self._eac_enabled(sends)

  def test_disengage_on_brake_drops_angle(self):
    exp = ALTERNATIVE_EXPERIENCE.ENABLE_MADS | ALTERNATIVE_EXPERIENCE.MADS_DISENGAGE_LATERAL_ON_BRAKE
    self.assertEqual(self._brake_frame(exp), 0)

  def test_pause_on_brake_drops_angle(self):
    exp = ALTERNATIVE_EXPERIENCE.ENABLE_MADS | ALTERNATIVE_EXPERIENCE.MADS_PAUSE_LATERAL_ON_BRAKE
    self.assertEqual(self._brake_frame(exp), 0)

  def test_remain_active_keeps_angle(self):
    # MADS "remain active": the panda keeps lateral through the brake, so must we
    self.assertEqual(self._brake_frame(ALTERNATIVE_EXPERIENCE.ENABLE_MADS), 1)


def _cs_frame(angle=0.0, rate=0.0, torque=0.0, pressed=False, v_ego=10.0, eac_status=1, hands_on_level=1, gen2=False):
  out = structs.CarState()
  out.gearShifter = GearShifter.drive
  out.vEgo = v_ego
  out.vEgoRaw = v_ego
  out.aEgo = 0.0
  out.steeringAngleDeg = angle
  out.steeringRateDeg = rate
  out.steeringTorque = torque
  out.steeringPressed = pressed
  return SimpleNamespace(
    out=out,
    sccm_wheel_touch=None if gen2 else {"SCCM_WheelTouch_Counter": 0, "SCCM_WheelTouch_HandsOn": 0,
                                        "SCCM_WheelTouch_CapacitiveValue": 0, "SCCM_WheelTouch_Calibration": 100,
                                        "SCCM_WheelTouch_ResistiveValue": 0},
    hands_on_level=hands_on_level,
    eac_status=eac_status,
    eac_error_code=0,
  )


def _actuators(curvature=0.0, torque=0.0):
  a = structs.CarControl.Actuators()
  a.curvature = curvature
  a.torque = torque
  return a


class TestExternalController(unittest.TestCase):
  def test_angle_command_uses_the_cars_wheelbase_and_limits_stay_on_the_safety_model(self):
    def cp_for(vin):
      cp = _get_cp(xnor_box=True)
      cp.carVin = vin
      CarInterface.get_params_sp(cp, CAR.RIVIAN_R1, _fp(xnor_box=True), [], False, False, False)
      return cp
    r1s, r1t = ExternalController(cp_for("7PDS" + "0" * 13)), ExternalController(cp_for("7FCT" + "0" * 13))
    for erc in (r1s, r1t):
      self.assertAlmostEqual(erc.VM_safety.l, 3.08, places=5)  # the panda-matched limits never see the VIN
    # an R1S asks for exactly the angle it always did
    for v in (5.0, 20.0, 35.0):
      self.assertEqual(r1s.VM.get_steer_from_curvature(0.01, v, 0.0), r1s.VM_safety.get_steer_from_curvature(0.01, v, 0.0))
    # an R1T asks for the longer car's angle, about 3.45 / 3.08 more at low speed
    ratio = r1t.VM.get_steer_from_curvature(0.01, 5.0, 0.0) / r1t.VM_safety.get_steer_from_curvature(0.01, 5.0, 0.0)
    self.assertAlmostEqual(ratio, 3.45 / 3.08, delta=0.01)

  def test_torque_only_pinning(self):
    # without angle hardware the controller collapses to plain torque: never hands off
    erc = ExternalController(_get_cp())
    for _ in range(200):
      erc.update(_cs_frame(), True, _actuators())
    self.assertTrue(erc.torque_active)
    self.assertFalse(erc.angle_active)

  def test_angle_engage_when_epas_ready(self):
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.update(_cs_frame(eac_status=1), True, _actuators())
    self.assertFalse(erc.torque_active)
    self.assertTrue(erc.angle_active)

  def test_force_torque_pins_torque(self):
    # driver forced full-time torque: even with the EPAS ready and actively steering on angle,
    # stay pinned to torque and never engage the angle channel (reuses the torque-only path)
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.force_torque = True
    for _ in range(MIN_TORQUE_FRAMES * 2):
      erc.update(_cs_frame(eac_status=2), True, _actuators())
    self.assertTrue(erc.torque_active)
    self.assertFalse(erc.angle_active)

  def test_force_torque_release_returns_to_angle(self):
    # clearing the toggle mid-drive returns to normal cooperative behavior: hands back to angle
    # once hands-off, EPAS ready and the wheel is settled
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.force_torque = True
    for _ in range(MIN_TORQUE_FRAMES):
      erc.update(_cs_frame(eac_status=2), True, _actuators())
    self.assertTrue(erc.torque_active)
    erc.force_torque = False
    handed_back = False
    for _ in range(MIN_TORQUE_FRAMES * 3):
      erc.update(_cs_frame(eac_status=1), True, _actuators())
      if not erc.torque_active:
        handed_back = True
        break
    self.assertTrue(handed_back)
    self.assertTrue(erc.angle_active)

  def test_low_speed_force_pins_torque(self):
    # "always torque below speed": low_speed_force pins torque even with the EPAS ready and actively
    # steering on angle (reuses the torque-only path, like force_torque)
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.low_speed_force = True
    for _ in range(MIN_TORQUE_FRAMES * 2):
      erc.update(_cs_frame(eac_status=2), True, _actuators())
    self.assertTrue(erc.torque_active)
    self.assertFalse(erc.angle_active)

  def test_low_speed_force_release_returns_to_angle(self):
    # rising above the speed clears low_speed_force and normal cooperative behavior resumes: hands
    # back to angle once hands-off, EPAS ready and the wheel is settled
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.low_speed_force = True
    for _ in range(MIN_TORQUE_FRAMES):
      erc.update(_cs_frame(eac_status=2), True, _actuators())
    self.assertTrue(erc.torque_active)
    erc.low_speed_force = False
    handed_back = False
    for _ in range(MIN_TORQUE_FRAMES * 3):
      erc.update(_cs_frame(eac_status=1), True, _actuators())
      if not erc.torque_active:
        handed_back = True
        break
    self.assertTrue(handed_back)
    self.assertTrue(erc.angle_active)

  def test_eac_dead_falls_back_to_torque(self):
    # EPAS never activates the EAC -> torque re-arms it after EAC_RECOVER_FRAMES
    erc = ExternalController(_get_cp(xnor_box=True))
    for _ in range(EAC_RECOVER_FRAMES + 1):
      erc.update(_cs_frame(eac_status=1), True, _actuators())  # ready but never active (2)
    self.assertTrue(erc.torque_active)

  def test_eac_active_stays_on_angle(self):
    erc = ExternalController(_get_cp(xnor_box=True))
    # real EPAS sequence: ready (1) at engage, then active (2) once EacEnabled is honored
    erc.update(_cs_frame(eac_status=1), True, _actuators())
    for _ in range(EAC_RECOVER_FRAMES * 4):
      erc.update(_cs_frame(eac_status=2), True, _actuators())
    self.assertFalse(erc.torque_active)
    self.assertTrue(erc.angle_active)

  def test_handoff_hysteresis(self):
    # driver touch enters torque; hand-back requires MIN_TORQUE_FRAMES + hands-off + settled
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.update(_cs_frame(eac_status=2), True, _actuators())
    # sustained torsion + pressed -> hands-on -> torque
    for _ in range(15):
      erc.update(_cs_frame(torque=6.0, pressed=True, eac_status=2), True, _actuators())
    self.assertTrue(erc.torque_active)
    # release: settled at 0 deg, gap 0 -> hand back only after MIN_TORQUE_FRAMES
    frames_to_handoff = 0
    for _ in range(MIN_TORQUE_FRAMES * 3):
      erc.update(_cs_frame(eac_status=1), True, _actuators())
      frames_to_handoff += 1
      if not erc.torque_active:
        break
    self.assertFalse(erc.torque_active)
    self.assertGreaterEqual(frames_to_handoff, MIN_TORQUE_FRAMES - 15)

  def test_toi_blip_pattern_and_freeze_resume(self):
    # sustained cooperative torque at high angle: ACM_lkaActToi blips low for
    # TOI_BLIP_FRAMES every ~TOI_MAX_ANGLE_FRAMES; torque_cmd drops to 0 during the blip
    # and resumes at the frozen pre-blip value (no ramp-from-0 sawtooth)
    erc = ExternalController(_get_cp(xnor_box=True))
    history = []
    for _ in range(TOI_MAX_ANGLE_FRAMES + TOI_BLIP_FRAMES + 10):
      erc.update(_cs_frame(angle=120.0, torque=6.0, pressed=True, eac_status=2), True, _actuators(torque=1.0))
      history.append((erc.toi_act_cmd, erc.torque_cmd))
    blip_idxs = [i for i, (toi, _) in enumerate(history) if not toi]
    self.assertEqual(len(blip_idxs), TOI_BLIP_FRAMES, f"expected exactly one {TOI_BLIP_FRAMES}-frame blip: {blip_idxs}")
    self.assertEqual(blip_idxs[1], blip_idxs[0] + 1)
    for i in blip_idxs:
      self.assertEqual(history[i][1], 0)  # torque cut during blip
    pre_blip = history[blip_idxs[0] - 1][1]
    post_blip = history[blip_idxs[-1] + 1][1]
    self.assertGreater(pre_blip, 0)
    # instant resume from the frozen value (may continue ramping) - a ramp-from-0
    # sawtooth would drop post_blip to ~DELTA_UP instead
    self.assertGreaterEqual(post_blip, pre_blip)

  def test_gen2_hands_on_no_crash(self):
    # xnor upstream dereferences sccm_wheel_touch unconditionally; GEN2 leaves it None
    erc = ExternalController(_get_cp(gen2=True, xnor_box=True))
    erc.update(_cs_frame(gen2=True, eac_status=1), True, _actuators())
    for _ in range(10):
      erc.update(_cs_frame(gen2=True, eac_status=2), True, _actuators())
    self.assertTrue(erc.angle_active)

  def test_angle_saturation_sets_flag(self):
    # a curve past the deliverable envelope while turning latches angle_saturated after the debounce
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.update(_cs_frame(v_ego=15, eac_status=1), True, _actuators(curvature=0.05))  # engage on angle
    flags = []
    for _ in range(ANGLE_SAT_FRAMES + 5):
      erc.update(_cs_frame(v_ego=15, eac_status=2), True, _actuators(curvature=0.05))
      flags.append(erc.angle_saturated)
    self.assertFalse(flags[0])         # debounce holds at first
    self.assertTrue(flags[-1])         # latches once saturation is sustained
    self.assertTrue(erc.angle_active)  # still on the angle channel, not handed to torque

  def test_no_saturation_in_envelope(self):
    # turning but reachable: never warns
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.update(_cs_frame(v_ego=15, eac_status=1), True, _actuators(curvature=0.008))
    for _ in range(ANGLE_SAT_FRAMES + 5):
      erc.update(_cs_frame(v_ego=15, eac_status=2), True, _actuators(curvature=0.008))
    self.assertFalse(erc.angle_saturated)

  def test_no_saturation_at_parking_speed(self):
    # steerAtStandstill keeps angle live at crawl; a big angle at 2 m/s is < 1 m/s^2 lateral accel,
    # so it must NOT warn (matches the stock turning gate)
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.update(_cs_frame(v_ego=2, eac_status=1), True, _actuators(curvature=0.2))
    for _ in range(ANGLE_SAT_FRAMES + 5):
      erc.update(_cs_frame(v_ego=2, eac_status=2), True, _actuators(curvature=0.2))
    self.assertFalse(erc.angle_saturated)

  def test_saturation_clears_back_in_envelope(self):
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.update(_cs_frame(v_ego=15, eac_status=1), True, _actuators(curvature=0.05))
    for _ in range(ANGLE_SAT_FRAMES + 5):
      erc.update(_cs_frame(v_ego=15, eac_status=2), True, _actuators(curvature=0.05))
    self.assertTrue(erc.angle_saturated)
    erc.update(_cs_frame(v_ego=15, eac_status=2), True, _actuators(curvature=0.001))
    self.assertFalse(erc.angle_saturated)  # one in-envelope frame resets the debounce


class TestLowSpeedTorqueLatch(unittest.TestCase):
  """CarController-level "always torque below speed" latch: single-sided hysteresis driven by
  vEgo - enter torque immediately below the set speed, release only once LOW_SPEED_TORQUE_HYST_MS
  (3 mph) above it, no dwell. Holds its last state inside the band from either direction."""

  T_MPH = 10.0
  HYST_MPH = LOW_SPEED_TORQUE_HYST_MS / CV.MPH_TO_MS

  def setUp(self):
    self.cp = _get_cp(xnor_box=True)

  def _make(self):
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, self.cp, structs.CarParamsSP())
    # the macOS venv has no openpilot Params, so the frame%50 threshold re-read is skipped and a
    # manually-set _angle_min_speed_ms survives; assert that assumption before relying on it.
    self.assertIsNone(controller._params)
    controller._angle_min_speed_ms = self.T_MPH * CV.MPH_TO_MS
    return controller

  def _step(self, controller, v_mph):
    cc = structs.CarControl()
    cc.latActive = True
    cc.enabled = True
    cc = cc.as_reader()
    cc_sp = structs.CarControlSP()
    cs = _mock_cs(self.cp)
    cs.out.vEgo = v_mph * CV.MPH_TO_MS
    controller.update(cc, cc_sp, cs, 0)
    # the latch state is mirrored onto the ExternalController every frame
    self.assertEqual(controller.erc.low_speed_force, controller._low_speed_torque)
    return controller._low_speed_torque

  def test_enters_torque_immediately_below_set_speed(self):
    controller = self._make()
    self.assertFalse(controller._low_speed_torque)  # starts released
    self.assertTrue(self._step(controller, self.T_MPH - 2.0))  # one frame below T -> latched

  def test_releases_only_above_band(self):
    controller = self._make()
    self._step(controller, self.T_MPH - 2.0)
    self.assertTrue(controller._low_speed_torque)
    # inside the band it holds torque; only clearly above T + hyst does it release
    self.assertTrue(self._step(controller, self.T_MPH + self.HYST_MPH - 0.5))
    self.assertFalse(self._step(controller, self.T_MPH + self.HYST_MPH + 2.0))

  def test_band_holds_torque_when_rising_from_below(self):
    controller = self._make()
    self._step(controller, self.T_MPH - 2.0)  # latched True
    self.assertTrue(self._step(controller, self.T_MPH + self.HYST_MPH / 2.0))  # in band -> holds True

  def test_band_holds_released_when_coming_from_above(self):
    controller = self._make()
    self.assertFalse(self._step(controller, self.T_MPH + self.HYST_MPH + 2.0))  # above -> released
    self.assertFalse(self._step(controller, self.T_MPH + self.HYST_MPH / 2.0))  # in band -> holds False

  def test_feature_off_forces_release(self):
    controller = self._make()
    self._step(controller, self.T_MPH - 2.0)
    self.assertTrue(controller._low_speed_torque)
    controller._angle_min_speed_ms = 0.0  # setting turned off mid-drive
    self.assertFalse(self._step(controller, self.T_MPH - 2.0))  # forced released despite low speed


class TestMakeBeforeBreakHandoff(unittest.TestCase):
  """The forced angle->torque handoff (low-speed threshold or the force-torque toggle).

  Torque ramps up underneath a still-active angle command and the angle servo is only released
  once torque can carry the curve. Four road tests exercised the 'reached', 'hold < MIN_HOLD' and
  'driver_took_over' exits; the stall -> abort-to-angle backstop is signed off here instead,
  because on road it is pre-empted by driver_took_over in 5-27 frames and is only reachable when a
  driver applies counter-torque that trips NEITHER hands-on detector (torsion below 4.0 AND no
  capacitive touch). These tests reproduce exactly that gap.
  """

  V_EGO = 10.0
  # STEER_MAX_LOOKUP interpolated at V_EGO, matching ext_controller's own steer_max
  STEER_MAX = round(float(np.interp(V_EGO, CarControllerParams.STEER_MAX_LOOKUP[0],
                                    CarControllerParams.STEER_MAX_LOOKUP[1])))
  # counter-torque that zeroes the allowed torque via the driver limiter while staying below the
  # 4.0 torsion threshold, so hands_on never latches: driver_max_torque <= 0 needs d <= -2.88
  STALL_DRIVER_TORQUE = -3.0

  def _erc(self):
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.low_speed_force = True
    return erc

  def _hold(self, hold_target):
    """actuators.torque that yields the requested hold_target"""
    return _actuators(torque=hold_target / self.STEER_MAX)

  def _run(self, erc, frames, hold_target=200, driver_torque=0.0, pressed=False,
           eac_status=2, hands_on_level=1, angle=10.0):
    """drive the controller and record the per-frame overlap state"""
    trace = []
    for _ in range(frames):
      erc.update(_cs_frame(angle=angle, torque=driver_torque, pressed=pressed, v_ego=self.V_EGO,
                           eac_status=eac_status, hands_on_level=hands_on_level),
                 True, self._hold(hold_target))
      trace.append(SimpleNamespace(prearm=erc.torque_prearm, torque_active=erc.torque_active,
                                   angle_active=erc.angle_active, torque=erc.apply_torque_last,
                                   toi=erc.toi_act_cmd, lockout=erc.prearm_abort_lockout))
    return trace

  def test_stalled_ramp_aborts_back_to_angle(self):
    # THE ABORT PATH. Driver counter-torque below the torsion threshold with no capacitive touch:
    # the driver limiter pins applied torque at 0, so the ramp never makes a new peak, and at the
    # frame cap the handoff must ABORT back to angle rather than release into an under-torqued wheel.
    erc = self._erc()
    trace = self._run(erc, TORQUE_PREARM_MAX_FRAMES, driver_torque=self.STALL_DRIVER_TORQUE, pressed=True)

    # hands_on must NOT have latched - that is what makes this the abort case and not driver_took_over
    self.assertFalse(erc.hands_on, "torsion/capacitive tripped; this is no longer the stall case")
    # the ramp really did stall
    self.assertTrue(all(f.torque == 0 for f in trace), "driver limiter did not pin the ramp at 0")
    # aborted, not released: back on angle, torque channel dropped, and the outcome recorded
    self.assertEqual(erc.prearm_last_outcome, "abort")
    self.assertFalse(erc.torque_active, "released into an under-torqued wheel instead of aborting")
    self.assertFalse(erc.torque_prearm)
    self.assertEqual(erc.prearm_abort_lockout, TORQUE_PREARM_ABORT_LOCKOUT)
    # and the angle servo held the wheel for every frame of the attempt, including the abort frame
    self.assertTrue(all(f.angle_active for f in trace), "wheel was left unsupported during the overlap")

  def test_abort_holds_angle_through_lockout_then_reattempts(self):
    # after aborting, stay on angle for the lockout before trying again; once the driver stops
    # fighting, the retry completes normally
    erc = self._erc()
    self._run(erc, TORQUE_PREARM_MAX_FRAMES, driver_torque=self.STALL_DRIVER_TORQUE, pressed=True)
    self.assertEqual(erc.prearm_last_outcome, "abort")

    # lockout: still fighting, must stay on angle and must not start a new overlap
    lockout = self._run(erc, TORQUE_PREARM_ABORT_LOCKOUT, driver_torque=self.STALL_DRIVER_TORQUE, pressed=True)
    self.assertTrue(all(f.angle_active and not f.torque_active for f in lockout))
    self.assertTrue(all(not f.prearm for f in lockout), "re-attempted the handoff inside the lockout")
    self.assertEqual(erc.prearm_abort_lockout, 0)

    # driver releases: the next attempt is a healthy ramp and completes
    retry = self._run(erc, TORQUE_PREARM_MAX_FRAMES)
    self.assertTrue(erc.torque_active, "never re-attempted the handoff after the lockout expired")
    self.assertEqual(erc.prearm_last_outcome, "reached")
    self.assertTrue(any(f.prearm for f in retry), "switched without a make-before-break overlap")

  def test_steering_pressed_alone_is_not_driver_took_over(self):
    # seg41 of route 00000004 sat in exactly this gap: steeringPressed true and real counter-torque,
    # but 3.3 Nm is below the 4.0 torsion threshold, so only the capacitive sensor could catch it.
    # With no capacitive touch the handoff must fall through to the stall/abort backstop, NOT switch.
    erc = self._erc()
    trace = self._run(erc, TORQUE_PREARM_MAX_FRAMES - 1, driver_torque=self.STALL_DRIVER_TORQUE, pressed=True)
    self.assertTrue(all(f.prearm for f in trace[1:]), "steeringPressed alone ended the overlap early")
    self.assertFalse(erc.torque_active)

  def test_healthy_ramp_reaches_before_the_frame_cap(self):
    # the design invariant the frame cap depends on: for every achievable hold_target, including the
    # sharpest possible low-speed curve, the relative 0.85 exit fires strictly before the backstop.
    # If this fails, the cap has been tuned into a curve-dependent limit (see the ext_controller note).
    for hold_target in (TORQUE_PREARM_MIN_HOLD, 60, 120, 250, self.STEER_MAX):
      with self.subTest(hold_target=hold_target):
        erc = self._erc()
        trace = self._run(erc, TORQUE_PREARM_MAX_FRAMES, hold_target=hold_target)
        overlap = [i for i, f in enumerate(trace) if f.prearm]
        self.assertEqual(erc.prearm_last_outcome, "reached")
        self.assertTrue(erc.torque_active)
        self.assertLess(erc.prearm_last_frames, TORQUE_PREARM_MAX_FRAMES,
                        "healthy ramp hit the absolute backstop instead of the fractional exit")
        # angle held for the whole overlap, and released the frame it ended
        self.assertTrue(all(trace[i].angle_active for i in overlap))
        self.assertFalse(trace[overlap[-1] + 1].angle_active)
        # torque carried at least the exit fraction of the curve before angle let go
        self.assertGreaterEqual(erc.prearm_last_peak, TORQUE_PREARM_EXIT_FRAC * hold_target)

  def test_overlap_ramp_is_panda_legal(self):
    # both channels are commanded at once during the overlap; the torque ramp underneath must still
    # be the ordinary +STEER_DELTA_UP/frame engagement ramp that the panda torque limits allow
    erc = self._erc()
    trace = self._run(erc, TORQUE_PREARM_MAX_FRAMES, hold_target=self.STEER_MAX)
    overlap = [f.torque for f in trace if f.prearm]
    self.assertGreater(len(overlap), 1)
    # trace samples after update(), so the first overlap frame already holds one step off zero
    self.assertLessEqual(abs(overlap[0]), CarControllerParams.STEER_DELTA_UP,
                         "torque channel warm-started instead of ramping from 0")
    steps = np.diff(np.abs(np.array(overlap)))
    self.assertLessEqual(steps.max(), CarControllerParams.STEER_DELTA_UP)

  def test_near_straight_switches_immediately(self):
    # nothing for the servo to hold: switch without an overlap
    erc = self._erc()
    trace = self._run(erc, 30, hold_target=TORQUE_PREARM_MIN_HOLD - 1)
    self.assertTrue(erc.torque_active)
    self.assertFalse(any(f.prearm for f in trace), "opened an overlap for a straight wheel")

  def test_epas_not_holding_switches_immediately(self):
    # EPAS is not actively steering, so there is no angle hold to preserve
    erc = self._erc()
    trace = self._run(erc, 30, eac_status=1)
    self.assertTrue(erc.torque_active)
    self.assertFalse(any(f.prearm for f in trace))

  def test_driver_took_over_switches_immediately(self):
    # hands_on (here via the EPAS hands-on level) + steeringPressed: the driver already has the
    # wheel, so hand the channel over at once rather than holding the servo against them
    erc = self._erc()
    trace = self._run(erc, 30, pressed=True, hands_on_level=2)
    self.assertTrue(erc.hands_on)
    self.assertTrue(erc.torque_active)
    self.assertFalse(any(f.prearm for f in trace))

  def test_lat_inactive_drops_both_channels(self):
    erc = self._erc()
    self._run(erc, 5)
    self.assertTrue(erc.torque_prearm or erc.torque_active)
    for _ in range(5):
      erc.update(_cs_frame(v_ego=self.V_EGO, eac_status=2), False, self._hold(200))
    self.assertFalse(erc.torque_active)
    self.assertFalse(erc.torque_prearm)
    self.assertFalse(erc.angle_active)
    self.assertEqual(erc.prearm_abort_lockout, 0)


def _curv_for_angle(erc, deg, v_ego):
  # inverse of the conversion in ExternalController.update(); linear in curvature at roll = 0
  per_unit = erc.VM.get_steer_from_curvature(1.0, v_ego, 0.0)
  return -math.radians(deg) / per_unit


def _enter_torque(erc, v_ego=2.0, angle=0.0, curvature=0.0):
  # driver grabs the wheel: sustained torsion above the 4.0 Nm hands-on threshold
  erc.update(_cs_frame(v_ego=v_ego, angle=angle, eac_status=2), True, _actuators(curvature=curvature))
  for _ in range(15):
    erc.update(_cs_frame(v_ego=v_ego, angle=angle, torque=6.0, pressed=True, eac_status=2), True, _actuators(curvature=curvature))
  assert erc.torque_active


class TestLiveVehicleModel(unittest.TestCase):
  def test_live_params_move_the_conversion_model_only(self):
    # the learned plant must reach the curvature -> angle conversion, and must NOT reach the model the
    # limiters use: those have to keep agreeing with panda's fixed safety model or a rejected 0x110
    # leaves a counter gap and the EPAS faults AngleControlCntr
    cp = _get_cp(xnor_box=True)
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    erc = controller.erc
    self.assertIsNot(erc.VM, erc.VM_safety)
    safety_before = (erc.VM_safety.sR, erc.VM_safety.cF, erc.VM_safety.cR)

    controller.update_live_params(0.0, 0.0, 1.4, 18.0)

    self.assertAlmostEqual(erc.VM.sR, 18.0)
    self.assertEqual((erc.VM_safety.sR, erc.VM_safety.cF, erc.VM_safety.cR), safety_before)
    self.assertNotEqual((erc.VM.cF, erc.VM.cR), (erc.VM_safety.cF, erc.VM_safety.cR))

  def test_live_params_are_clamped_like_controlsd(self):
    # paramsd can publish zero/garbage before it converges; match the max(_, 0.1) controlsd applies
    cp = _get_cp(xnor_box=True)
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    controller.update_live_params(0.0, 0.0, 0.0, 0.0)
    self.assertAlmostEqual(controller.erc.VM.sR, 0.1)

  def test_the_emitted_angle_stays_inside_pandas_step_limit(self):
    # This is the one that matters. Calling the limiter helpers with VM_safety by hand proves nothing,
    # because it never touches the model the controller itself reaches for. Drive real frames with the
    # learned plant pushed well away from the nominal spec, and check the angle actually emitted never
    # steps further in one frame than panda's fixed model allows. A limiter left on the learned model
    # gets a rejected 0x110, a counter gap, and an EPAS AngleControlCntr fault.
    v_ego = 10.0
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.VM.update_params(1.4, 30.0)
    limit = get_max_angle_delta_vm(v_ego, erc.VM_safety, CarControllerParams) * PANDA_STEP_MARGIN

    curv = _curv_for_angle(erc, 200.0, v_ego)  # hard demand, so the limiter is what binds
    # engage the angle channel: EPAS ready on the first lat_active frame, then EAC goes active
    erc.update(_cs_frame(v_ego=v_ego, eac_status=1), True, _actuators(curvature=curv))
    prev = erc.apply_angle_last
    worst = 0.0
    angle_frames = 0
    for _ in range(200):
      erc.update(_cs_frame(v_ego=v_ego, eac_status=2), True, _actuators(curvature=curv))
      angle_frames += erc.angle_active
      worst = max(worst, abs(erc.apply_angle_last - prev))
      prev = erc.apply_angle_last

    self.assertEqual(angle_frames, 200, "never got into angle mode, so this proves nothing")
    self.assertGreater(worst, 0.0, "the angle never moved, so this proves nothing")
    self.assertLessEqual(worst, limit + 1e-6)


class TestHandbackHysteresis(unittest.TestCase):
  def test_handback_waits_for_the_full_hands_off_dwell(self):
    # the capacitive sensor dropping is not enough on its own: a full second clear of hands-on and
    # of the light-touch presence latch is required before the angle servo takes the wheel back
    erc = ExternalController(_get_cp(xnor_box=True))
    _enter_torque(erc)
    frames = 0
    for _ in range(HANDS_OFF_EXIT_FRAMES * 3):
      erc.update(_cs_frame(v_ego=2.0, eac_status=1), True, _actuators())
      frames += 1
      if not erc.torque_active:
        break
    self.assertFalse(erc.torque_active)
    self.assertGreaterEqual(frames, HANDS_OFF_EXIT_FRAMES)

  def test_light_torsion_holds_torque_indefinitely(self):
    # hands sliding on the wheel: torsion well below the 4.0 Nm hands-on test, so hands_on is False,
    # but the presence latch keeps hands_off_frames pinned and we stay in cooperative torque
    erc = ExternalController(_get_cp(xnor_box=True))
    _enter_torque(erc)
    light = PRESENCE_TORQUE_THRESHOLD * 2.0
    for _ in range(HANDS_OFF_EXIT_FRAMES * 5):
      erc.update(_cs_frame(v_ego=2.0, torque=light, eac_status=1), True, _actuators())
    self.assertFalse(erc.hands_on)
    self.assertTrue(erc.torque_active)
    self.assertEqual(erc.hands_off_frames, 0)

  def test_no_handback_beyond_the_angle_cap(self):
    # at crawl speed the EPAS envelope is 500 deg, so it constrains nothing; the absolute cap is what
    # stops the servo grabbing the wheel back mid-corner
    v_ego = 2.0
    beyond = HANDOFF_MAX_ANGLE_DEG + 15.0
    erc = ExternalController(_get_cp(xnor_box=True))
    curv = _curv_for_angle(erc, beyond, v_ego)
    _enter_torque(erc, v_ego=v_ego, angle=beyond, curvature=curv)
    # Watch every frame, not just the last one. Checking torque_active only at the end passes even
    # with the cap removed, because the EAC fallback puts us back into torque a few frames after a
    # handback, so the end state looks identical either way.
    handed_back = False
    for _ in range(HANDS_OFF_EXIT_FRAMES * 3):
      erc.update(_cs_frame(v_ego=v_ego, angle=beyond, eac_status=1), True, _actuators(curvature=curv))
      handed_back = handed_back or not erc.torque_active
    # gap is zero and the dwell is long past: only the cap is holding us in torque
    self.assertGreaterEqual(erc.hands_off_frames, HANDS_OFF_EXIT_FRAMES)
    self.assertFalse(handed_back, "angle servo took the wheel back beyond the handback angle cap")
    # unwind inside the cap and the handback goes through
    within = HANDOFF_MAX_ANGLE_DEG - 10.0
    curv = _curv_for_angle(erc, within, v_ego)
    for _ in range(HANDS_OFF_EXIT_FRAMES):
      erc.update(_cs_frame(v_ego=v_ego, angle=within, eac_status=1), True, _actuators(curvature=curv))
      if not erc.torque_active:
        break
    self.assertFalse(erc.torque_active)


class TestMadsGearGate(unittest.TestCase):
  def test_lat_active_gated_to_drive(self):
    # angle at standstill must never actuate in reverse/park/neutral (reverse-parking shuffle)
    mads = MadsCarController()
    cc = structs.CarControl()
    cc.latActive = True
    cc_sp = structs.CarControlSP()
    cc_sp.mads.available = True
    for gear, expected in ((GearShifter.drive, True), (GearShifter.reverse, False),
                           (GearShifter.park, False), (GearShifter.neutral, False)):
      cs = SimpleNamespace(out=structs.CarState())
      cs.out.gearShifter = gear
      result = mads.mads_status_update(cc, cc_sp, cs)
      self.assertEqual(result.lat_active, expected, f"gear {gear}")
      # symState must accompany actToi from the first active frame (ToiFlt oscillation fix)
      self.assertEqual(result.lka_icon_states, expected, f"gear {gear}")


class TestStockAccCancelUnderOpenpilotLong(unittest.TestCase):
  """If openpilot drops out while the ACM is in ACC under openpilot long, the forwarded VDM_AdasSts must carry the
  driver cancel (UP_1) with 'available' for 5 frames, then 'unavailable'. Without it the ACM latches an ACC fault."""

  def _run(self, cancel_frames, extra_frames=0, stock_request=0):
    cp = _get_cp(xnor_box=True)
    cp.openpilotLongitudinalControl = True
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    cs = _mock_cs(cp)
    cs.vdm_adas_status = [dict(VDM_AdasStatus_Checksum=0, VDM_AdasStatus_Counter=0, VDM_AdasDecelLimit=0,
                               VDM_AdasDriverAccelPriorityStatus=0, VDM_AdasFaultStatus=0, VDM_AdasAccelLimit=0,
                               VDM_AdasDriverModeStatus=0, VDM_AdasUnkown1=0, VDM_AdasInterfaceStatus=0,
                               VDM_AdasVehicleHoldStatus=0, VDM_UserAdasRequest=stock_request)]
    parser = CANParser("rivian_primary_actuator", [("VDM_AdasSts", math.nan)], 2)
    seen = []
    for i in range(cancel_frames + extra_frames):
      cc = structs.CarControl()
      cc.cruiseControl.cancel = i < cancel_frames
      cs.vdm_adas_status[0]["VDM_AdasStatus_Counter"] = i % 15  # like the VDM; upstream CANParser drops repeated counters
      _, can_sends = controller.update(cc.as_reader(), structs.CarControlSP(), cs, i * 10_000_000)
      for addr, dat, bus in [(m[0], m[1], m[2]) for m in can_sends]:
        if addr == 0x162 and bus == 2:
          parser.update([((len(seen) + 1) * 10_000_000, [(addr, dat, bus)])])  # upstream CANParser needs increasing times
          seen.append((int(parser.vl["VDM_AdasSts"]["VDM_UserAdasRequest"]), int(parser.vl["VDM_AdasSts"]["VDM_AdasInterfaceStatus"])))
    return seen

  def test_cancel_sequence(self):
    seen = self._run(8)
    self.assertEqual(seen[:5], [(1, 1)] * 5)
    self.assertTrue(all(s[1] == 0 for s in seen[5:]), seen)
    self.assertEqual(len(seen), 8)

  def test_no_cancel_passes_stock_stream_unchanged(self):
    self.assertEqual(self._run(0, 6, stock_request=0), [(0, 0)] * 6)

  def test_sequence_restarts_after_cancel_clears(self):
    a = self._run(3, 3)
    self.assertEqual(a[:3], [(1, 1)] * 3)
    self.assertEqual(a[3:], [(0, 0)] * 3)



class TestTorqueLockoutVisibility(unittest.TestCase):
  """The EPAS torque-overlay fault used to be silent in torque mode, and a panda-refused torque frame was not
  reported to the controller (route 4440a486580ed7c6/00000112 seg 15-16)."""

  def _cs_and_parsers(self, xnor_box=True):
    # the SP extension reads openpilot params and MADS helpers; it is not under test and the openpilot package is
    # unavailable in the Mac test venv, so neutralise it
    for name in ("__init__", "update_ext"):
      patcher = mock.patch.object(CarStateExt, name, lambda *a, **k: None)
      patcher.start()
      self.addCleanup(patcher.stop)
    cp = _get_cp(xnor_box=xnor_box)
    cp_sp = structs.CarParamsSP()
    cs = CarState(cp, cp_sp)
    return cp, cs, CarState.get_can_parsers(cp, cp_sp)

  def _feed_epas(self, cp, parsers, frame, toi_flt, eac_status=1):
    packer = CANPacker(DBC[cp.carFingerprint][Bus.pt])
    system = packer.make_can_msg("EPAS_SystemStatus", 0, {"EPAS_SystemStatus_Counter": frame % 16, "H_CAN_EPSS_ToiFlt": toi_flt,
                                                          "EPAS_HandsOnLevel": 1})
    adas = packer.make_can_msg("EPAS_AdasStatus", 0, {"EPAS_AdasStatus_Counter": frame % 16, "EPAS_EacStatus": eac_status})
    parsers[Bus.pt].update([(frame * 10_000_000, [system, adas])])

  def test_toi_fault_reported_once_it_persists(self):
    cp, cs, parsers = self._cs_and_parsers()
    flags = []
    for frame in range(1, 60):
      self._feed_epas(cp, parsers, frame, toi_flt=1)
      ret, _ = cs.update(parsers)
      flags.append(ret.steerFaultTemporary)
    self.assertFalse(any(flags[:TOI_FAULT_FRAMES]), "a brief ToiFlt must not drop lateral")
    self.assertTrue(all(flags[TOI_FAULT_FRAMES + 2:]), "a persistent ToiFlt must be reported")

  def test_toi_fault_reported_once_it_persists_without_angle_harness(self):
    # torque-only trucks: same delay, so a latch the controller clears within a few frames does not flash the warning
    cp, cs, parsers = self._cs_and_parsers(xnor_box=False)
    for frame in range(1, 4):  # let the parser see a normal hands-on level first; that path also reports it
      self._feed_epas(cp, parsers, frame, toi_flt=0)
      cs.update(parsers)
    flags = []
    for frame in range(4, 63):
      self._feed_epas(cp, parsers, frame, toi_flt=1)
      ret, _ = cs.update(parsers)
      flags.append(ret.steerFaultTemporary)
    self.assertFalse(any(flags[:TOI_FAULT_FRAMES]), "a brief ToiFlt must not drop lateral")
    self.assertTrue(all(flags[TOI_FAULT_FRAMES + 2:]), "a persistent ToiFlt must be reported")

  def test_toi_fault_clears(self):
    cp, cs, parsers = self._cs_and_parsers()
    for frame in range(1, 50):
      self._feed_epas(cp, parsers, frame, toi_flt=1)
      cs.update(parsers)
    self._feed_epas(cp, parsers, 50, toi_flt=0)
    ret, _ = cs.update(parsers)
    self.assertFalse(ret.steerFaultTemporary)

  def test_toi_fault_ignored_while_angle_channel_steers(self):
    cp, cs, parsers = self._cs_and_parsers()
    for frame in range(1, 80):
      self._feed_epas(cp, parsers, frame, toi_flt=1, eac_status=2)
      ret, _ = cs.update(parsers)
      self.assertFalse(ret.steerFaultTemporary)

  def test_refused_torque_frame_is_reported_once(self):
    cp, cs, parsers = self._cs_and_parsers()
    self._feed_epas(cp, parsers, 1, toi_flt=0)
    cs.update(parsers)
    self.assertFalse(cs.torque_tx_refused)
    refused = (0x120, bytes(8), 192)  # a frame the panda refused comes back on bus 192
    echo = (0x120, bytes(8), 128)     # an accepted frame comes back on bus 128
    parsers[Bus.main].update([(20_000_000, [echo, refused])])
    self._feed_epas(cp, parsers, 2, toi_flt=0)
    cs.update(parsers)
    self.assertTrue(cs.torque_tx_refused)
    parsers[Bus.main].update([(30_000_000, [echo])])
    self._feed_epas(cp, parsers, 3, toi_flt=0)
    cs.update(parsers)
    self.assertFalse(cs.torque_tx_refused)
    self.assertTrue(parsers[Bus.main].can_valid, "a quiet bus 192 must not raise canError")

  def test_raw_toi_fault_exposed_for_the_controller(self):
    # the controller clears a latch from the raw bit, even where the alert ignores it (angle channel steering)
    cp, cs, parsers = self._cs_and_parsers()
    for frame in range(1, 6):
      self._feed_epas(cp, parsers, frame, toi_flt=1, eac_status=2)
      cs.update(parsers)
    self.assertTrue(cs.toi_fault)
    self._feed_epas(cp, parsers, 6, toi_flt=0)
    cs.update(parsers)
    self.assertFalse(cs.toi_fault)

  def test_controller_is_told_about_a_refusal(self):
    cp = _get_cp(xnor_box=True)
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    calls = []
    controller.erc.notify_torque_refused = lambda: calls.append(1)
    cs = _mock_cs(cp)
    cc = structs.CarControl().as_reader()
    controller.update(cc, structs.CarControlSP(), cs, 0)
    self.assertEqual(calls, [])
    cs.torque_tx_refused = True
    controller.update(cc, structs.CarControlSP(), cs, 10_000_000)
    self.assertEqual(calls, [1])


class TestToiFaultLatchClear(unittest.TestCase):
  """A latched EPAS ToiFlt never times out on its own (59 s and 75 s on route 2bba20cd6136cc27/0000007a--9d80d483b8)
  but clears ~20 ms after a frame with the TOI request low, so the controller releases the request to clear it."""

  def _run(self, erc, faults, refused=(), torque=0.5):
    out = []
    for i, fault in enumerate(faults):
      if i in refused:
        erc.notify_torque_refused()
      cs = _cs_frame()
      cs.toi_fault = fault
      erc.update(cs, True, _actuators(torque=torque))
      out.append((erc.toi_act_cmd, erc.torque_cmd))
    return out

  def _released(self, out):
    return [i for i, (toi, _) in enumerate(out) if not toi]

  def test_latched_fault_is_released_once_then_torque_resumes(self):
    erc = ExternalController(_get_cp())
    self._run(erc, [False] * 150)  # settle at a steady torque
    steady = erc.torque_cmd
    self.assertGreater(steady, 0)
    out = self._run(erc, [True] * TOI_CLEAR_LATCH_FRAMES + [False] * 20)  # the release clears it
    rel = self._released(out)
    self.assertEqual(rel, list(range(TOI_CLEAR_LATCH_FRAMES - 1, TOI_CLEAR_LATCH_FRAMES - 1 + TOI_BLIP_FRAMES)))
    for i in rel:
      self.assertEqual(out[i][1], 0, "torque is 0 while the request is released")
    self.assertEqual(out[rel[-1] + 1], (True, steady), "torque resumes at the frozen value")

  def test_brief_fault_is_not_released(self):
    erc = ExternalController(_get_cp())
    self._run(erc, [False] * 150)
    out = self._run(erc, [True] * (TOI_CLEAR_LATCH_FRAMES - 1) + [False] * 20)
    self.assertEqual(self._released(out), [])

  def test_persistent_fault_is_retried_every_half_second(self):
    erc = ExternalController(_get_cp())
    self._run(erc, [False] * 150)
    out = self._run(erc, [True] * 200)
    rel = self._released(out)
    starts = [i for i in rel if i - 1 not in rel]
    self.assertEqual(len(rel), len(starts) * TOI_BLIP_FRAMES)
    self.assertEqual(starts[0], TOI_CLEAR_LATCH_FRAMES - 1)
    self.assertEqual([b - a for a, b in zip(starts, starts[1:], strict=False)], [TOI_CLEAR_RETRY_FRAMES] * (len(starts) - 1))

  def test_no_release_while_the_panda_is_still_refusing(self):
    # a release does not stick while 0x120 frames are still being refused: the EPAS loses them and latches again
    erc = ExternalController(_get_cp())
    self._run(erc, [False] * 150)
    out = self._run(erc, [True] * 40, refused=range(20))
    rel = self._released(out)
    self.assertTrue(rel, "released once the refusals stop")
    self.assertEqual(rel[0], 19 + TOI_CLEAR_QUIET_FRAMES)

  def test_no_release_without_lateral(self):
    erc = ExternalController(_get_cp())
    for _ in range(20):
      cs = _cs_frame()
      cs.toi_fault = True
      erc.update(cs, False, _actuators(torque=0.5))
    self.assertEqual(erc.toi_clear_cooldown, 0)
    self.assertEqual(erc.toi_fault_frames, 0)


class TestToiDropoutRelease(unittest.TestCase):
  """The EPAS can stop taking torque with no ToiFlt (driver overpowering it, EPAS_HandsOnLevel 2) and then ignores torque
  until the request is released (231 s on route 2bba20cd6136cc27/000000ea--8e6d69adcc), so the controller releases it."""

  def _run(self, erc, active, eac_status=1, lat_active=True):
    out = []
    for a in active:
      cs = _cs_frame(eac_status=eac_status)
      cs.toi_fault = False
      cs.toi_active = a
      erc.update(cs, lat_active, _actuators(torque=0.5))
      out.append((erc.toi_act_cmd, erc.torque_cmd, erc.toi_dropout_warn))
    return out

  def _released(self, out):
    return [i for i, (toi, _, _) in enumerate(out) if not toi]

  def _settled(self):
    erc = ExternalController(_get_cp())
    self._run(erc, [True] * 150)
    self.assertGreater(erc.torque_cmd, 0)
    return erc

  def test_dropout_is_released_then_torque_resumes(self):
    erc = self._settled()
    steady = erc.torque_cmd
    out = self._run(erc, [False] * TOI_DROPOUT_FRAMES + [True] * 20)
    rel = self._released(out)
    self.assertEqual(rel, list(range(TOI_DROPOUT_FRAMES - 1, TOI_DROPOUT_FRAMES - 1 + TOI_BLIP_FRAMES)))
    for i in rel:
      self.assertEqual(out[i][1], 0, "torque is 0 while the request is released")
    self.assertEqual(out[rel[-1] + 1][:2], (True, steady), "torque resumes at the frozen value")
    self.assertFalse(any(w for _, _, w in out), "a dropout the release cleared must not warn")

  def test_brief_dropout_is_not_released(self):
    erc = self._settled()
    out = self._run(erc, [False] * (TOI_DROPOUT_FRAMES - 2) + [True] * 20)
    self.assertEqual(self._released(out), [])

  def test_slow_start_is_not_released(self):
    # the EPAS takes up to 1.1 s to start taking torque after a fresh request: releasing then would restart it
    erc = ExternalController(_get_cp())
    out = self._run(erc, [False] * 115 + [True] * 50)
    self.assertEqual(self._released(out), [])

  def test_epas_that_never_starts_is_released(self):
    erc = ExternalController(_get_cp())
    out = self._run(erc, [False] * (TOI_START_FRAMES + 5))
    self.assertEqual(self._released(out)[0], TOI_START_FRAMES)

  def test_persistent_dropout_is_retried_then_warned(self):
    erc = self._settled()
    out = self._run(erc, [False] * 200)
    rel = self._released(out)
    starts = [i for i in rel if i - 1 not in rel]
    self.assertEqual(starts[0], TOI_DROPOUT_FRAMES - 1)
    self.assertEqual([b - a for a, b in zip(starts, starts[1:], strict=False)], [TOI_CLEAR_RETRY_FRAMES] * (len(starts) - 1))
    warn = [i for i, (_, _, w) in enumerate(out) if w]
    # release frames hold the count, so the warning lands a frame per release frame after the nominal point
    first = warn[0]
    self.assertGreaterEqual(first, TOI_DROPOUT_FRAMES + TOI_DROPOUT_WARN_FRAMES - 1)
    self.assertLessEqual(first, TOI_DROPOUT_FRAMES + TOI_DROPOUT_WARN_FRAMES - 1 + 2 * TOI_BLIP_FRAMES)
    self.assertTrue(all(w for _, _, w in out[first:]))
    # and it clears as soon as the EPAS takes torque again
    out = self._run(erc, [True])
    self.assertFalse(out[0][2])

  def test_warning_holds_while_it_keeps_lateral_off(self):
    # the warning sets steerFaultTemporary and controlsd turns lateral off the next frame. That ended the torque stint
    # and cleared the warning, so lateral came straight back after 20 ms (route 4440a486580ed7c6/00000038 at 0:28.51)
    erc = self._settled()
    warn, lat_active = [], True
    for _ in range(TOI_DROPOUT_FRAMES + TOI_DROPOUT_WARN_FRAMES + TOI_DROPOUT_WARN_HOLD_FRAMES + 50):
      cs = _cs_frame()
      cs.toi_fault = False
      cs.toi_active = False
      erc.update(cs, lat_active, _actuators(torque=0.5))
      warn.append(erc.toi_dropout_warn)
      lat_active = not erc.toi_dropout_warn  # what controlsd does with steerFaultTemporary
    first = warn.index(True)
    self.assertEqual(warn[first:first + TOI_DROPOUT_WARN_HOLD_FRAMES], [True] * TOI_DROPOUT_WARN_HOLD_FRAMES)
    self.assertFalse(warn[first + TOI_DROPOUT_WARN_HOLD_FRAMES], "then it lets lateral retry with a fresh request")

  def test_held_warning_clears_once_the_epas_takes_torque(self):
    erc = self._settled()
    out = self._run(erc, [False] * 200)
    self.assertTrue(out[-1][2])
    out = self._run(erc, [False] * 20, lat_active=False)
    self.assertTrue(all(w for _, _, w in out), "held while lateral is off")
    out = self._run(erc, [True] * 3)
    self.assertFalse(out[0][2])

  def test_not_counted_while_the_angle_servo_steers(self):
    # angle harness: while the EAC servo steers, a low ToiActive is normal, not a dropout.
    # The eac_status suppression is angle-only - on a base truck the stock EPAS's EacStatus is
    # unvalidated and dropout counting must match dev exactly (see ext_controller._update_toi_dropout)
    erc = ExternalController(_get_cp(xnor_box=True))
    erc.torque_active = True  # the torque channel took over; the servo holds the wheel (EacStatus 2)
    out = self._run(erc, [False] * 200, eac_status=2)
    self.assertEqual(self._released(out), [])
    self.assertFalse(any(w for _, _, w in out))

  def test_base_harness_counts_dropout_regardless_of_eac_status(self):
    # the unification invariant: on a base truck dropout counting matches dev exactly, whatever
    # the stock EPAS reports in EPAS_EacStatus (unvalidated, the 0x390 rx-check risk in PLAN.md)
    erc = self._settled()  # base CP
    out = self._run(erc, [False] * (TOI_DROPOUT_FRAMES + 5), eac_status=2)
    self.assertTrue(self._released(out), "a base truck must release a dropout even with EacStatus 2 (dev's behaviour)")

  def test_not_counted_without_lateral(self):
    erc = ExternalController(_get_cp())
    out = self._run(erc, [False] * 200, lat_active=False)
    self.assertEqual(erc.toi_inactive_frames, 0)
    self.assertFalse(any(w for _, _, w in out))

  def test_carstate_reports_the_warning_and_exposes_toi_active(self):
    for xnor_box in (True, False):
      with self.subTest(xnor_box=xnor_box):
        for name in ("__init__", "update_ext"):
          patcher = mock.patch.object(CarStateExt, name, lambda *a, **k: None)
          patcher.start()
          self.addCleanup(patcher.stop)
        cp = _get_cp(xnor_box=xnor_box)
        cs = CarState(cp, structs.CarParamsSP())
        parsers = CarState.get_can_parsers(cp, structs.CarParamsSP())
        packer = CANPacker(DBC[cp.carFingerprint][Bus.pt])

        def feed(frame, toi_active):
          system = packer.make_can_msg("EPAS_SystemStatus", 0, {"EPAS_SystemStatus_Counter": frame % 16, "EPAS_HandsOnLevel": 1,
                                                                "H_CAN_EPSS_ToiActive": toi_active})
          adas = packer.make_can_msg("EPAS_AdasStatus", 0, {"EPAS_AdasStatus_Counter": frame % 16, "EPAS_EacStatus": 1})
          parsers[Bus.pt].update([(frame * 10_000_000, [system, adas])])
          return cs.update(parsers)[0]

        for frame in range(1, 4):
          ret = feed(frame, 1)
        self.assertTrue(cs.toi_active)
        self.assertFalse(ret.steerFaultTemporary)
        ret = feed(4, 0)
        self.assertFalse(cs.toi_active)
        self.assertFalse(ret.steerFaultTemporary, "the rack alone does not warn; the controller decides")
        cs.toi_dropout_warn = True
        self.assertTrue(feed(5, 0).steerFaultTemporary)
        cs.toi_dropout_warn = False
        self.assertFalse(feed(6, 1).steerFaultTemporary)

  def test_controller_hands_the_warning_to_carstate(self):
    cp = _get_cp(xnor_box=True)
    controller = CarController({Bus.pt: "rivian_primary_actuator"}, cp, structs.CarParamsSP())
    cs = _mock_cs(cp)
    cc = structs.CarControl().as_reader()
    controller.erc.toi_dropout_warn = False
    controller.update(cc, structs.CarControlSP(), cs, 0)
    self.assertFalse(cs.toi_dropout_warn)
    with mock.patch.object(ExternalController, "update", lambda self, *a: setattr(self, "toi_dropout_warn", True)):
      controller.update(cc, structs.CarControlSP(), cs, 10_000_000)
    self.assertTrue(cs.toi_dropout_warn)


# Ported verbatim from dev's tests/test_torque_lockout.py (deleted on dev-a with its cases moved
# here, but these two classes were never ported). They cover torque_rt.py and
# riviancan.refused_torque_parser, both unchanged between dev and the unified tree.
class TestTorqueRtLimiter(unittest.TestCase):
  """Keeps torque requests inside the panda's real-time check (route 4440a486580ed7c6/00000112 seg 15)."""

  def test_normal_ramp_is_untouched(self):
    # a full-rate ramp (3 per frame) moves 75 per 250 ms, well inside the margin
    lim = TorqueRtLimiter()
    torque = 0
    for _ in range(200):
      torque += 3
      self.assertEqual(lim.limit(torque), torque)
      lim.sent(torque)

  def test_ramp_is_held_after_a_blip_until_the_panda_refreshes(self):
    lim = TorqueRtLimiter()
    torque = 0
    for _ in range(60):
      torque += 3
      lim.sent(lim.limit(torque))
    pre_blip = torque
    lim.blip()
    lim.blip()
    held = []
    for _ in range(40):
      torque += 3
      out = lim.limit(torque)
      held.append(out)
      lim.sent(out)
    self.assertGreaterEqual(held[0], pre_blip, "resume must not drop below the pre-blip torque")
    # never more than the margin above anything the panda could be holding (a torque from ~28 frames before the blip)
    self.assertLessEqual(max(held[:26]), pre_blip - 3 * 27 + TORQUE_RT_MAX_DELTA)
    self.assertEqual(held[-1], torque, "once the panda has refreshed its reference the ramp is free again")

  def test_refusal_restarts_from_zero(self):
    lim = TorqueRtLimiter()
    for t in range(3, 300, 3):
      lim.sent(t)
    lim.refused()
    self.assertEqual(lim.limit(5000), TORQUE_RT_MAX_DELTA)
    self.assertEqual(lim.limit(-5000), -TORQUE_RT_MAX_DELTA)

  def test_negative_direction_mirrors(self):
    lim = TorqueRtLimiter()
    torque = 0
    for _ in range(60):
      torque -= 3
      lim.sent(lim.limit(torque))
    lim.blip()
    lim.blip()
    out = [lim.limit(torque - 3 * i) for i in range(1, 30)]
    self.assertGreaterEqual(min(out), torque - 3 * 28 - TORQUE_RT_MAX_DELTA - 3)


class TestRefusedParser(unittest.TestCase):
  def _parser(self):
    return refused_torque_parser(DBC[CAR.RIVIAN_R1][Bus.pt])

  def test_only_refused_frames_are_reported(self):
    p = self._parser()
    echo = (0x120, bytes(8), 128)     # an accepted frame comes back on bus 128
    refused = (0x120, bytes(8), 192)  # a refused frame comes back on bus 192
    p.update([(1_000_000_000, [echo])])
    self.assertEqual(p.vl_all["ACM_lkaHbaCmd"]["ACM_lkaStrToqReq"], [])
    p.update([(2_000_000_000, [echo, refused])])
    self.assertEqual(len(p.vl_all["ACM_lkaHbaCmd"]["ACM_lkaStrToqReq"]), 1)
    p.update([(3_000_000_000, [echo])])
    self.assertEqual(p.vl_all["ACM_lkaHbaCmd"]["ACM_lkaStrToqReq"], [])

  def test_quiet_bus_does_not_raise_can_errors(self):
    p = self._parser()
    p.update([(1_000_000_000, [])])
    p.update([(30_000_000_000, [(0x120, bytes([0, 5, 0, 0, 0, 0, 0, 0]), 192)])])  # odd counter, long gap
    self.assertTrue(p.can_valid)
    self.assertFalse(p.bus_timeout)


if __name__ == "__main__":
  unittest.main()


class TestAngleLimiterOrder(unittest.TestCase):
  # ext_controller keeps the lateral-accel clip BEFORE the rate limit (upstream lateral.py clips after). When the
  # envelope shrinks under a held angle, clipping last steps the command past the rate the panda allows; a refused
  # 0x110 leaves a counter gap that faults the EPAS. Fails with upstream's order.
  def test_shrinking_envelope_is_met_by_the_rate_limit(self):
    from opendbc.car.lateral import get_max_angle_delta_vm, get_max_angle_vm
    from opendbc.car.rivian.ext_controller import apply_steer_angle_limits_vm, get_safety_CP
    from opendbc.car.rivian.values import CarControllerParams as CCP
    from opendbc.car.vehicle_model import VehicleModel
    VM = VehicleModel(get_safety_CP())
    last = get_max_angle_vm(20.0, VM, CCP)  # held at the envelope edge at 20 m/s
    v_new = 24.0                             # the envelope then shrinks a lot in one step
    self.assertGreater(last - get_max_angle_vm(v_new, VM, CCP), get_max_angle_delta_vm(v_new, VM, CCP))
    out = apply_steer_angle_limits_vm(last, last, v_new, last, True, CCP, VM)
    step = min(get_max_angle_delta_vm(v_new, VM, CCP), CCP.ANGLE_LIMITS.MAX_ANGLE_RATE)
    self.assertLessEqual(abs(out - last), step + 1e-6)

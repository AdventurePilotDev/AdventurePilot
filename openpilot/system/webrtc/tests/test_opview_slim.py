import json

from openpilot.cereal import log
from openpilot.system.webrtc import opview_slim
from openpilot.system.webrtc.webrtcd import incoming_services


def _reader(service, build):
  ev = log.Event.new_message()
  build(ev.init(service))
  return getattr(ev.as_reader(), service)


class TestOpviewSlim:
  def test_keeps_only_listed_fields_and_rounds(self):
    def build(cs):
      cs.vEgo = 17.123456789
      cs.leftBlinker = True
      cs.gearShifter = "drive"
      cs.cruiseState.enabled = True
      cs.cruiseState.speed = 30.
      cs.yawRate = 0.1  # not read by opview
    out = opview_slim.slim("carState", _reader("carState", build))
    assert out["vEgo"] == 17.123
    assert out["leftBlinker"] is True
    assert out["gearShifter"] == "drive"
    assert out["cruiseState"] == {"enabled": True}
    assert "yawRate" not in out
    json.dumps(out)

  def test_union_keeps_the_active_member(self):
    def build(cs):
      cs.curvature = 0.001234567
      cs.lateralControlState.init("torqueState").saturated = True
    out = opview_slim.slim("controlsState", _reader("controlsState", build))
    assert out["lateralControlState"] == {"torqueState": {"saturated": True}}
    # curvature keeps six places: the angle-steering torque bar is drawn from it
    assert out["curvature"] == 0.001235

  def test_leads(self):
    def build(rs):
      rs.leadOne.present = True
      rs.leadOne.dRel = 30.4567
      rs.leadOne.radar = True
    out = opview_slim.slim("radarState", _reader("radarState", build))
    assert out["leadOne"]["present"] is True
    assert out["leadOne"]["dRel"] == 30.457
    assert out["leadOne"]["radar"] is True
    assert "aLeadTau" not in out["leadOne"]

  def test_list_of_structs(self):
    ev = log.Event.new_message()
    events = ev.init("onroadEvents", 1)
    events[0].overrideLongitudinal = True
    out = opview_slim.slim("onroadEvents", ev.as_reader().onroadEvents)
    assert out[0]["overrideLongitudinal"] is True

  def test_lane_centering_keeps_a_small_correction(self):
    def build(cc):
      lc = cc.laneCentering
      lc.active = True
      lc.correction = 0.000123456
      lc.offset = 0.123456
      lc.singleLine = True
      lc.lineSide = -1
      cc.init("params", 1)[0].key = "SomeParam"  # not read by opview
    out = opview_slim.slim("carControlSP", _reader("carControlSP", build))
    lc = out["laneCentering"]
    assert lc["correction"] == 0.000123
    assert lc["offset"] == 0.123
    assert lc["active"] is True and lc["singleLine"] is True and lc["lineSide"] == -1
    assert "params" not in out
    json.dumps(out)

  def test_speed_plan_carries_what_the_3x_shows(self):
    def build(plan):
      plan.modelSpeedOff = True
      plan.longitudinalPlanSource = "speedLimitAssist"
      plan.speedLimit.assist.active = True
      plan.speedLimit.assist.vTarget = 13.88889
      plan.smartCruiseControl.map.active = True
      plan.smartCruiseControl.curve.governorActive = True
      plan.vTarget = 20.  # not read by opview
    out = opview_slim.slim("longitudinalPlanSP", _reader("longitudinalPlanSP", build))
    assert out["modelSpeedOff"] is True
    assert out["longitudinalPlanSource"] == "speedLimitAssist"
    assert out["speedLimit"]["assist"]["active"] is True
    assert out["speedLimit"]["assist"]["vTarget"] == 13.889
    assert out["smartCruiseControl"]["map"] == {"enabled": False, "active": True}
    assert out["smartCruiseControl"]["curve"]["governorActive"] is True
    assert "vTarget" not in out
    json.dumps(out)

  def test_one_message_alerts_are_urgent(self):
    def plan(**alerts):
      def build(p):
        for name, on in alerts.items():
          setattr(p.e2eAlerts, name, on)
      return _reader("longitudinalPlanSP", build)
    assert opview_slim.urgent("longitudinalPlanSP", plan(greenLightAlert=True))
    assert opview_slim.urgent("longitudinalPlanSP", plan(leadDepartAlert=True))
    assert not opview_slim.urgent("longitudinalPlanSP", plan())
    assert not opview_slim.urgent("carState", _reader("carState", lambda cs: None))

  def test_new_services_are_trimmed(self):
    def torque(p):
      p.valid = True
      p.frictionCoefficientFiltered = 0.123456
      p.init("points", 1)[0] = [1., 2.]
    out = opview_slim.slim("lateralTorqueParameters", _reader("lateralTorqueParameters", torque))
    assert out == {"valid": True, "latAccelFactorFiltered": 0., "frictionCoefficientFiltered": 0.123}

    def blendful(m):
      m.blendfulTrust = 0.5
      m.modelCurvature = 0.1  # not read by opview
    out = opview_slim.slim("modelDataV2SP", _reader("modelDataV2SP", blendful))
    assert out["blendfulTrust"] == 0.5
    assert "modelCurvature" not in out

  def test_unlisted_service_is_sent_whole_with_rounded_floats(self):
    def build(gps):
      gps.latitude = 45.123456789
      gps.hasFix = True
    out = opview_slim.slim("gpsLocationExternal", _reader("gpsLocationExternal", build))
    assert out["latitude"] == 45.123
    assert out["hasFix"] is True

  def test_rates(self):
    assert opview_slim.min_gap_s("modelV2") is None
    assert opview_slim.min_gap_s("longitudinalPlan") > opview_slim.min_gap_s("carState")
    assert opview_slim.min_gap_s("someNewService") == 0.9 / opview_slim.OPVIEW_DEFAULT_RATE_HZ


def test_opview_takes_nothing_in():
  assert incoming_services(["testJoystick"], opview=True) == []
  assert incoming_services(["testJoystick"], opview=False) == ["testJoystick"]


def test_longitudinal_plan_explicitly_empty():
  for source in ('e2e', 'cruise'):
    def build(plan, source=source):
      plan.allowThrottle = False
      plan.longitudinalPlanSource = source
      plan.speeds = [25.] * 33
      plan.accels = [0.1] * 33
      plan.jerks = [0.] * 33
    message = _reader('longitudinalPlan', build)
    assert len(message.speeds) == 33
    assert message.allowThrottle is False
    assert opview_slim.slim('longitudinalPlan', message) == {}
    assert json.dumps(opview_slim.slim('longitudinalPlan', message)) == '{}'


def test_the_angle_sent_to_the_truck_is_kept():
  def build(co):
    co.actuatorsOutput.steeringAngleDeg = 4.5
    co.actuatorsOutput.gas = 0.2  # not read by opview
  out = opview_slim.slim("carOutput", _reader("carOutput", build))
  assert out["actuatorsOutput"]["steeringAngleDeg"] == 4.5
  assert "gas" not in out["actuatorsOutput"]


def test_extras_leave_the_position_out():
  def build(g):
    g.latitude, g.longitude, g.speed, g.altitude = 45.123456, -75.123456, 12.3456, 90.
  for service in ("gpsLocation", "gpsLocationExternal"):
    out = opview_slim.slim(service, _reader(service, build), extra=True)
    assert out["speed"] == 12.346 and out["altitude"] == 90.
    assert "latitude" not in out and "longitude" not in out


def test_extras_are_slowed():
  assert set(opview_slim.OPVIEW_EXTRA_FIELDS) == set(opview_slim.OPVIEW_EXTRA_RATES_HZ)
  for service in opview_slim.OPVIEW_EXTRA_FIELDS:
    assert opview_slim.min_gap_s(service, extra=True) >= 0.09


def test_face_and_road_tilt():
  def face(d):
    d.leftDriverData.faceOrientation = [0.1, 0.2, 0.3]
  out = opview_slim.slim("driverStateV2", _reader("driverStateV2", face), extra=True)
  assert out["leftDriverData"] == {"faceOrientation": [0.1, 0.2, 0.3]}

  def roll(v):
    v.roll = 0.01234
  assert opview_slim.slim("vehicleParameters", _reader("vehicleParameters", roll), extra=True) == {"roll": 0.01234}

"""An unrecognized (mock) car at startup must not delete or downgrade the driver's cruise settings.

card runs this cleanup on every start. One drive where the car did not answer the VIN queries comes up as
MOCK, with neither openpilot longitudinal nor ICBM, and used to delete ICBM, Custom ACC Speed Increments,
Smart Cruise Control Vision / Map and Curve Speed Control, and turn Speed Limit Assist down to Warning, for
every later drive in the real car.
"""
from opendbc.car import structs
from openpilot.sunnypilot.selfdrive.car import interfaces
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode as SpeedLimitMode

CRUISE_KEYS = ("IntelligentCruiseButtonManagement", "CustomAccIncrementsEnabled", "SmartCruiseControlVision",
               "SmartCruiseControlMap", "CurveSpeedControl")


class FakeParams:
  def __init__(self, **values):
    self.values = dict(values)

  def get_bool(self, key):
    return bool(self.values.get(key, False))

  def put_bool(self, key, value, block=False):
    self.values[key] = value

  def get(self, key, return_default=False):
    return self.values.get(key)

  def put(self, key, value, block=False):
    self.values[key] = value

  def remove(self, key):
    self.values.pop(key, None)


def _cleanup(brand, op_long=False):
  CP = structs.CarParams()
  CP.brand = brand
  CP.openpilotLongitudinalControl = op_long
  CP_SP = structs.CarParamsSP()
  CP_SP.pcmCruiseSpeed = True
  CP_SP.intelligentCruiseButtonManagementAvailable = False
  params = FakeParams(**dict.fromkeys(CRUISE_KEYS, True), SpeedLimitMode=SpeedLimitMode.assist)
  interfaces._cleanup_unsupported_params(CP, CP_SP, params)
  return params


def test_mock_car_keeps_cruise_settings():
  params = _cleanup("mock")
  for key in CRUISE_KEYS:
    assert params.get_bool(key), key
  assert params.get("SpeedLimitMode") == SpeedLimitMode.assist


def test_recognized_car_without_long_or_icbm_clears_them():
  params = _cleanup("toyota")
  for key in CRUISE_KEYS:
    assert not params.get_bool(key), key
  assert params.get("SpeedLimitMode") == SpeedLimitMode.warning


def test_recognized_car_with_long_keeps_cruise_settings():
  params = _cleanup("toyota", op_long=True)
  for key in CRUISE_KEYS[1:]:
    assert params.get_bool(key), key
  assert not params.get_bool("IntelligentCruiseButtonManagement")  # ICBM is for cars without openpilot longitudinal
  assert params.get("SpeedLimitMode") == SpeedLimitMode.assist

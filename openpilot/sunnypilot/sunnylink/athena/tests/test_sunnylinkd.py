"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.sunnypilot.sunnylink.athena import sunnylinkd
from openpilot.common.test import OpenpilotTestCase


class TestSunnylinkdMethods(OpenpilotTestCase):
  def setup_method(self):
    self.saved_params = []

    self.original_save = sunnylinkd.save_param_from_base64_encoded_string

    def mock_save_param(key, value, compression=False):
      self.saved_params.append((key, value, compression))

    sunnylinkd.save_param_from_base64_encoded_string = mock_save_param  # ty: ignore[invalid-assignment]

  def teardown_method(self):
    sunnylinkd.save_param_from_base64_encoded_string = self.original_save  # ty: ignore[invalid-assignment]

  def test_saveParams_blocked(self):
    blocked_params = {
      "GithubUsername": "attacker",
      "GithubSshKeys": "ssh-rsa attacker_key",
    }

    sunnylinkd.saveParams(blocked_params)

    assert len(self.saved_params) == 0

  def test_saveParams_allowed(self):
    allowed_params = {
      "SpeedLimitOffset": "5",
      "MyCustomParam": "123"
    }

    sunnylinkd.saveParams(allowed_params)

    # verify content
    assert len(self.saved_params) == 2
    keys_saved = [p[0] for p in self.saved_params]
    assert "SpeedLimitOffset" in keys_saved
    assert "MyCustomParam" in keys_saved

  def test_saveParams_mixed(self):
    mixed_params = {
      "GithubUsername": "attacker",
      "SpeedLimitOffset": "10"
    }

    sunnylinkd.saveParams(mixed_params)

    # should save allowed one
    assert len(self.saved_params) == 1
    assert self.saved_params[0][0] == "SpeedLimitOffset"
    assert self.saved_params[0][1] == "10"

  def test_saveParams_bumps_params_version(self):
    # ParamsVersion is an INT param; the Sunnylink page watches it to notice changes
    sunnylinkd.params.remove("ParamsVersion")
    sunnylinkd.saveParams({"SpeedLimitOffset": "5"})
    assert sunnylinkd.params.get("ParamsVersion") == 1
    sunnylinkd.saveParams({"SpeedLimitOffset": "6"})
    assert sunnylinkd.params.get("ParamsVersion") == 2

  def _set_onroad(self, onroad):
    sunnylinkd.params.put_bool("IsOffroad", not onroad, block=True)

  def test_saveParams_parked_only_refused_while_driving(self):
    self._set_onroad(True)
    sunnylinkd.saveParams({"Mads": "1", "SpeedLimitOffset": "5"})
    assert [p[0] for p in self.saved_params] == ["SpeedLimitOffset"]

  def test_saveParams_parked_only_allowed_while_parked(self):
    self._set_onroad(False)
    sunnylinkd.saveParams({"Mads": "1"})
    assert [p[0] for p in self.saved_params] == ["Mads"]

  def test_saveParams_no_version_bump_when_everything_was_refused(self):
    self._set_onroad(True)
    sunnylinkd.params.remove("ParamsVersion")
    sunnylinkd.saveParams({"Mads": "1"})
    assert sunnylinkd.params.get("ParamsVersion") is None

  def test_parked_only_list_comes_from_the_schema(self):
    # a sample from several pages, including a vehicle (brand) setting
    for key in ("Mads", "SPStopDistance", "RivianResumeEnabled", "CustomAccIncrementsEnabled"):
      assert key in sunnylinkd.OFFROAD_ONLY_PARAMS, key
    # changeable while driving when live torque override is on, so not parked-only
    assert "TorqueParamsOverrideLatAccelFactor" not in sunnylinkd.OFFROAD_ONLY_PARAMS

  def test_saveParams_refuses_local_and_bluetooth_params(self):
    sunnylinkd.saveParams({
      "SunnylinkLocalBleGrants": "e30=",
      "SunnylinkLocalConnectPhoneRequest": "e30=",
      "AthenadUploadQueue": "W10=",
      "BluetoothAllowed": "MQ==",
      "BluetoothEnabled": "MQ==",
      "SpeedLimitOffset": "5",
    })

    assert [p[0] for p in self.saved_params] == ["SpeedLimitOffset"]

  def test_local_params_are_hidden(self, mocker):
    params = mocker.patch.object(sunnylinkd, "Params").return_value
    params.all_keys.return_value = [b"SunnylinkEnabled", b"SunnylinkLocalBleGrants", b"SunnylinkLocalConnectPhoneWindow"]
    mocker.patch.object(sunnylinkd, "get_param_as_byte", return_value=b"1")

    assert sunnylinkd.getParamsAllKeys() == ["SunnylinkEnabled"]
    response = sunnylinkd.getParams(["SunnylinkEnabled", "SunnylinkLocalBleGrants", "SunnylinkLocalConnectPhoneWindow"])
    assert set(response) == {"SunnylinkEnabled", "params"}
    assert "SunnylinkLocal" not in response["params"]

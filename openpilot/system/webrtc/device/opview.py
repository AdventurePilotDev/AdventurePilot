"""opview streaming: lets the opview phone / head-unit app and the OP WebView web client watch a drive over the LAN.

Kept apart from upstream's webrtcd.py / device/messaging.py so syncs touch only a few hooks there.
"""
import asyncio
import json
import time
import traceback
from typing import Any

from opendbc.car.structs import car
from openpilot.cereal import messaging
from openpilot.common.params import Params, UnknownKeyName
from openpilot.common.swaglog import cloudlog
from openpilot.sunnypilot.jetlink_adapter import link_on
from openpilot.sunnypilot.models.model_name import DEFAULT_BIG_MODEL, DEFAULT_MODEL
from openpilot.system.webrtc import opview_slim
from openpilot.system.webrtc.device.messaging import CerealOutgoingMessageProxy

OPVIEW_PARAMS_INTERVAL_S = 1.
# data health is counted in Python only: calling channel.buffered_amount() from the send loop crashed
# webrtcd (route 000000e6). libdatachannel's send() returns False when it queued a message instead of
# sending it straight away, which is counted as "queued"
# outgoing data health in the saved logs: a summary this often, failures at most this often
OPVIEW_STATS_INTERVAL_S = 60.
OPVIEW_FAILURE_LOG_INTERVAL_S = 1.

# Browser pages may use this server (CORS) only from the sites listed here: today the OP WebView web client.
# A listed page can watch the stream and, like the app, can replace the current viewer's session. It cannot send
# anything into openpilot, because incoming_services drops every incoming service while opview is on. The opview
# app sends no Origin and is unaffected. Add a site here only when a web client really needs it.
CORS_ORIGINS = ("https://inertiaimpact.github.io",)

STOCK_RUNNER = 2  # ModelRunnerTypeCache: custom.ModelManagerSP.Runner.stock


def cors_origin_allowed(origin: str | None) -> bool:
  return origin in CORS_ORIGINS


def _xyz(v) -> dict[str, list[float]]:
  # metres, rounded to the millimetre: far shorter JSON than full float precision
  return {"x": [round(a, 3) for a in v.x], "y": [round(a, 3) for a in v.y], "z": [round(a, 3) for a in v.z]}


def opview_enabled(params: Params) -> bool:
  # a prebuilt whose params library predates this setting does not know the key: treat as off
  try:
    return params.get_bool("OpviewEnabled")
  except UnknownKeyName:
    return False


def incoming_services(requested: list[str], opview: bool) -> list[str]:
  # with opview on this server is open to the whole local network with no login, and the app only ever reads:
  # nothing a client sends may be published into openpilot
  return [] if opview else requested


def opview_model(m) -> dict[str, Any]:
  # only the modelV2 fields opview draws (path, lane lines, Blendful's center line, road edges, acceleration, confidence);
  # the full message is ~32 kB of JSON and most of webrtcd's work at 20 Hz
  return {
    "position": _xyz(m.position),
    "laneLines": [_xyz(line) for line in m.laneLines],
    # the big model (on a chestnut, or on a phone or Jetson over Jetlink) made this message, not the comma's own
    "big": m.big,
    "laneLineProbs": [round(p, 3) for p in m.laneLineProbs],
    "laneLineStds": [round(sd, 3) for sd in m.laneLineStds],
    "roadEdges": [_xyz(edge) for edge in m.roadEdges],
    "roadEdgeStds": [round(sd, 3) for sd in m.roadEdgeStds],
    "acceleration": {"x": [round(a, 3) for a in m.acceleration.x]},
    # for the confidence ball: how likely the model thinks a takeover is
    "meta": {"disengagePredictions": {
      "brakeDisengageProbs": [round(p, 3) for p in m.meta.disengagePredictions.brakeDisengageProbs],
      "steerOverrideProbs": [round(p, 3) for p in m.meta.disengagePredictions.steerOverrideProbs],
    }},
  }


class OpviewOutgoingMessageProxy(CerealOutgoingMessageProxy):
  """Upstream's JSON proxy, with each service rate-capped and slimmed to what the app reads, a periodic
  opviewParams message with the UI settings the app cannot otherwise see, and data-health logging."""

  def __init__(self, services: list[str], enabled: bool = True):
    self._extras = set(opview_slim.OPVIEW_EXTRA_FIELDS) - set(services)
    super().__init__([*services, *sorted(self._extras)], enabled, raw=False)
    self.params = Params()
    self._last_sent: dict[str, float] = {}
    self._last_params_sent = 0.
    self._car: tuple[str, int, bool] | None = None
    # data health, for the saved logs (swaglog): a frozen opview overlay can then be traced to the comma or not
    self._stats = {"sent": 0, "queued": 0, "closed": 0, "failures": 0, "bytes": 0}
    self._last_stats_log = time.monotonic()
    self._last_failure_log = 0.
    self._queued_in_row = 0  # a long run of queued sends means the channel is backed up
    self._max_queued_in_row = 0

  def _send(self, encoded_msg: bytes):
    for channel in self.channels:
      if not channel.is_open():
        self._stats["closed"] += 1
        continue
      if channel.send(encoded_msg):
        self._stats["sent"] += 1
        self._queued_in_row = 0
      else:
        self._stats["queued"] += 1
        self._queued_in_row += 1
        self._max_queued_in_row = max(self._max_queued_in_row, self._queued_in_row)
      self._stats["bytes"] += len(encoded_msg)

  def _log_stats(self, now: float):
    if now - self._last_stats_log < OPVIEW_STATS_INTERVAL_S:
      return
    cloudlog.event("webrtcd.opview.data_stats", **self._stats, max_queued_in_row=self._max_queued_in_row,
                   seconds=round(now - self._last_stats_log, 1))
    self._stats = dict.fromkeys(self._stats, 0)
    self._max_queued_in_row = 0
    self._last_stats_log = now

  def _log_failure(self):
    self._stats["failures"] += 1
    now = time.monotonic()
    if now - self._last_failure_log >= OPVIEW_FAILURE_LOG_INTERVAL_S:
      self._last_failure_log = now
      cloudlog.event("webrtcd.opview.send_failure", failures=self._stats["failures"],
                     exception=traceback.format_exc(limit=4), error=True)

  def _car_info(self) -> tuple[str, int, bool]:
    # carParams is only published every ~50 s, so use the copy the car interface saves at start-up
    if self._car is None:
      cp_bytes = self.params.get("CarParamsPersistent")
      if not cp_bytes:
        return "", 0, False
      cp = messaging.log_from_bytes(cp_bytes, car.CarParams)
      self._car = (cp.brand, cp.flags, cp.openpilotLongitudinalControl)
    return self._car

  def _param_bool(self, key: str) -> bool:
    # not every branch has every setting; an unknown one counts as off
    try:
      return self.params.get_bool(key)
    except UnknownKeyName:
      return False

  def _param_int(self, key: str) -> int:
    try:
      return int(self.params.get(key, return_default=True) or 0)
    except (UnknownKeyName, TypeError, ValueError):
      return 0

  def _param_float(self, key: str) -> float | None:
    try:
      return float(self.params.get(key, return_default=True))
    except (UnknownKeyName, TypeError, ValueError):
      return None

  def _picked_model(self, key: str) -> str | None:
    """the driving model picked in the settings; None for the default, which is all the stock model runner can run"""
    if self._param_int("ModelRunnerTypeCache") == STOCK_RUNNER:
      return None
    try:
      bundle = self.params.get(key)
    except UnknownKeyName:
      return None
    return (bundle.get("displayName") or None) if isinstance(bundle, dict) else None

  def _model_names(self) -> tuple[str, str | None]:
    """(the comma's own model, the big model); modelV2.big says which of them is driving"""
    small = self._picked_model("ModelManager_ActiveBundle") or f"{DEFAULT_MODEL} (Default)"
    big = self._picked_model("ModelManager_ActiveBundleChestnut")
    if big is None and not link_on():  # with nothing picked, Jetlink chooses the model itself and does not say which
      big = f"{DEFAULT_BIG_MODEL} (Default)"
    return small, big

  def _opview_params(self) -> dict[str, Any]:
    small_model, big_model = self._model_names()
    brand, flags, openpilot_long = self._car_info()
    # friction and lateral acceleration factor set by hand; the 3X's developer figures show these instead of the learned ones
    torque_override = all(self._param_bool(k) for k in ("EnforceTorqueControl", "CustomTorqueParams", "TorqueParamsOverrideEnabled"))
    return {
      "CarBrand": brand,
      "CarFlags": flags,
      "ModelName": small_model,
      "BigModelName": big_model,
      # the comma's screen shows the wide camera at low speed when openpilot controls the speed; opview follows it
      "OpenpilotLongitudinalControl": openpilot_long,
      "IsMetric": self._param_bool("IsMetric"),
      "SpeedLimitMode": self._param_int("SpeedLimitMode"),
      "SpeedLimitAssistPaused": self._param_bool("SpeedLimitAssistPaused"),
      "RoadNameToggle": self._param_bool("RoadNameToggle"),
      "RivianForceTorqueSteer": self._param_bool("RivianForceTorqueSteer"),
      "TrueVEgoUI": self._param_bool("TrueVEgoUI"),
      "SPLiveSpeedCorrectionEnabled": self._param_bool("SPLiveSpeedCorrectionEnabled"),
      "SPCruiseSpeedOffset": self._param_int("SPCruiseSpeedOffset"),
      "ShowTurnSignals": self._param_bool("ShowTurnSignals"),
      "BlindSpot": self._param_bool("BlindSpot"),
      "LaneCenteringEnabled": self._param_bool("LaneCenteringEnabled"),
      "StandstillTimer": self._param_bool("StandstillTimer"),
      # what the 3X's screen is set to draw
      "HideVEgoUI": self._param_bool("HideVEgoUI"),
      "DevUIInfo": self._param_int("DevUIInfo"),
      "ChevronInfo": self._param_int("ChevronInfo"),
      "RocketFuel": self._param_bool("RocketFuel"),
      "RainbowMode": self._param_bool("RainbowMode"),
      "GpsBadgeEnabled": self._param_bool("GpsBadgeEnabled"),
      "GpsBadgeSpeedAccMax": self._param_int("GpsBadgeSpeedAccMax"),
      "GpsBadgeMatchTol": self._param_int("GpsBadgeMatchTol"),
      "GpsBadgeDebounce": self._param_int("GpsBadgeDebounce"),
      "GpsBadgeGpsHold": self._param_int("GpsBadgeGpsHold"),
      "TorqueOverrideFriction": self._param_float("TorqueParamsOverrideFriction") if torque_override else None,
      "TorqueOverrideLatAccelFactor": self._param_float("TorqueParamsOverrideLatAccelFactor") if torque_override else None,
    }

  def update(self):
    # this is blocking in async context...
    self.sm.update(0)
    now = time.monotonic()
    for service, updated in self.sm.updated.items():
      if not updated:
        continue
      # each service at its own rate, cut down to the fields the app reads (opview_slim.py)
      extra = service in self._extras
      gap = opview_slim.min_gap_s(service, extra)
      if gap is not None:
        if now - self._last_sent.get(service, 0.) < gap and not opview_slim.urgent(service, self.sm[service]):
          continue
        self._last_sent[service] = now
      msg_dict = opview_model(self.sm[service]) if service == "modelV2" else opview_slim.slim(service, self.sm[service], extra)
      mono_time, valid = self.sm.logMonoTime[service], self.sm.valid[service]
      outgoing_msg = {"type": service, "logMonoTime": mono_time, "valid": valid, "data": msg_dict}
      self._send(json.dumps(outgoing_msg).encode())

    if now - self._last_params_sent >= OPVIEW_PARAMS_INTERVAL_S:
      self._last_params_sent = now
      self._send(json.dumps({"type": "opviewParams", "logMonoTime": time.monotonic_ns(), "valid": True,
                             "data": self._opview_params()}).encode())
    self._log_stats(now)

  async def run(self):
    while True:
      if not self._enabled:
        await asyncio.sleep(0.01)
        continue
      try:
        self.update()
      except Exception:
        self.logger.exception("Cereal outgoing proxy failure")
        self._log_failure()
      await asyncio.sleep(0.01)


def avoid_keyframe_request_deadlock():
  # libdatachannel-py does not release the GIL in send(). teleoprtc's PliHandler calls back into
  # Python (track.request_keyframe) from a libdatachannel worker while it holds the DTLS lock, so a
  # keyframe request arriving while our loop is inside send() deadlocks webrtcd for good (seen on
  # weak wifi, where viewers send many requests). The stream encoder already sends a keyframe every
  # 5 frames, so for opview swap the handler for a plain pass-through that never enters Python.
  import teleoprtc.stream
  from libdatachannel import MediaHandler
  teleoprtc.stream.PliHandler = lambda _request_keyframe: MediaHandler()

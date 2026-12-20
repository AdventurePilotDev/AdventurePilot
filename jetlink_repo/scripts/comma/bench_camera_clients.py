"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

What a fork's adapter adds for jetlink's early warp (interface.ModelSide's
camera_clients), put onto an adapter that has none: for benching a jetlink
newer than the fork checkout. jetlink_bench.py --camera-clients runs this in
modeld's process before modeld, with ADAPTER naming the adapter module.

A fork's own is these lines as a method of its adapter class.
"""
import importlib
import time


def camera_clients(self):
  """VisionIPC clients of jetlink's own for the cameras the model reads,
  (main, extra) as modeld pairs them, connected and conflating."""
  from msgq.visionipc import VisionIpcClient
  from openpilot.cereal.visionipc import VisionStreamType
  available = VisionIpcClient.available_streams('camerad', False)
  if not available:
    return None
  kinds = [VisionStreamType.VISION_STREAM_WIDE_ROAD]
  if VisionStreamType.VISION_STREAM_NARROW_ROAD in available:
    kinds.insert(0, VisionStreamType.VISION_STREAM_NARROW_ROAD)
  clients = [VisionIpcClient('camerad', kind, True) for kind in kinds]
  end = time.monotonic() + 5.0
  for client in clients:
    while not client.connect(False):
      if time.monotonic() > end:
        return None
      time.sleep(0.05)
  return clients[0], clients[-1]


adapter_class = importlib.import_module(globals().get('ADAPTER', 'openpilot.sunnypilot.jetlink_adapter'))._adapter_class()
if not hasattr(adapter_class, 'camera_clients'):
  adapter_class.camera_clients = camera_clients

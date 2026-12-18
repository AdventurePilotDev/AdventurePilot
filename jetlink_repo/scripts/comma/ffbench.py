#!/usr/bin/env python3
"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

Full camera frames to the server, timed against the sensor's start of frame.

The comma four's ISP writes a frame into its VisionIPC buffer row by row over
the sensor's 32 ms readout, and camerad publishes it ~2.5 ms after the last
row. The next frame's buffer and its start of frame are both predictable
(camerad cycles the buffers in order; the sensor free-runs at 20 Hz), so the
rows can go to the server while the readout is still running.

  mono    once camerad has published both road frames: all of both, then INFER
  stream  bands of rows as the ISP writes them, INFER once both are published
  spec    the same bands, INFER as soon as the last rows are in (before camerad
          has published), then the publish is checked against what was sent

Runs camerad in an isolated prefix and borrows the gadget from jetlinkd, as
modeld does. Parked only. The model is a stand-in whose frame input is the two
camera buffers as they are (scratch make_nv12.py).

  ffbench.py --mode stream --spec nv12_c4.json --onnx nv12_c4.onnx --seconds 30 --output DIR
"""
from __future__ import annotations

import argparse
import ctypes
import fcntl
import json
import logging
import os
import signal
import subprocess
import sys
import time
from pathlib import Path

import numpy as np

BOOT = time.CLOCK_BOOTTIME
# when the ISP has written row r, after the start of frame: measured on the
# comma four (OS04C10, 1344x760 out), within 0.2 ms over 217 frames
ROW0_NS = 1_010_000
LINE_NS = 42_295
PERIOD_NS = 50_000_000


def now() -> int:
  return time.clock_gettime_ns(BOOT)


def runq_wait_ns() -> int:
  """How long this thread has been runnable and not running, in all: the
  kernel's count (schedstat). A stall that shows here was another thread on
  the core, not the link or the kernel's work for us."""
  try:
    with open('/proc/thread-self/schedstat') as f:
      return int(f.read().split()[1])
  except (OSError, ValueError, IndexError):
    return 0


def sleep_until(t: int, spin: int = 0) -> None:
  """Sleep to `t`, the last `spin` ns of it awake: an idle big core takes
  0.6 to 1.1 ms to come back from its deeper idle states (cpuidle C1, C2), so
  a sleep that must end on time ends early and spins."""
  left = t - spin - now()
  if left > 0:
    time.sleep(left / 1e9)
  while now() < t:
    pass


# --- the CPU's view of camera memory -----------------------------------------
# VisionIPC buffers are cached ION memory the ISP writes behind the cache, so
# a CPU read can see what the cache held from the buffer's last use. msm ion's
# invalidate drops those lines for a range.

def _iowr(magic: str, nr: int, size: int) -> int:
  return (3 << 30) | (size << 16) | (ord(magic) << 8) | nr


class _FlushData(ctypes.Structure):
  _fields_ = [('handle', ctypes.c_int), ('fd', ctypes.c_int), ('vaddr', ctypes.c_void_p),
              ('offset', ctypes.c_uint), ('length', ctypes.c_uint)]


class _CustomData(ctypes.Structure):
  _fields_ = [('cmd', ctypes.c_uint), ('arg', ctypes.c_ulong)]


ION_IOC_CUSTOM = _iowr('I', 6, ctypes.sizeof(_CustomData))
ION_IOC_INV_CACHES = _iowr('M', 1, ctypes.sizeof(_FlushData))


class Ion:
  def __init__(self):
    self.fd = os.open('/dev/ion', os.O_RDWR)
    self._flush = _FlushData()
    self._custom = _CustomData(ION_IOC_INV_CACHES, ctypes.addressof(self._flush))

  def invalidate(self, buf_fd: int, vaddr: int, offset: int, length: int) -> None:
    f = self._flush
    f.handle, f.fd, f.vaddr, f.offset, f.length = 0, buf_fd, vaddr, offset, length
    fcntl.ioctl(self.fd, ION_IOC_CUSTOM, self._custom)


class Cam:
  """One road camera's VisionIPC stream: its buffers by index, and the last frame."""

  def __init__(self, name: str, stream: int):
    from msgq.visionipc import VisionIpcClient
    self.name = name
    self.client = VisionIpcClient('camerad', stream, True)
    self.views: dict[int, np.ndarray] = {}
    self.fds: dict[int, int] = {}
    self.addr: dict[int, int] = {}
    self.idx = self.sof = self.fid = self.t_recv = -1
    self.sofs: list[int] = []

  def connect(self, timeout: float = 20.0) -> None:
    end = time.monotonic() + timeout
    while not self.client.connect(False):
      if time.monotonic() > end:
        raise SystemExit(f'no camerad {self.name} stream')
      time.sleep(0.1)

  def recv(self, timeout_ms: int = 200) -> bool:
    buf = self.client.recv(timeout_ms)
    if buf is None:
      return False
    self.t_recv = now()
    i = buf.idx
    if i not in self.views:
      self.views[i] = np.frombuffer(buf.data, np.uint8)
      self.fds[i] = buf.fd
      self.addr[i] = self.views[i].ctypes.data
    self.idx, self.sof, self.fid = i, self.client.timestamp_sof, self.client.frame_id
    self.sofs.append(self.sof)
    del self.sofs[:-40]
    return True

  @property
  def period(self) -> int:
    if len(self.sofs) < 8:
      return PERIOD_NS
    return int(np.median(np.diff(self.sofs)))


def bands_for(height: int, count: int, last_rows: int) -> list[tuple[int, int]]:
  """Row ranges, top to bottom: `count` - 1 near-equal bands, then the last
  `last_rows` rows alone, which is all that is left to send once the readout
  ends. Even boundaries: a UV row covers two Y rows."""
  body = height - last_rows
  edges = [int(round(body * i / (count - 1) / 2)) * 2 for i in range(count)] if count > 1 else [0]
  edges = sorted(set(edges)) + [height]
  return [(a, b) for a, b in zip(edges[:-1], edges[1:], strict=True) if b > a]


def main() -> int:
  p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  p.add_argument('--mode', choices=['mono', 'stream', 'spec', 'ahead'], required=True,
                 help="ahead: the library's AheadFrame, as a frame loop would use it (this loop takes frames as camerad "
                      "publishes them, its thread streams the next one's bands); the others are this bench's own loops")
  p.add_argument('--load', action='store_true',
                 help='run recording beside it (loggerd, encoderd, driver monitoring), as a drive does, and no second modeld')
  p.add_argument('--spec', required=True, help='spec json of the stand-in model')
  p.add_argument('--onnx', required=True, help='the stand-in model, uploaded if the server lacks it')
  p.add_argument('--seconds', type=float, default=30)
  p.add_argument('--output', type=Path, required=True)
  p.add_argument('--bands', type=int, default=16)
  p.add_argument('--last-rows', type=int, default=24)
  p.add_argument('--margin-ms', type=float, default=1.0, help='how long after a row is due before it is read')
  p.add_argument('--spin-ms', type=float, default=0.0, help='stay awake this long before the last band is due')
  p.add_argument('--spin-bands', type=int, default=2, help='how many of the last bands to stay awake for')
  p.add_argument('--merge', action='store_true', help="spec mode: the last band rides in the INFER_REQ, one message")
  p.add_argument('--queued-limit', type=int, default=None, help="bytes the gadget may hold unsent (FfsTransport.queued_limit)")
  p.add_argument('--write-chunk', type=int, default=None)
  p.add_argument('--direct', action='store_true',
                 help='hand camera memory to the kernel as it is; by default a band is copied to a shadow frame first, '
                      'so a mismatch can be pinned on its rows')
  p.add_argument('--verify', type=int, default=1, help='check every Nth frame end to end (0: never)')
  p.add_argument('--attach', metavar='PREFIX', help="use the cameras of a bench already running under this OPENPILOT_PREFIX "
                 "(jetlink_bench.py --small --record prints it) rather than starting camerad")
  p.add_argument('--rt-priority', type=int, default=54, help="with --rt: the SCHED_FIFO priority (modeld's frame loop is 54)")
  p.add_argument('--rt', action='store_true', help="run the frame loop as modeld's: SCHED_FIFO 54 on core 7")
  args = p.parse_args()

  from openpilot.common.basedir import BASEDIR
  from openpilot.common.hardware import HARDWARE
  from openpilot.common.params import Params
  from openpilot.common.prefix import OpenpilotPrefix

  if not Params().get_bool('IsOffroad'):
    raise SystemExit('parked only')
  args.output.mkdir(parents=True, exist_ok=True)
  if args.attach:
    # somebody else's cameras, under their load: recording, encoders, a modeld on core 7
    os.environ['OPENPILOT_PREFIX'] = args.attach
    return run(args)
  car_params = Params().get('CarParamsPersistent')
  with OpenpilotPrefix():
    HARDWARE.set_power_save(False)
    log = (args.output / 'camerad.log').open('w')
    children = [subprocess.Popen([str(Path(BASEDIR) / 'openpilot/system/camerad/camerad')], cwd=BASEDIR,
                                 stdout=log, stderr=subprocess.STDOUT)]
    logs = [log]
    if args.load:
      # what records on a drive, as jetlink_bench.py --record starts it, without a modeld of its own
      if car_params is not None:
        Params().put('CarParams', car_params, block=True)
      Params().put('RecordFront', True, block=True)
      env = dict(os.environ, LOG_ROOT=str(args.output / 'recordings'))
      for name, command in (('loggerd', [str(Path(BASEDIR) / 'openpilot/system/loggerd/loggerd')]),
                            ('encoderd', [str(Path(BASEDIR) / 'openpilot/system/loggerd/encoderd')]),
                            ('dmonitoringmodeld', [sys.executable, '-m', 'openpilot.selfdrive.modeld.dmonitoringmodeld'])):
        out = (args.output / f'{name}.log').open('w')
        logs.append(out)
        children.append(subprocess.Popen(command, cwd=BASEDIR, env=env, stdout=out, stderr=subprocess.STDOUT))
    try:
      return run(args)
    finally:
      for child in reversed(children):
        if child.poll() is None:
          child.send_signal(signal.SIGINT)
      for child in children:
        try:
          child.wait(timeout=10)
        except subprocess.TimeoutExpired:
          child.kill()
      for out in logs:
        out.close()
      if Params().get_bool('IsOffroad'):
        HARDWARE.set_power_save(True)


def run(args) -> int:
  from openpilot.cereal.visionipc import VisionStreamType
  from jetlink.comma import lending
  from jetlink.openpilot.link import connect
  from jetlink.spec import ModelSpec
  from jetlink.transport.ffs import FfsTransport

  if args.queued_limit:
    FfsTransport.queued_limit = args.queued_limit
  if args.write_chunk:
    FfsTransport.write_chunk = args.write_chunk

  cams = [Cam('road', VisionStreamType.VISION_STREAM_NARROW_ROAD), Cam('wide', VisionStreamType.VISION_STREAM_WIDE_ROAD)]
  for c in cams:
    c.connect()
  vc = cams[0].client
  W, H, stride, uv_off, blen, nbuf = vc.width, vc.height, vc.stride, vc.uv_offset, vc.buffer_len, vc.num_buffers
  spec = ModelSpec.load(args.spec)
  cam_bytes = spec.warped_nbytes // 2
  if spec.warped_shape[-1] != stride or cam_bytes != uv_off + (H // 2) * stride:
    raise SystemExit(f'the model takes {spec.warped_shape}, the cameras give {W}x{H} stride {stride} uv at {uv_off}')
  y_len, uv_len = H * stride, (H // 2) * stride
  total = 2 * (y_len + uv_len)
  bands = bands_for(H, args.bands, args.last_rows)
  margin = int(args.margin_ms * 1e6)
  print(f'cameras {W}x{H} stride {stride} uv_offset {uv_off} buffers {nbuf}; frame {total} B of a {spec.warped_nbytes} B tensor; '
        f'{len(bands)} bands, last {bands[-1]}', flush=True)

  loan = lending.borrow('ffbench', timeout=60)
  if loan is None:
    raise SystemExit('no loan from the gadget owner')
  client = None
  try:
    client = connect(logging.getLogger('ffbench'), loan, name='ffbench', wait=60)
    hello = client.hello()
    print(f"server: {hello.get('backend')} {hello.get('runtime_version')} on {hello.get('device')}, version {hello.get('version')}", flush=True)
    t0 = time.time()
    client.ensure_engine(spec.sha256, spec.nbytes, onnx_path=args.onnx,
                         progress=lambda s, f, m: print(f"  {s:<7} {f*100:5.1f}%  {m}", flush=True))
    print(f'engine ready in {time.time() - t0:.1f}s', flush=True)
    geom = (W, H, stride, uv_off, blen, nbuf, cam_bytes, y_len, uv_len, total)
    if args.mode == 'ahead':
      return frames_ahead(args, client, spec, cams, geom)
    return frames(args, client, spec, cams, bands, margin, geom)
  finally:
    if client is not None:
      client.close()
    loan.close()


def frames_ahead(args, client, spec, cams, geom) -> int:
  """The library's streamer under a frame loop: this thread is modeld's,
  taking each frame as camerad publishes it and sending its request, and
  ahead.AheadFrame's thread streams the next frame's bands meanwhile."""
  from types import SimpleNamespace
  from msgq.visionipc import VisionIpcClient
  from openpilot.cereal.visionipc import VisionStreamType
  from jetlink.openpilot import ahead
  W, H, stride, uv_off, blen, nbuf, cam_bytes, y_len, uv_len, total = geom
  logging.basicConfig(level=logging.WARNING, format='%(message)s')
  # the library's own view of the cameras, as an adapter's camera_clients() hands it over
  own = [VisionIpcClient('camerad', kind, True) for kind in (VisionStreamType.VISION_STREAM_NARROW_ROAD, VisionStreamType.VISION_STREAM_WIDE_ROAD)]
  for c in own:
    while not c.connect(False):
      time.sleep(0.05)
  streamer = ahead.AheadFrame(ahead.Cameras.over(*own), client, logging.getLogger('ffbench'),
                              bands=ahead.bands_for(H, args.bands, args.last_rows), margin_ns=int(args.margin_ms * 1e6))
  if (streamer.total, streamer.camera_bytes) != (total, cam_bytes):
    raise SystemExit(f'the streamer sends {streamer.total} B of {streamer.camera_bytes} B a camera, the model takes {total} of {cam_bytes}')
  ion = Ion()
  packed = np.zeros(spec.packed_nelem, np.float32)
  final = np.zeros(2 * cam_bytes, np.uint8)
  index = np.arange(1, 2 * cam_bytes // 8 + 1, dtype=np.uint64)

  def sums(frame: np.ndarray) -> tuple[int, int]:
    words = frame[:len(index) * 8].view(np.uint64)
    return int(words.sum(dtype=np.uint64)), int((words * index).sum(dtype=np.uint64))

  def publish() -> int:
    end = time.monotonic() + 1.0
    for c in cams:
      while not c.recv():
        if time.monotonic() > end:
          raise TimeoutError('camerad stopped publishing')
    while cams[0].fid != cams[1].fid:
      behind = cams[0] if cams[0].fid < cams[1].fid else cams[1]
      while not behind.recv():
        if time.monotonic() > end:
          raise TimeoutError('camerad stopped publishing')
    return max(c.t_recv for c in cams)

  def read_final() -> None:
    for c, cam in enumerate(cams):
      v = cam.views[cam.idx]
      ion.invalidate(cam.fds[cam.idx], cam.addr[cam.idx], 0, blen)
      base = c * cam_bytes
      final[base:base + y_len] = v[:y_len]
      final[base + uv_off:base + uv_off + uv_len] = v[uv_off:uv_off + uv_len]

  if args.rt:
    os.sched_setaffinity(0, {7})
    os.sched_setscheduler(0, os.SCHED_FIFO, os.sched_param(args.rt_priority))
  rows, link_id = [], 1
  end = time.monotonic() + args.seconds
  try:
    publish()
    # one whole frame the old way: it fills the tensor's rows no camera row lands in
    read_final()
    client.infer(final.reshape(spec.warped_shape), packed, frame_id=link_id, reset=True)
    while time.monotonic() < end:
      t_pub = publish()
      link_id += 1
      sof = max(c.sof for c in cams)
      waited0 = runq_wait_ns()
      bufs = {name: SimpleNamespace(idx=c.idx, frame_id=c.fid) for name, c in zip(('img', 'big_img'), cams, strict=True)}
      t0 = now()
      early = streamer.take(bufs, None, link_id)
      if early is None:
        # whatever of it was streamed does not count: the frame starts over
        client.send_frame_part(link_id, total, streamer.whole(), restart=True)
      seq = client.infer_begin(None, packed, frame_id=link_id, preloaded=True)
      t_infer = now()
      streamer.plan(None, link_id + 1)
      client.infer_end(seq)
      t_reply = now()
      gpu_us, queue_us, total_us = client.last_timings
      row = {'phase': 'ahead' if early is not None else 'whole', 'pub_ms': (t_pub - sof) / 1e6, 'take_ms': (t0 - t_pub) / 1e6,
             'infer_ms': (t_infer - sof) / 1e6, 'reply_ms': (t_reply - sof) / 1e6, 'after_pub_ms': (t_reply - t_pub) / 1e6,
             'runq_ms': (runq_wait_ns() - waited0) / 1e6, 'gpu_ms': gpu_us / 1e3, 'server_ms': total_us / 1e3}
      if args.verify and link_id % args.verify == 0:
        s1, s2, staged = client.frame_sum()
        read_final()
        row['server_ok'] = int((s1, s2) == sums(final) and staged == total)
      rows.append(row)
  except TimeoutError as error:
    print(f'{error}; summarizing what was measured', flush=True)
  except Exception as error:
    print(f'stopped by {type(error).__name__}: {error}', flush=True)
  finally:
    streamer.close()

  (args.output / 'frames.json').write_text(json.dumps(rows))
  measured = [r for r in rows if r['phase'] == 'ahead'][20:]
  whole = [r for r in rows if r['phase'] == 'whole']
  if not measured:
    print(f'no frame went ahead ({len(whole)} whole): {streamer.summary()}')
    return 1

  def stat(key: str, of=measured) -> str:
    a = np.array([r[key] for r in of if key in r], dtype=float)
    return (f'p50 {np.percentile(a, 50):7.2f}  p99 {np.percentile(a, 99):7.2f}  p99.9 {np.percentile(a, 99.9):7.2f}  max {a.max():7.2f}'
            if len(a) else 'n/a')

  print(f'\nmode ahead: {len(measured)} frames streamed by the library and used, {len(whole)} whole; margin {args.margin_ms} ms, '
        f'{len(streamer.bands)} bands; load {"recording" if args.load else ("attached" if args.attach else "none")}')
  print('after the start of frame (ms):')
  print(f'  camerad published both   {stat("pub_ms")}')
  print(f'  INFER sent               {stat("infer_ms")}')
  print(f'  reply here               {stat("reply_ms")}')
  print(f'reply after the publish    {stat("after_pub_ms")}')
  print(f'  server total             {stat("server_ms")}')
  print(f'frame loop runnable, not running {stat("runq_ms")}')
  if whole[20:]:
    print(f'frames that went whole: reply after the publish {stat("after_pub_ms", whole[20:])}')
  late = sorted(measured, key=lambda r: -r['after_pub_ms'])[:5]
  print('the slowest: ' + '; '.join(f"{r['after_pub_ms']:.1f} ms after the publish, waited for the core {r['runq_ms']:.1f}" for r in late))
  checked = [r for r in rows if 'server_ok' in r]
  print(f'checked {len(checked)} frames end to end: {sum(1 - r["server_ok"] for r in checked)} differ on the server')
  print(f'streamer: {streamer.summary()}')
  return 0


def frames(args, client, spec, cams, bands, margin, geom) -> int:
  W, H, stride, uv_off, blen, nbuf, cam_bytes, y_len, uv_len, total = geom
  ion = Ion()
  packed = np.zeros(spec.packed_nelem, np.float32)
  shadow = np.zeros(2 * cam_bytes, np.uint8)
  final = np.zeros(2 * cam_bytes, np.uint8)
  index = np.arange(1, 2 * cam_bytes // 8 + 1, dtype=np.uint64)

  def sums(frame: np.ndarray) -> tuple[int, int]:
    words = frame[:len(index) * 8].view(np.uint64)
    return int(words.sum(dtype=np.uint64)), int((words * index).sum(dtype=np.uint64))

  class CamerasStopped(Exception):
    pass

  def publish(deadline_s: float = 1.0) -> int:
    """Both cameras' next frame, the same one; when the second arrived."""
    end = time.monotonic() + deadline_s
    for c in cams:
      while not c.recv():
        if time.monotonic() > end:
          raise CamerasStopped
    while cams[0].fid != cams[1].fid:
      behind = cams[0] if cams[0].fid < cams[1].fid else cams[1]
      while not behind.recv():
        if time.monotonic() > end:
          raise CamerasStopped
    return max(c.t_recv for c in cams)

  def pieces_for(idx: list[int], r0: int, r1: int, copy: bool) -> list[tuple[int, np.ndarray]]:
    """Rows [r0, r1) of both cameras' buffers `idx`, as (offset in the frame,
    bytes), read fresh. With `copy` the bytes are the shadow frame's, copied
    from the camera here."""
    out = []
    for c, cam in enumerate(cams):
      v, fd, addr = cam.views[idx[c]], cam.fds[idx[c]], cam.addr[idx[c]]
      for off, n in ((r0 * stride, (r1 - r0) * stride), (uv_off + (r0 // 2) * stride, (r1 // 2 - r0 // 2) * stride)):
        ion.invalidate(fd, addr, off, n)
        at = c * cam_bytes + off
        if copy:
          shadow[at:at + n] = v[off:off + n]
          out.append((at, shadow[at:at + n]))
        else:
          out.append((at, v[off:off + n]))
    return out

  def read_final() -> None:
    for c, cam in enumerate(cams):
      v = cam.views[cam.idx]
      ion.invalidate(cam.fds[cam.idx], cam.addr[cam.idx], 0, blen)
      base = c * cam_bytes
      final[base:base + y_len] = v[:y_len]
      final[base + uv_off:base + uv_off + uv_len] = v[uv_off:uv_off + uv_len]

  if args.rt:
    os.sched_setaffinity(0, {7})
    os.sched_setscheduler(0, os.SCHED_FIFO, os.sched_param(args.rt_priority))

  rows = []
  first = True
  count = 0
  bad_rows_by_band = np.zeros(len(bands), np.int64)
  end = time.monotonic() + args.seconds
  try:
    t_pub = publish()
    # one whole frame the old way first: it fills the rows of the tensor no
    # camera row lands in (the padding between the planes), whatever the
    # server's buffer held from an earlier client
    read_final()
    client.infer(final.reshape(spec.warped_shape), packed, frame_id=cams[0].fid, reset=True)
    first = False
    t_pub = publish()
    while time.monotonic() < end:
      count += 1
      row = {'mode': args.mode}
      cpu0 = time.thread_time_ns()
      waited0 = runq_wait_ns()
      learned = all(len(c.views) == nbuf for c in cams)
      mode = args.mode if learned else 'mono'
      copy = not args.direct
      if mode == 'mono':
        # the frame just published
        fid = cams[0].fid
        sof = max(c.sof for c in cams)
        t0 = now()
        pieces = pieces_for([c.idx for c in cams], 0, H, copy)
        t1 = now()
        client.send_frame_part(fid, total, pieces)
        t2 = now()
        seq = client.infer_begin(None, packed, frame_id=fid, reset=first, preloaded=True)
        t_infer = now()
        client.infer_end(seq)
        t_reply = now()
        row.update(inv_ms=(t1 - t0) / 1e6, send_ms=(t2 - t1) / 1e6, late_ms=0.0, mispredict=0)
      else:
        # the frame the sensor reads out next
        idx = [(c.idx + 1) % nbuf for c in cams]
        fid = cams[0].fid + 1
        sof_pred = [c.sof + c.period for c in cams]
        sof = max(sof_pred)
        inv_ns = send_ns = 0
        late = 0
        spin = int(args.spin_ms * 1e6)
        per_band = []   # microseconds: late, invalidate + read, send, of which io_submit and waiting for room
        for b, (r0, r1) in enumerate(bands):
          ready = sof + ROW0_NS + LINE_NS * r1 + margin
          sleep_until(ready, spin if b >= len(bands) - args.spin_bands else 0)
          t0 = now()
          late = max(late, t0 - ready)
          pieces = pieces_for(idx, r0, r1, copy)
          t1 = now()
          if mode == 'spec' and args.merge and b == len(bands) - 1:
            seq = client.infer_begin(None, packed, frame_id=fid, reset=first, preloaded=True, last_pieces=pieces, total=total)
          else:
            client.send_frame_part(fid, total, pieces)
          t2 = now()
          inv_ns += t1 - t0
          send_ns += t2 - t1
          per_band.append((round((t0 - ready) / 1e3), round((t1 - t0) / 1e3), round((t2 - t1) / 1e3),
                           round(client.t.last_send['submit_ms'] * 1e3), round(client.t.last_send['wait_ms'] * 1e3)))
        row.update(last_late_ms=(t0 - ready) / 1e6, last_done=t2, bands=per_band)
        if mode == 'spec':
          if not args.merge:
            seq = client.infer_begin(None, packed, frame_id=fid, reset=first, preloaded=True)
          t_infer = now()
          client.infer_end(seq)
          t_reply = now()
        t_pub = publish()
        mispredict = int(any(c.idx != i for c, i in zip(cams, idx, strict=True)) or cams[0].fid != fid)
        row.update(sof_err_ms=max(abs(c.sof - s) for c, s in zip(cams, sof_pred, strict=True)) / 1e6)
        sof = max(c.sof for c in cams)
        if mode == 'stream':
          seq = client.infer_begin(None, packed, frame_id=fid, reset=first, preloaded=True)
          t_infer = now()
          client.infer_end(seq)
          t_reply = now()
        row.update(inv_ms=inv_ns / 1e6, send_ms=send_ns / 1e6, late_ms=late / 1e6, mispredict=mispredict)
      first = False
      row['cpu_ms'] = (time.thread_time_ns() - cpu0) / 1e6
      row['runq_ms'] = (runq_wait_ns() - waited0) / 1e6
      if 'last_done' in row:
        row['last_done_ms'] = (row.pop('last_done') - sof) / 1e6
      gpu_us, queue_us, total_us = client.last_timings
      row.update(fid=fid, phase=mode, sof=sof, pub_ms=(t_pub - sof) / 1e6, infer_ms=(t_infer - sof) / 1e6,
                 reply_ms=(t_reply - sof) / 1e6, gpu_ms=gpu_us / 1e3, queue_ms=queue_us / 1e3, server_ms=total_us / 1e3,
                 cam_gap_ms=abs(cams[0].t_recv - cams[1].t_recv) / 1e6, sof_skew_ms=(cams[0].sof - cams[1].sof) / 1e6)
      if args.verify and count % args.verify == 0:
        s1, s2, staged = client.frame_sum()
        read_final()
        row['server_ok'] = int((s1, s2) == sums(final) and staged == total)
        if not row['server_ok'] and sum(1 for r in rows if not r.get('server_ok', 1)) < 3:
          m1, m2 = sums(final)
          print(f'  frame {fid}: server s1 {s1:#x} s2 {s2:#x} staged {staged}; here s1 {m1:#x} s2 {m2:#x} total {total}; '
                f's1 off by {(s1 - m1) % 2**64:#x}', flush=True)
        if copy:
          diff = shadow != final
          row['shadow_ok'] = int(not diff.any())
          if diff.any():
            per_cam = diff.reshape(2, cam_bytes)
            for b, (r0, r1) in enumerate(bands):
              y = per_cam[:, r0 * stride:r1 * stride].any()
              uv = per_cam[:, uv_off + (r0 // 2) * stride:uv_off + (r1 // 2) * stride].any()
              bad_rows_by_band[b] += int(y or uv)
      rows.append(row)
      if mode == 'mono':
        # the next frame; while the buffers are being learned every frame is this
        t_pub = publish()

  except CamerasStopped:
    print('camerad stopped publishing; summarizing what was measured', flush=True)
  except Exception as error:   # a dropped link: keep the frames before it
    print(f'stopped by {type(error).__name__}: {error}', flush=True)

  (args.output / 'frames.json').write_text(json.dumps(rows))
  measured = [r for r in rows if r['phase'] == args.mode][5:]
  if not measured:
    print('no frames in the mode asked for')
    return 1

  def stat(key: str) -> str:
    a = np.array([r[key] for r in measured if key in r], dtype=float)
    if not len(a):
      return 'n/a'
    return f'p50 {np.percentile(a, 50):7.2f}  p90 {np.percentile(a, 90):7.2f}  p99 {np.percentile(a, 99):7.2f}  max {a.max():7.2f}'

  print(f'\nmode {args.mode}: {len(measured)} frames, margin {args.margin_ms} ms, {len(bands)} bands (last {bands[-1][1] - bands[-1][0]} rows), '
        f'queued_limit {FfsLimit()} , {"direct" if args.direct else "shadow copy"}')
  print('after the start of frame (ms):')
  print(f'  camerad published both   {stat("pub_ms")}')
  print(f'  INFER sent               {stat("infer_ms")}')
  print(f'  reply here               {stat("reply_ms")}')
  rel = np.array([r['reply_ms'] - r['pub_ms'] for r in measured])
  print(f'reply after the publish:   p50 {np.percentile(rel, 50):7.2f}  p90 {np.percentile(rel, 90):7.2f}  '
        f'p99 {np.percentile(rel, 99):7.2f}  max {rel.max():7.2f}')
  print(f'server total               {stat("server_ms")}')
  print(f'  gpu                      {stat("gpu_ms")}')
  print(f'  staging                  {stat("queue_ms")}')
  print(f'comma per frame: invalidate+read {stat("inv_ms")}')
  print(f'                 send            {stat("send_ms")}')
  print(f'                 band lateness   {stat("late_ms")}')
  print(f'                 last band late  {stat("last_late_ms")}')
  print(f'                 last band sent, after the start of frame {stat("last_done_ms")}')
  print(f'                 frame thread cpu {stat("cpu_ms")}')
  print(f'                 runnable, not running {stat("runq_ms")}')
  late = sorted(measured, key=lambda r: -r['infer_ms'])[:5]
  print('the latest frames: ' + '; '.join(f"INFER at {r['infer_ms']:.1f} ms, waited for the core {r['runq_ms']:.1f} ms" for r in late))
  if any('sof_err_ms' in r for r in measured):
    print(f'start-of-frame prediction error {stat("sof_err_ms")}')
  print(f'second camera after the first   {stat("cam_gap_ms")}')
  print(f'sof skew road - wide            {stat("sof_skew_ms")}')
  per = np.array([r['bands'] for r in measured if 'bands' in r])
  if len(per):
    med = np.median(per, axis=0).astype(int)
    print('per band, median us (late, invalidate+read, send, io_submit, wait for room):')
    for (r0, r1), m in zip(bands, med, strict=False):
      print(f'  rows {r0:3d}-{r1:3d}: {m.tolist()}')
  checked = [r for r in measured if 'server_ok' in r]
  print(f'checked {len(checked)} frames end to end: {sum(1 - r["server_ok"] for r in checked)} differ on the server, '
        f'{sum(1 - r.get("shadow_ok", 1) for r in checked)} differ from what was read, '
        f'{sum(r["mispredict"] for r in measured)} mispredicted buffers')
  if bad_rows_by_band.any():
    print('frames with a wrong band, by band:', bad_rows_by_band.tolist())
  return 0


def FfsLimit() -> int:
  from jetlink.transport.ffs import FfsTransport
  return FfsTransport.queued_limit


if __name__ == '__main__':
  sys.exit(main())

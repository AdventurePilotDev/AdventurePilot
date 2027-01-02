"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

The early warp: a frame's work is used only when it is exactly that frame's.
"""
import logging
import time

import numpy as np
import pytest

from jetlink.openpilot import ahead

W, H, STRIDE = 64, 40, 80
UV_OFFSET = STRIDE * H
BUFFER_LEN = UV_OFFSET + STRIDE * (H // 2)
BUFFERS = 4
TIMING = ahead.RowTiming(1_000_000, 500_000)   # 1 ms, then 0.5 ms a row: 21 ms for the frame
PERIOD = 50_000_000
# the model's 8x8 frame lands on camera rows 10 to 18, columns 16 to 32
TRANSFORM = np.array([[2, 0, 16], [0, 1, 10], [0, 0, 1]], np.float32)
BOTTOM = 18 + ahead.GUARD_ROWS


class FakeBuf:
  def __init__(self, idx, data, frame_id):
    self.idx, self.data, self.fd, self.frame_id = idx, data, 100 + idx, frame_id


class FakeVision:
  """A VisionIPC client over buffers this test writes: publish() is camerad."""
  width, height, stride, uv_offset, buffer_len, num_buffers = W, H, STRIDE, UV_OFFSET, BUFFER_LEN, BUFFERS

  def __init__(self):
    self.memory = [bytearray(BUFFER_LEN) for _ in range(BUFFERS)]
    self.frame_id = self.timestamp_sof = 0
    self._queue = []

  def publish(self, idx, frame_id, sof):
    self._queue.append((idx, frame_id, sof))

  def recv(self, timeout_ms=0):
    if not self._queue:
      return None
    idx, self.frame_id, self.timestamp_sof = self._queue.pop(0)
    return FakeBuf(idx, self.memory[idx], self.frame_id)

  def buf(self, idx, frame_id):
    return FakeBuf(idx, self.memory[idx], frame_id)


class FakeIon:
  def __init__(self):
    self.ranges = []

  def invalidate(self, fd, vaddr, offset, length):
    self.ranges.append((fd, offset, length))


class FakeWarp:
  def __init__(self):
    self.output = bytearray(96)
    self.starts = []

  def start(self, frame, big_frame, tfm, big_tfm):
    self.starts.append((frame, big_frame, np.array(tfm), np.array(big_tfm)))
    self.output[:] = bytes([len(self.starts) % 251]) * len(self.output)

  def wait(self):
    pass


class FakeClient:
  def __init__(self):
    self.parts = []
    self.takes = True

  def send_frame_part(self, frame_id, total, pieces, wait=True):
    if self.takes:
      self.parts.append((frame_id, total, [(o, bytes(b)) for o, b in pieces]))
    return self.takes


class Clock:
  """The module's clock, which only moves when something sleeps to a time."""

  def __init__(self, monkeypatch):
    self.t = 1_000_000_000
    monkeypatch.setattr(ahead, 'now', lambda: self.t)
    monkeypatch.setattr(ahead, 'sleep_until', self.sleep_until)
    # what one test's camera did is not the next one's
    monkeypatch.setattr(ahead, '_distrusted', {})

  def sleep_until(self, t, spin=0):
    self.t = max(self.t, t)


class Rig:
  """Two cameras, a warp and a link under an AheadWarp, with camerad's part
  played by frame(): it publishes frame `n` in the buffer camerad would use."""

  def __init__(self, monkeypatch, timing=TIMING, warp=None):
    self.clock = Clock(monkeypatch)
    self.vision = (FakeVision(), FakeVision())
    self.ion = FakeIon()
    self.cameras = ahead.Cameras(*(ahead.Stream(v, self.ion) for v in self.vision))
    self.warp, self.client = warp or FakeWarp(), FakeClient()
    self.ahead = ahead.AheadWarp(self.cameras, self.warp, self.client, (8, 8), logging.getLogger('test'), timing=timing)
    self.transforms = {'img': TRANSFORM.copy(), 'big_img': TRANSFORM.copy()}
    self.sof0 = 2_000_000_000

  def sof(self, n):
    return self.sof0 + n * PERIOD

  def publish(self, n, skew=0):
    for v in self.vision:
      v.publish(n % BUFFERS, n, self.sof(n) + skew)

  def bufs(self, n):
    return {'img': self.vision[0].buf(n % BUFFERS, n), 'big_img': self.vision[1].buf(n % BUFFERS, n)}

  def settle(self):
    """Wait for the thread to finish what was planned."""
    end = time.monotonic() + 2
    while time.monotonic() < end:
      with self.ahead._wake:
        idle = self.ahead._planned is None
      if idle and self.ahead._lock.acquire(timeout=0.01):
        self.ahead._lock.release()
        time.sleep(0.01)
        with self.ahead._wake:
          if self.ahead._planned is None:
            return
    raise AssertionError('the thread never settled')

  def learn(self):
    """Frames 0 to BUFFERS - 1, taken the old way, so every buffer is known."""
    for n in range(BUFFERS):
      assert self.frame(n) is None

  def frame(self, n, skew=0):
    """Frame n published, taken, the next planned and the thread done: what take() gave."""
    self.publish(n, skew=skew)
    early = self.ahead.take(self.bufs(n), self.transforms, n + 1)
    self.ahead.plan(self.transforms, n + 2)
    self.settle()
    return early

  def wait_off(self) -> str | None:
    """Why the early work stopped, waited for up to two seconds."""
    end = time.monotonic() + 2
    while self.ahead.off() is None and time.monotonic() < end:
      time.sleep(0.01)
    return self.ahead.off()

  def close(self):
    self.ahead.close()


@pytest.fixture
def rig(monkeypatch):
  r = Rig(monkeypatch)
  yield r
  r.close()


def test_the_cache_invalidate_call_carries_its_own_argument():
  # no device here to run the real ioctl on: what it is handed, read back as the kernel would
  ion = ahead.Ion.__new__(ahead.Ion)
  seen = []

  def ioctl(fd, request, arg):
    flush = ahead._FlushData.from_address(arg.arg)
    seen.append((fd, request, arg.cmd, flush.handle, flush.fd, flush.vaddr, flush.offset, flush.length))

  ion._ioctl, ion.fd = ioctl, 7
  ion.invalidate(11, 0x7000_0000_1000, 64, 128)
  ion.invalidate(12, 0x7000_0000_2000, 0, 4096)
  assert seen == [(7, ahead.ION_IOC_CUSTOM, ahead.ION_IOC_INV_CACHES, 0, 11, 0x7000_0000_1000, 64, 128),
                  (7, ahead.ION_IOC_CUSTOM, ahead.ION_IOC_INV_CACHES, 0, 12, 0x7000_0000_2000, 0, 4096)]


def test_the_rows_a_warp_reads():
  assert ahead.crop_rows(TRANSFORM, 8, 8, H) == (10 - ahead.GUARD_ROWS, BOTTOM)
  # a crop that leaves the frame, or no transform at all, reads to the last row
  assert ahead.crop_rows(np.array([[1, 0, 0], [0, 10, 0], [0, 0, 1]]), 8, 8, H)[1] == H
  assert ahead.crop_rows(np.zeros((3, 3)), 8, 8, H) == (0, H)


def test_a_frame_warped_early_is_used_when_it_is_exactly_that_frame(rig):
  rig.learn()
  # frame BUFFERS was planned by the last learn step: warped from its buffer once its rows were in
  n = BUFFERS
  early_at = rig.clock.t
  assert early_at == TIMING.landed(rig.sof(n), BOTTOM) + ahead.WARP_MARGIN_NS
  assert len(rig.warp.starts) == 1 and rig.client.parts[-1][0] == n + 1
  stream = rig.cameras.main
  assert rig.warp.starts[0][0] == stream.addr[n % BUFFERS]
  # only the crop's rows were freshened, in both planes
  top = (10 - ahead.GUARD_ROWS) & ~1
  assert (100 + n % BUFFERS, top * STRIDE, (BOTTOM - top) * STRIDE) in rig.ion.ranges
  rig.publish(n)
  early = rig.ahead.take(rig.bufs(n), rig.transforms, n + 1)
  assert early is not None and early.frame_id == n + 1 and early.sent
  assert rig.ahead.summary()['used'] == 1


@pytest.mark.parametrize('why', ['transform changed', 'another buffer', "not modeld's frame", 'frame id',
                                 'read before its rows landed', 'not sent', 'cameras out of step'])
def test_anything_else_is_the_old_path(rig, why):
  rig.learn()
  n = BUFFERS
  transforms, bufs, frame_id = rig.transforms, rig.bufs(n), n + 1
  if why == 'not sent':
    # the host was behind when the next frame's part was due
    rig.client.takes = False
    rig.publish(n)
    rig.ahead.take(bufs, transforms, frame_id)
    rig.ahead.plan(transforms, n + 2)
    rig.settle()
    n += 1
    bufs, frame_id = rig.bufs(n), n + 1
    rig.publish(n)
  elif why == 'transform changed':
    rig.publish(n)
    transforms = {'img': TRANSFORM + np.float32(0.001), 'big_img': TRANSFORM}
  elif why == 'another buffer':
    # camerad dropped a frame: the next one published is not the one planned
    for v in rig.vision:
      v.publish((n + 1) % BUFFERS, n + 1, rig.sof(n + 1))
    bufs = rig.bufs(n + 1)
  elif why == "not modeld's frame":
    rig.publish(n)
    bufs = rig.bufs(n - 1)
  elif why == 'frame id':
    rig.publish(n)
    frame_id = n + 2
  elif why == 'read before its rows landed':
    # the frame started later than the sensor's period said
    rig.publish(n, skew=ahead.WARP_MARGIN_NS + 1)
  elif why == 'cameras out of step':
    rig.vision[0].publish(n % BUFFERS, n, rig.sof(n))
  assert rig.ahead.take(bufs, transforms, frame_id) is None
  reasons = rig.ahead.summary()['reasons']
  reasons.pop('nothing early', None)   # the frames the buffers were learned over
  assert reasons == {why: 1}
  assert rig.ahead.off() is None   # one frame the old way, not the end of it


def test_a_frame_the_loop_took_up_first_is_never_warped_behind_it(rig, monkeypatch):
  rig.learn()
  n = BUFFERS
  rig.publish(n)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is not None
  starts = len(rig.warp.starts)
  # the loop takes frame n + 1 before the thread has woken for it
  gate = __import__('threading').Event()
  real = rig.clock.sleep_until
  monkeypatch.setattr(ahead, 'sleep_until', lambda t, spin=0: (gate.wait(2), real(t, spin)))
  rig.ahead.plan(rig.transforms, n + 2)
  rig.publish(n + 1)
  assert rig.ahead.take(rig.bufs(n + 1), rig.transforms, n + 2) is None
  gate.set()
  rig.settle()
  assert len(rig.warp.starts) == starts   # the warp was the loop's


@pytest.mark.parametrize('late', [0, 1])
def test_a_frame_read_too_close_behind_its_rows_goes_the_old_way(rig, late):
  # the frame started later than predicted: its rows were due, by its own
  # stamp, less than the guard before they were read
  rig.learn()
  n = BUFFERS
  rig.publish(n, skew=ahead.WARP_MARGIN_NS - ahead.LANDED_GUARD_NS + late)
  early = rig.ahead.take(rig.bufs(n), rig.transforms, n + 1)
  assert (early is None) == bool(late)
  if late:
    assert rig.ahead.summary()['reasons'].get('read before its rows landed') == 1


@pytest.mark.parametrize('plane', ['y', 'uv'])
def test_the_last_rows_to_land_are_checked_whole_in_both_planes(rig, plane):
  # the crop's last Y row and the UV row under it are written last, and the
  # sampled rows stop short of them: a byte of either that changed after it
  # was read, anywhere across the row, turns the early warp off
  rig.learn()
  n = BUFFERS
  rig.publish(n)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is not None
  stream = rig.cameras.main
  last = BOTTOM - 1
  assert last not in stream.sample_rows
  at = (last * STRIDE if plane == 'y' else UV_OFFSET + (last // 2) * STRIDE) + W - 1
  rig.vision[0].memory[n % BUFFERS][at] ^= 0xFF
  rig.ahead.plan(rig.transforms, n + 2)
  assert 'changed after they were read' in rig.wait_off()


class FakeTable:
  """warp.GatherMap as the thread learns one: pass after pass, never done."""
  ready, refused = False, None

  def __init__(self):
    self.steps = 0

  def step(self):
    self.steps += 1
    return False


class LearningWarp(FakeWarp):
  """A warp that can be learned as a table, each pass writing its inputs and output."""

  def __init__(self, table=None):
    super().__init__()
    self.table = table(self) if table else FakeTable()

  def gather_map(self, tfm, big_tfm):
    return self.table


def test_a_table_is_never_learned_behind_a_frame_the_loop_took_up(monkeypatch):
  # A learning pass runs the warp on patterns: it writes the warp's inputs and
  # its output. The loop, once it has taken a frame up, warps it itself
  # outside the lock, so a thread that only now gets to run must not pass.
  rig = Rig(monkeypatch, warp=LearningWarp())
  try:
    rig.learn()
    table = rig.warp.table
    learned = table.steps
    assert learned > 0   # passes while the loop waited for its replies
    n = BUFFERS
    rig.publish(n)
    rig.ahead.take(rig.bufs(n), rig.transforms, n + 1)
    # the thread is held up before its pass, and the loop takes frame n + 1 meanwhile
    gate = __import__('threading').Event()
    monkeypatch.setattr(rig.ahead, '_report', lambda: gate.wait(2))
    rig.ahead.plan(rig.transforms, n + 2)
    rig.publish(n + 1)
    rig.ahead.take(rig.bufs(n + 1), rig.transforms, n + 2)
    gate.set()
    rig.settle()
    assert table.steps == learned
    # the next plan, with the loop waiting on its reply again, learns on
    rig.ahead.plan(rig.transforms, n + 3)
    rig.settle()
    assert table.steps == learned + ahead.LEARN_PASSES
  finally:
    rig.close()


def test_a_table_is_learned_in_the_time_before_the_next_frames_rows(monkeypatch):
  # every pass that fits while the loop waits for its reply, and none that
  # would still be running when the thread must be up for the next frame
  rig = Rig(monkeypatch, warp=LearningWarp())
  try:
    rig.learn()
    table = rig.warp.table
    n = BUFFERS
    due = TIMING.landed(rig.sof(n + 1), BOTTOM) - ahead.SPIN_NS - ahead.LEARN_CLEAR_NS
    took = 2_000_000

    def step():
      table.steps += 1
      rig.clock.t += took   # a pass is a warp's work on the GPU
      return False
    table.step = step
    for left, passes in ((5 * took, 4), (took, 1)):
      # after the first, a pass is started only with two of the longest seen left before the rows are due
      rig.publish(n)
      rig.ahead.take(rig.bufs(n), rig.transforms, n + 1)
      before = table.steps
      rig.clock.t = due - left
      rig.ahead.plan(rig.transforms, n + 2)
      rig.settle()
      assert table.steps == before + passes
      n += 1
      due += PERIOD
  finally:
    rig.close()


class ReadyTable:
  """warp.GatherMap learned: the warped frame is bytes of the crop's rows, by lookup."""
  ready, refused = True, None

  def __init__(self, size):
    # bytes of the crop's first rows and its last, of each camera
    self.index = np.concatenate([np.arange(size // 2) + 10 * STRIDE, np.arange(size - size // 2) + (BOTTOM - 1) * STRIDE])

  def take(self, frame, big_frame, out):
    for cam, source in enumerate((frame, big_frame)):
      np.take(source, self.index, out=out[cam])


@pytest.fixture
def lookup(monkeypatch):
  r = Rig(monkeypatch, warp=LearningWarp(lambda warp: ReadyTable(len(warp.output) // 2)))
  yield r
  r.close()


LATE_STAMP = 5_000_000   # as seen on a comma four at night: the frame on time, its stamp 5 ms after


def test_a_frame_its_stamp_calls_early_is_used_when_it_is_the_frame_published(lookup):
  # the stamp came late, the frame did not: the same warp of what camerad
  # published is the image the host already has
  rig = lookup
  rig.learn()
  n = BUFFERS
  assert rig.ahead.by_lookup == 1 and rig.warp.starts == []
  ranges = len(rig.ion.ranges)
  rig.publish(n, skew=LATE_STAMP)
  early = rig.ahead.take(rig.bufs(n), rig.transforms, n + 1)
  assert early is not None and rig.ahead.outcome == 'ahead'
  summary = rig.ahead.summary()
  assert summary['used'] == 1 and summary['stamp_late']['same'] == 1 and summary['stamp_late']['differed'] == 0
  # read fresh: the crop's rows of both cameras, both planes
  top = (10 - ahead.GUARD_ROWS) & ~1
  assert [r for r in rig.ion.ranges[ranges:] if r[1] == top * STRIDE] == [(100 + n % BUFFERS, top * STRIDE, (BOTTOM - top) * STRIDE)] * 2
  # and its rows are still read again after the publish, as any used frame's are
  rig.ahead.plan(rig.transforms, n + 2)
  rig.settle()
  assert rig.ahead.off() is None


@pytest.mark.parametrize('camera', [0, 1])
def test_a_frame_read_before_its_rows_landed_goes_the_old_way(lookup, camera):
  # the frame did start late: a row of the crop was written after it was read
  rig = lookup
  rig.learn()
  n = BUFFERS
  rig.vision[camera].memory[n % BUFFERS][(BOTTOM - 1) * STRIDE + 3] ^= 0xFF
  rig.publish(n, skew=LATE_STAMP)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is None
  assert rig.ahead.outcome == 'replaced'
  summary = rig.ahead.summary()
  assert summary['reasons']['read before its rows landed'] == 1 and summary['stamp_late'] == {'same': 0, 'differed': 1, 'ms': 0.0}
  assert rig.ahead.off() is None


def test_a_sensor_whose_frames_do_start_late_stops_being_warped_again(lookup):
  rig = lookup
  rig.learn()
  n = BUFFERS

  def frame(late):
    nonlocal n
    if late:
      # started late, as its stamp says: a row of the crop came after it was read
      rig.vision[0].memory[n % BUFFERS][(BOTTOM - 1) * STRIDE + 3] ^= 0xFF
    early = rig.frame(n, skew=LATE_STAMP if late else 0)
    n += 1
    return early

  for k in range(ahead.REREAD_GIVE_UP + 2):
    assert frame(late=True) is None
    assert rig.ahead.reread_differed == min(k + 1, ahead.REREAD_GIVE_UP)
    # the frames between start on the beat
    assert frame(late=False) is not None and frame(late=False) is not None
  assert rig.ahead.summary()['reasons']['read before its rows landed'] == ahead.REREAD_GIVE_UP + 2
  assert rig.ahead.off() is None


def test_a_frame_that_cannot_be_warped_again_goes_the_old_way(lookup):
  rig = lookup
  rig.learn()
  n = BUFFERS
  rig.warp.table.take = lambda *args: (_ for _ in ()).throw(RuntimeError('no table'))
  rig.publish(n, skew=LATE_STAMP)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is None
  assert rig.ahead.summary()['reasons']['read before its rows landed'] == 1 and rig.ahead.off() is None


def test_the_next_frame_is_planned_on_the_sensors_beat_not_the_last_stamp(rig):
  rig.learn()
  n = BUFFERS
  for _ in range(ahead.PHASE_MIN_STAMPS):
    assert rig.frame(n) is not None
    n += 1
  # one stamp 5 ms late: the frame after it is still read when its rows land
  rig.publish(n, skew=LATE_STAMP)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is None
  assert rig.cameras.main.next().sof == rig.sof(n + 1)
  rig.ahead.plan(rig.transforms, n + 2)
  rig.settle()
  assert rig.clock.t == TIMING.landed(rig.sof(n + 1), BOTTOM) + ahead.WARP_MARGIN_NS
  rig.publish(n + 1)
  assert rig.ahead.take(rig.bufs(n + 1), rig.transforms, n + 2) is not None
  # a sensor that moves and stays moved is followed within the stamps the median is over
  n += 2
  rig.sof0 += 3_000_000
  for _ in range(ahead.PHASE_STAMPS):
    rig.frame(n)
    n += 1
  assert rig.cameras.main.next().sof == rig.sof(n)
  rig.publish(n)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is not None


def test_frames_are_timed_by_what_became_of_them(rig):
  rig.learn()
  n = BUFFERS
  rig.ahead.timed(18_000, 23_000_000)             # the last learning frame went whole
  rig.publish(n)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is not None
  rig.ahead.timed(7_000, 12_600_000)
  rig.ahead.plan(rig.transforms, n + 2)
  rig.settle()
  rig.publish(n + 1)
  assert rig.ahead.take(rig.bufs(n + 1), {'img': TRANSFORM + np.float32(0.001), 'big_img': TRANSFORM}, n + 2) is None
  rig.ahead.timed(20_000, 25_000_000)             # the host had its image, and got the frame whole on top
  assert rig.ahead.summary()['frame_ms'] == {'ahead': (1, 7.0, 12.6), 'replaced': (1, 20.0, 25.0), 'whole': (1, 18.0, 23.0)}


def test_stopping_waits_for_nothing_and_ends_the_thread(rig):
  rig.learn()
  parts = len(rig.client.parts)
  rig.ahead.stop()
  rig.ahead._thread.join(2)
  assert not rig.ahead._thread.is_alive()
  # a plan after it sends nothing
  rig.ahead.plan(rig.transforms, BUFFERS + 2)
  time.sleep(0.05)
  assert len(rig.client.parts) == parts


def test_rows_that_change_after_they_were_read_turn_it_off(rig):
  rig.learn()
  n = BUFFERS
  rig.publish(n)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is not None
  # the ISP wrote a row of the crop after it was read
  row = rig.cameras.main.sample_rows[rig.cameras.main.sample_rows >= 10][0]
  rig.vision[0].memory[n % BUFFERS][row * STRIDE:(row + 1) * STRIDE] = b'\x07' * STRIDE
  rig.ahead.plan(rig.transforms, n + 2)
  assert 'changed after they were read' in rig.wait_off()
  rig.publish(n + 1)
  assert rig.ahead.take(rig.bufs(n + 1), rig.transforms, n + 2) is None


def test_a_camera_whose_rows_changed_is_not_trusted_by_the_next_join_either(rig):
  # the early warp is made anew at every join, over the same cameras: what
  # one found out about them, the next must not have to find out again
  rig.learn()
  n = BUFFERS
  rig.publish(n)
  assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is not None
  last = BOTTOM - 1
  rig.vision[0].memory[n % BUFFERS][last * STRIDE] ^= 0xFF
  rig.ahead.plan(rig.transforms, n + 2)
  why = rig.wait_off()
  assert 'changed after they were read' in why
  again = ahead.AheadWarp(rig.cameras, rig.warp, rig.client, (8, 8), logging.getLogger('test'), timing=TIMING)
  try:
    assert again.off() == why
    assert not again._thread.is_alive()
    assert again.take(rig.bufs(n), rig.transforms, n + 2) is None
  finally:
    again.close()
  # a link that died under the thread is the link's trouble, not the camera's
  ahead._distrusted.clear()
  rig.client.send_frame_part = lambda *args, **kwargs: (_ for _ in ()).throw(RuntimeError('link gone'))
  fresh = ahead.AheadWarp(rig.cameras, rig.warp, rig.client, (8, 8), logging.getLogger('test'), timing=TIMING)
  try:
    fresh.take(rig.bufs(n), rig.transforms, n + 2)
    fresh.plan(rig.transforms, n + 3)
    end = time.monotonic() + 2
    while fresh.off() is None and time.monotonic() < end:
      time.sleep(0.01)
    assert 'link gone' in fresh.off()
    assert ahead._distrusted == {}
  finally:
    fresh.close()


def _points(timing, height, noise=0, seed=0):
  rng = np.random.default_rng(seed)
  cal = ahead.Calibration(height)
  rows = np.arange(0, height, ahead.SAMPLE_EVERY)
  for _ in range(ahead.CALIBRATION_FRAMES):
    after = cal.offset()
    frontier = (after - timing.row0) / timing.line + rng.normal(0, noise)
    changed = (rows <= frontier)[:, None]
    cal.add(after, np.zeros((len(rows), 1), np.uint8), changed.astype(np.uint8), rows)
  return cal


def test_the_timing_is_measured_from_where_the_readout_had_got_to():
  truth = ahead.RowTiming(1_010_000, 42_295)
  got = _points(truth, 760).fit()
  # late by the sampling, never early: at most SAMPLE_EVERY rows
  end, measured = truth.landed(0, 760), got.landed(0, 760)
  assert 0 <= measured - end <= ahead.SAMPLE_EVERY * truth.line
  assert ahead.checked_against_table(got, 1344, 760) == ahead.RowTiming(*ahead.ROW_TIMING[(1344, 760)])
  # a sensor the table does not know keeps what was measured
  assert ahead.checked_against_table(got, 1928, 1208) == got


def test_a_stream_that_is_not_a_readout_never_calibrates():
  with pytest.raises(ValueError, match='frames'):
    _points(ahead.RowTiming(60_000_000, 42_295), 760).fit()   # nothing lands in the window looked at
  with pytest.raises(ValueError):
    _points(ahead.RowTiming(1_010_000, 42_295), 760, noise=400).fit()   # rows in no order
  # a known sensor measured far from what it is
  slow = _points(ahead.RowTiming(1_010_000, 30_000), 760).fit()
  with pytest.raises(ValueError, match='this sensor takes'):
    ahead.checked_against_table(slow, 1344, 760)


def test_calibration_runs_before_anything_is_warped(monkeypatch):
  rig = Rig(monkeypatch, timing=None)
  try:
    rig.learn()
    n = BUFFERS
    # the ISP's part: by the time the thread looks, rows up to where the readout has got to have changed
    real = rig.clock.sleep_until

    def readout(t, spin=0):
      real(t, spin)
      frame = rig.cameras.main.next()
      rows_in = int((rig.clock.t - frame.sof - TIMING.row0) // TIMING.line)
      if rows_in > 0:
        memory = rig.vision[0].memory[frame.idx]
        memory[:min(rows_in, H) * STRIDE] = bytes([frame.fid % 250 + 1]) * (min(rows_in, H) * STRIDE)
    monkeypatch.setattr(ahead, 'sleep_until', readout)
    monkeypatch.setattr(ahead, 'CALIBRATION_FRAMES', 40)
    monkeypatch.setattr(ahead, 'CALIBRATION_MIN_POINTS', 10)
    for _ in range(40):   # learn() planned the first of the 40; the fit takes the plan after the last
      rig.publish(n)
      assert rig.ahead.take(rig.bufs(n), rig.transforms, n + 1) is None
      rig.ahead.plan(rig.transforms, n + 2)
      rig.settle()
      n += 1
    assert rig.warp.starts == []
    assert rig.ahead.off() is None, rig.ahead.off()
    got = rig.ahead.timing
    assert got is not None
    assert 0 <= got.landed(0, H) - TIMING.landed(0, H) <= 2 * ahead.SAMPLE_EVERY * TIMING.line
    # the next model to join in this process starts with it
    again = Rig(monkeypatch, timing=None)
    try:
      assert again.ahead.timing == got
    finally:
      again.close()
  finally:
    rig.close()
    ahead._measured.clear()


# -- the warp as a table --------------------------------------------------------

class LookupWarp:
  """A warp that is a lookup, as openpilot's is: every output byte one input
  byte, or a fill where the crop leaves the frame."""
  frame_size = 5000

  def __init__(self, blend=False, crossed=False):
    rng = np.random.default_rng(5)
    self.index = np.concatenate([rng.integers(0, self.frame_size, 300), self.frame_size + rng.integers(0, self.frame_size, 300)])
    if crossed:
      self.index[10] = self.frame_size + 3   # the first camera's half reading the second camera
    self.fill = np.zeros(600, bool)
    self.fill[[5, 400]] = True
    self.blend = blend

  def run_on(self, frames, tfm, big_tfm):
    out = np.asarray(frames)[self.index].astype(np.uint16)
    if self.blend:
      out = (out + np.roll(out, 1)) // 2
    out[self.fill] = 0
    return out.astype(np.uint8)


def test_a_warp_is_learned_as_a_table_and_the_table_is_the_warp():
  from jetlink.openpilot.warp import GatherMap
  warp = LookupWarp()
  table = GatherMap(warp, np.eye(3), np.eye(3))
  steps = 0
  while not table.step():
    steps += 1
  # every pass is in; the table is made apart from the warp
  assert steps == GatherMap.PASSES - 1 and not table.ready
  table.finish()
  assert table.ready and table.refused is None
  rng = np.random.default_rng(1)
  frames = [rng.integers(0, 256, warp.frame_size, dtype=np.uint8) for _ in range(2)]
  out = np.empty((2, 300), np.uint8)
  table.take(*frames, out)
  np.testing.assert_array_equal(out.reshape(-1), warp.run_on(np.concatenate(frames), None, None))


@pytest.mark.parametrize('kind', ['blend', 'crossed'])
def test_a_warp_that_is_no_lookup_is_refused(kind):
  from jetlink.openpilot.warp import GatherMap
  table = GatherMap(LookupWarp(**{kind: True}), np.eye(3), np.eye(3))
  while not table.step():
    pass
  table.finish()
  assert not table.ready and table.refused


# -- the whole frame, band by band ----------------------------------------------

class FrameRig(Rig):
  """Rig with an AheadFrame in the AheadWarp's place: four bands of the
  40-row frame, the last of 8 rows."""

  def __init__(self, monkeypatch):
    self.clock = Clock(monkeypatch)
    self.vision = (FakeVision(), FakeVision())
    for cam, v in enumerate(self.vision):
      for i, memory in enumerate(v.memory):
        memory[:] = ((np.arange(BUFFER_LEN) * (3 + cam) + i * 7) % 251).astype(np.uint8).tobytes()
    self.ion = FakeIon()
    self.cameras = ahead.Cameras(*(ahead.Stream(v, self.ion) for v in self.vision))
    self.client = FakeClient()
    self.bands = ahead.bands_for(H, 4, 8)
    self.ahead = ahead.AheadFrame(self.cameras, self.client, logging.getLogger('test'), timing=TIMING, bands=self.bands)
    self.transforms = None
    self.sof0 = 2_000_000_000


@pytest.fixture
def frames(monkeypatch):
  r = FrameRig(monkeypatch)
  yield r
  r.close()


def test_bands_cover_the_frame_and_leave_little_for_last():
  bands = ahead.bands_for(760, 16, 24)
  assert bands[0][0] == 0 and bands[-1] == (736, 760) and len(bands) == 16
  assert all(a % 2 == 0 and b % 2 == 0 for a, b in bands)
  assert all(prev[1] == nxt[0] for prev, nxt in zip(bands[:-1], bands[1:], strict=True))


def test_a_frame_goes_ahead_band_by_band_as_its_rows_land(frames):
  frames.learn()
  n = BUFFERS
  # the last band was read as its rows landed, plus the margin; everything before it, earlier
  assert frames.clock.t == TIMING.landed(frames.sof(n), H) + ahead.FRAME_MARGIN_NS
  parts = [part for part in frames.client.parts if part[0] == n + 1]
  assert len(parts) == len(frames.bands)
  total = frames.ahead.total
  assert total == 2 * (H * STRIDE + (H // 2) * STRIDE) and all(part[1] == total for part in parts)
  # together the bands are both camera buffers, each byte where the frame tensor has it
  tensor = bytearray(2 * frames.ahead.camera_bytes)
  for _, _, pieces in parts:
    for offset, data in pieces:
      tensor[offset:offset + len(data)] = data
  for cam, v in enumerate(frames.vision):
    assert bytes(tensor[cam * frames.ahead.camera_bytes:(cam + 1) * frames.ahead.camera_bytes]) == bytes(v.memory[n % BUFFERS])
  frames.publish(n)
  early = frames.ahead.take(frames.bufs(n), None, n + 1)
  assert early is not None and early.sent and [bottom for bottom, _ in early.bands] == [b for _, b in frames.bands]
  # a frame that goes the old way: the published buffers, whole
  assert sum(len(data) for _, data in frames.ahead.whole()) == total


def test_a_frame_started_late_or_dropped_by_camerad_goes_whole(frames):
  frames.learn()
  n = BUFFERS
  frames.publish(n, skew=ahead.FRAME_MARGIN_NS + 1)   # its readout began after the bands were read
  assert frames.ahead.take(frames.bufs(n), None, n + 1) is None
  frames.ahead.plan(None, n + 2)
  frames.settle()
  for v in frames.vision:   # camerad skipped a frame: another buffer than the one streamed
    v.publish((n + 2) % BUFFERS, n + 2, frames.sof(n + 2))
  assert frames.ahead.take(frames.bufs(n + 2), None, n + 2) is None
  reasons = frames.ahead.summary()['reasons']
  assert reasons.get('read before its rows landed') == 1 and reasons.get('another buffer') == 1
  assert frames.ahead.off() is None


def test_a_host_that_is_behind_gets_the_frame_whole(frames):
  frames.learn()
  n = BUFFERS
  frames.publish(n)
  assert frames.ahead.take(frames.bufs(n), None, n + 1) is not None
  frames.client.takes = False
  sent = len(frames.client.parts)
  frames.ahead.plan(None, n + 2)
  frames.settle()
  assert len(frames.client.parts) == sent   # the first band was refused and no other tried
  frames.publish(n + 1)
  assert frames.ahead.take(frames.bufs(n + 1), None, n + 2) is None
  assert frames.ahead.summary()['reasons'].get('nothing early', 0) >= 1


def test_a_band_that_changes_after_it_went_turns_streaming_off(frames):
  frames.learn()
  n = BUFFERS
  frames.publish(n)
  assert frames.ahead.take(frames.bufs(n), None, n + 1) is not None
  row = frames.cameras.main.sample_rows[1]
  frames.vision[1].memory[n % BUFFERS][row * STRIDE:(row + 1) * STRIDE] = b'\x09' * STRIDE
  frames.ahead.plan(None, n + 2)
  assert 'changed after they were read' in frames.wait_off()

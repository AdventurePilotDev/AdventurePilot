#!/usr/bin/env python3
"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

The same frames to the server twice over, whole and in parts, and a digest of
every output: run it against two servers (or one server two ways, such as with
and without JETLINK_TRT_MAP_FRAME) and the digests must be the same.

  ffcheck.py --spec nv12_c4.json --onnx nv12_c4.onnx [--n 24]
"""
import argparse
import hashlib
import logging
import sys

import numpy as np


def main() -> int:
  p = argparse.ArgumentParser()
  p.add_argument('--spec')
  p.add_argument('--onnx')
  p.add_argument('--sha256', help='with --nbytes: a model the server already has, such as the one the car drives on')
  p.add_argument('--nbytes', type=int)
  p.add_argument('--whole-only', action='store_true', help='for a server that knows no FRAME_PART')
  p.add_argument('--dump', help='save every output of the whole-frame pass here (.npy), to compare two engines numerically')
  p.add_argument('--n', type=int, default=24)
  args = p.parse_args()
  from jetlink.comma import lending
  from jetlink.openpilot.link import connect
  from jetlink.spec import ModelSpec
  spec = ModelSpec.load(args.spec) if args.spec else None
  loan = lending.borrow('ffcheck', timeout=60)
  if loan is None:
    raise SystemExit('no loan from the gadget owner')
  client = None
  try:
    client = connect(logging.getLogger('ffcheck'), loan, name='ffcheck', wait=60)
    client.hello()
    if spec is None:
      spec = client.ensure_engine(args.sha256, args.nbytes)
    else:
      client.ensure_engine(spec.sha256, spec.nbytes, onnx_path=args.onnx)
    gpu = []
    dumped = []
    total = spec.warped_nbytes
    rng = np.random.default_rng(3)
    packed = np.zeros(spec.packed_nelem, np.float32)
    digests = []
    for way in ('whole',) if args.whole_only else ('whole', 'parts'):
      h = hashlib.sha256()
      state = np.random.default_rng(7)
      for i in range(args.n):
        # a gradient plus noise: a frame read from the wrong place moves every channel's mean
        img = (np.arange(total, dtype=np.uint64) * (i + 3) // 4099 % 251).astype(np.uint8) ^ state.integers(0, 4, total, dtype=np.uint8)
        if way == 'whole':
          out = client.infer(img.reshape(spec.warped_shape), packed, frame_id=i + 1, reset=i == 0)
        else:
          cuts = sorted({0, total, *rng.integers(1, total, 5).tolist()})
          pieces = [(a, img[a:b]) for a, b in zip(cuts[:-1], cuts[1:], strict=True)]
          client.send_frame_part(i + 1, total, pieces[:-1])
          seq = client.infer_begin(None, packed, frame_id=i + 1, reset=i == 0, preloaded=True, last_pieces=pieces[-1:], total=total)
          out = client.infer_end(seq)
        h.update(np.ascontiguousarray(out).tobytes())
        if way == 'whole' and args.dump:
          dumped.append(np.array(out, copy=True))
        gpu.append(client.last_timings[0] / 1e3)
      digests.append(h.hexdigest()[:16])
      print(f'{way}: {digests[-1]}  last output head {np.round(out[:4], 4).tolist()}', flush=True)
    print(f'server gpu ms, median over {len(gpu)} frames: {np.median(gpu[2:]):.2f}')
    if args.dump:
      np.save(args.dump, np.stack(dumped))
    if args.whole_only:
      return 0
    print('whole and parts agree:', digests[0] == digests[1])
    # the debug sums, against the last frame sent
    words = img[:total // 8 * 8].view(np.uint64)
    mine = (int(words.sum(dtype=np.uint64)), int((words * np.arange(1, len(words) + 1, dtype=np.uint64)).sum(dtype=np.uint64)), total)
    theirs = client.frame_sum(timeout=10)
    print('frame sums agree:', mine == theirs, mine if mine != theirs else '', theirs if mine != theirs else '')
    return 0
  finally:
    if client is not None:
      client.close()
    loan.close()


if __name__ == '__main__':
  sys.exit(main())

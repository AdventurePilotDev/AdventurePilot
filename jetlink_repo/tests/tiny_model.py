"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

A driving-model-shaped ONNX small enough to build in a test.

The same inputs as the big model with the same names and dtypes (uint8 images
behind a Cast, fp16 everything else), an `org.tinygrad` Contiguous node in the
middle so the passthrough stripping is exercised, and openpilot's output_slices
metadata. The arithmetic is a mean
over the images and one matmul, so a numpy reference is exact enough to judge
fp16 backends against.
"""
from __future__ import annotations

import codecs
import pickle
from pathlib import Path

import numpy as np

SHAPES = {
  'img': (1, 12, 8, 16),
  'big_img': (1, 12, 8, 16),
  'desire_pulse': (1, 33, 8),
  'traffic_convention': (1, 2),
  'action_t': (1, 2),
  'features_buffer': (1, 32, 4, 8),
}
N_OUT = 64
SLICES = {'plan': slice(0, 16), 'lead_prob': slice(16, 19), 'hidden_state': slice(32, 64)}
FEATURES = 24 + 33 * 8 + 2 + 2 + 32 * 4 * 8   # the concat the matmul reads


def weights(seed: int = 7) -> tuple[np.ndarray, np.ndarray]:
  rng = np.random.default_rng(seed)
  w = (rng.standard_normal((FEATURES, N_OUT)) * 0.05).astype(np.float16)
  b = (rng.standard_normal(N_OUT) * 0.1).astype(np.float16)
  return w, b


def write(path: Path, shapes: bool = False) -> Path:
  from onnx import TensorProto, helper, numpy_helper

  w, b = weights()
  inputs = [helper.make_tensor_value_info(n, TensorProto.UINT8 if n.endswith('img') else TensorProto.FLOAT16, s)
            for n, s in SHAPES.items()]
  nodes = [
    helper.make_node('Cast', ['img'], ['img_f'], to=TensorProto.FLOAT16),
    helper.make_node('Cast', ['big_img'], ['big_img_f'], to=TensorProto.FLOAT16),
    helper.make_node('Concat', ['img_f', 'big_img_f'], ['cat'], axis=1),
    helper.make_node('ReduceMean', ['cat'], ['img_mean'], axes=[2, 3], keepdims=0),
    helper.make_node('Flatten', ['desire_pulse'], ['desire_flat'], axis=1),
    helper.make_node('Flatten', ['features_buffer'], ['feat_flat'], axis=1),
    helper.make_node('Concat', ['img_mean', 'desire_flat', 'traffic_convention', 'action_t', 'feat_flat'],
                     ['features'], axis=1),
    helper.make_node('Contiguous', ['features'], ['features_c'], domain='org.tinygrad'),
    helper.make_node('MatMul', ['features_c', 'W'], ['mm']),
    helper.make_node('Add', ['mm', 'B'], ['outputs']),
  ]
  graph = helper.make_graph(
    nodes, 'tiny_driving', inputs,
    [helper.make_tensor_value_info('outputs', TensorProto.FLOAT16, (1, N_OUT))],
    initializer=[numpy_helper.from_array(w, 'W'), numpy_helper.from_array(b, 'B')])
  opsets = [helper.make_opsetid('', 17), helper.make_opsetid('org.tinygrad', 1)]
  return _with_shapes(_save(graph, opsets, SLICES, 'tiny-test', path), shapes)


def _save(graph, opsets, slices: dict, checkpoint: str, path: Path) -> Path:
  """The model with openpilot's metadata_props, as an exporter writes it."""
  import onnx
  from onnx import helper

  model = helper.make_model(graph, opset_imports=opsets)
  model.ir_version = 8
  # protocol 5, Python 3.14's default, that the committed graphs and fixtures
  # were made with: 3.10 to 3.13 default to 4, and the model's sha256 with it
  model.metadata_props.add(key='output_slices', value=codecs.encode(pickle.dumps(slices, protocol=5), 'base64').decode())
  model.metadata_props.add(key='model_checkpoint', value=checkpoint)
  onnx.save(model, str(path))
  return path


def reference(inputs: dict[str, np.ndarray]) -> np.ndarray:
  """What the graph computes, in float32."""
  w, b = weights()
  img = np.concatenate([inputs['img'], inputs['big_img']], axis=1).astype(np.float32)
  parts = [img.mean(axis=(2, 3)),
           inputs['desire_pulse'].astype(np.float32).reshape(1, -1),
           inputs['traffic_convention'].astype(np.float32).reshape(1, -1),
           inputs['action_t'].astype(np.float32).reshape(1, -1),
           inputs['features_buffer'].astype(np.float32).reshape(1, -1)]
  feats = np.concatenate(parts, axis=1)
  return (feats @ w.astype(np.float32) + b.astype(np.float32)).reshape(-1)


# -- the stateful layout (openpilot #38916) ----------------------------------
# The same structure as Cinque Terre V3, shrunk: the newest frame pair comes in
# as new_img and joins a uint8 frame queue the graph hands back; the model
# reads frames 0 and 4 of it through a Gather/Slice/Reshape chain that ends in
# the one fp16 Cast; the desire pulse joins its own queue; the hidden state is
# sliced out of the output and pushed onto a feature queue, never leaving the
# graph.

STATEFUL_SHAPES = {
  'new_img': (2, 6, 8, 16),
  'desire': (8,),
  'traffic_convention': (1, 2),
  'action_t': (1, 2),
  'state_img_q': (2, 5, 6, 8, 16),
  'state_desire_q': (6, 1, 8),
  'state_feat_q': (4, 1, 16),
}
STATE_PAIRS = {n: f'next_{n}' for n in STATEFUL_SHAPES if n.startswith('state_')}
STATEFUL_IMAGES = ('new_img', 'state_img_q')   # uint8; everything else is float32
STATEFUL_SLICES = {'plan': slice(0, 16), 'lead_prob': slice(16, 19), 'hidden_state': slice(32, 48)}
STATEFUL_FEATURES = 24 + 6 * 8 + 2 + 2 + 4 * 16
_BIG = 2 ** 62


# A conditioned graph (behavior_cond, comma's behavior-conditioned models)
# takes one input more, which joins the policy's features after action_t
CONDITION = 'behavior_cond'


def stateful_weights(seed: int = 11, conditioned: bool = False) -> tuple[np.ndarray, np.ndarray]:
  rng = np.random.default_rng(seed)
  w = (rng.standard_normal((STATEFUL_FEATURES + conditioned, N_OUT)) * 0.05).astype(np.float32)
  b = (rng.standard_normal(N_OUT) * 0.1).astype(np.float32)
  return w, b


def write_stateful(path: Path, shapes: bool = False, conditioned: bool = False) -> Path:
  from onnx import TensorProto, helper, numpy_helper

  def elem(name):
    return TensorProto.UINT8 if name in STATEFUL_IMAGES else TensorProto.FLOAT

  w, b = stateful_weights(conditioned=conditioned)
  inputs = [helper.make_tensor_value_info(n, elem(n), s) for n, s in STATEFUL_SHAPES.items()]
  if conditioned:
    inputs.insert(4, helper.make_tensor_value_info(CONDITION, TensorProto.FLOAT, (1, 1)))
  const = {
    'i0': np.array(0, np.int64), 'i1': np.array(1, np.int64),
    'ax0': np.array([0], np.int64), 'ax1': np.array([1], np.int64),
    'one': np.array([1], np.int64), 'zero': np.array([0], np.int64), 'end': np.array([_BIG], np.int64),
    'four': np.array([4], np.int64), 'h0': np.array([32], np.int64), 'h1': np.array([48], np.int64),
    'cam_shape': np.array([1, 12, 8, 16], np.int64), 'desire_row': np.array([1, 1, 8], np.int64),
    'desire_flat': np.array([1, 48], np.int64), 'feat_flat': np.array([1, 64], np.int64),
    'hidden_row': np.array([1, 1, 16], np.int64), 'scale': np.array(1 / 255, np.float32),
  }
  nodes = [
    # the frame queue, uint8 all the way to the head Cast
    helper.make_node('Unsqueeze', ['new_img', 'ax1'], ['unsqueeze']),
    helper.make_node('Slice', ['state_img_q', 'one', 'end', 'ax1'], ['img_tail']),
    helper.make_node('Concat', ['img_tail', 'unsqueeze'], ['next_state_img_q'], axis=1),
    helper.make_node('Gather', ['next_state_img_q', 'i0'], ['road'], axis=0),
    helper.make_node('Gather', ['next_state_img_q', 'i1'], ['wide'], axis=0),
    helper.make_node('Slice', ['road', 'zero', 'end', 'ax0', 'four'], ['road_pair']),
    helper.make_node('Slice', ['wide', 'zero', 'end', 'ax0', 'four'], ['wide_pair']),
    helper.make_node('Reshape', ['road_pair', 'cam_shape'], ['road_img']),
    helper.make_node('Reshape', ['wide_pair', 'cam_shape'], ['wide_img']),
    helper.make_node('Concat', ['road_img', 'wide_img'], ['imgs'], axis=1),
    helper.make_node('Cast', ['imgs'], ['imgs_f16'], to=TensorProto.FLOAT16),
    helper.make_node('Cast', ['imgs_f16'], ['imgs_f32'], to=TensorProto.FLOAT),
    helper.make_node('ReduceMean', ['imgs_f32'], ['img_sum'], axes=[2, 3], keepdims=0),
    helper.make_node('Mul', ['img_sum', 'scale'], ['img_mean']),
    # the desire queue
    helper.make_node('Reshape', ['desire', 'desire_row'], ['desire_new']),
    helper.make_node('Slice', ['state_desire_q', 'one', 'end', 'ax0'], ['desire_tail']),
    helper.make_node('Concat', ['desire_tail', 'desire_new'], ['next_state_desire_q'], axis=0),
    helper.make_node('Reshape', ['next_state_desire_q', 'desire_flat'], ['desire_in']),
    # the policy, reading last frame's features
    helper.make_node('Reshape', ['state_feat_q', 'feat_flat'], ['feat_in']),
    helper.make_node('Concat', ['img_mean', 'desire_in', 'traffic_convention', 'action_t', *([CONDITION] if conditioned else []),
                               'feat_in'], ['features'], axis=1),
    helper.make_node('MatMul', ['features', 'W'], ['mm']),
    helper.make_node('Add', ['mm', 'B'], ['outputs']),
    # the hidden state goes onto the feature queue
    helper.make_node('Slice', ['outputs', 'h0', 'h1', 'ax1'], ['hidden']),
    helper.make_node('Reshape', ['hidden', 'hidden_row'], ['hidden_new']),
    helper.make_node('Slice', ['state_feat_q', 'one', 'end', 'ax0'], ['feat_tail']),
    helper.make_node('Concat', ['feat_tail', 'hidden_new'], ['next_state_feat_q'], axis=0),
  ]
  outputs = [helper.make_tensor_value_info('outputs', TensorProto.FLOAT, (1, N_OUT))]
  outputs += [helper.make_tensor_value_info(nxt, elem(n), STATEFUL_SHAPES[n]) for n, nxt in STATE_PAIRS.items()]
  graph = helper.make_graph(nodes, 'tiny_stateful', inputs, outputs,
                            initializer=[numpy_helper.from_array(w, 'W'), numpy_helper.from_array(b, 'B')]
                            + [numpy_helper.from_array(v, k) for k, v in const.items()])
  return _with_shapes(_save(graph, [helper.make_opsetid('', 17)], STATEFUL_SLICES, 'tiny-stateful-test', path), shapes)


def empty_state() -> dict[str, np.ndarray]:
  return {n: np.zeros(STATEFUL_SHAPES[n], np.uint8 if n in STATEFUL_IMAGES else np.float32) for n in STATE_PAIRS}


def stateful_step(state: dict[str, np.ndarray], new_img: np.ndarray, desire: np.ndarray,
                  traffic_convention: np.ndarray, action_t: np.ndarray,
                  behavior_cond: np.ndarray | None = None) -> tuple[np.ndarray, dict[str, np.ndarray]]:
  """One frame of the graph in float32: the output and the next state. With
  behavior_cond, the conditioned graph's."""
  w, b = stateful_weights(conditioned=behavior_cond is not None)
  condition = [] if behavior_cond is None else [behavior_cond.reshape(1, -1).astype(np.float32)]
  img_q = np.concatenate([state['state_img_q'][:, 1:], new_img[:, None]], axis=1)
  desire_q = np.concatenate([state['state_desire_q'][1:], desire.reshape(1, 1, 8).astype(np.float32)], axis=0)
  imgs = np.concatenate([img_q[c, ::4].reshape(1, 12, 8, 16) for c in (0, 1)], axis=1).astype(np.float32)
  feats = np.concatenate([imgs.mean(axis=(2, 3)) / 255, desire_q.reshape(1, -1),
                          traffic_convention.reshape(1, -1).astype(np.float32),
                          action_t.reshape(1, -1).astype(np.float32), *condition,
                          state['state_feat_q'].reshape(1, -1)], axis=1)
  out = feats @ w + b
  feat_q = np.concatenate([state['state_feat_q'][1:], out[:, 32:48].reshape(1, 1, 16)], axis=0)
  return out.reshape(-1), {'state_img_q': img_q, 'state_desire_q': desire_q, 'state_feat_q': feat_q}


def stateful_reference(frames: list[dict[str, np.ndarray]]) -> list[np.ndarray]:
  """The graph's outputs over `frames`, from empty state."""
  state, outs = empty_state(), []
  for f in frames:
    out, state = stateful_step(state, **f)
    outs.append(out)
  return outs


def packed_for(frame: dict[str, np.ndarray]) -> np.ndarray:
  """The frame's scalars as the comma packs them."""
  return np.concatenate([frame['desire'].ravel(), frame['traffic_convention'].ravel(),
                         frame['action_t'].ravel(), *([frame[CONDITION].ravel()] if CONDITION in frame else [])]).astype(np.float32)


def stateful_frames(n: int, seed: int = 0) -> list[dict[str, np.ndarray]]:
  """Per-frame inputs: a frame pair, a desire pulse now and then, the scalars."""
  rng = np.random.default_rng(seed)
  frames = []
  for i in range(n):
    desire = np.zeros(8, np.float32)
    if i % 3 == 1:
      desire[rng.integers(1, 8)] = 1
    frames.append({'new_img': rng.integers(0, 256, STATEFUL_SHAPES['new_img'], dtype=np.uint8),
                   'desire': desire,
                   'traffic_convention': np.array([[1, 0]], np.float32),
                   'action_t': rng.standard_normal((1, 2)).astype(np.float32) * 0.1})
  return frames


def conditioned_frames(n: int, seed: int = 0) -> list[dict[str, np.ndarray]]:
  """stateful_frames with a behavior_cond each, for the conditioned graph."""
  rng = np.random.default_rng(seed + 100)
  return [{**f, CONDITION: rng.uniform(-1, 2, (1, 1)).astype(np.float32)} for f in stateful_frames(n, seed=seed)]


def _with_shapes(path: Path, shapes: bool) -> Path:
  """With `shapes`, the model again with the shapes onnx infers recorded, as
  the fixture generators want: the Swift preparation has no shape inferrer."""
  if shapes:
    import onnx
    onnx.save(onnx.shape_inference.infer_shapes(onnx.load(str(path))), str(path))
  return path

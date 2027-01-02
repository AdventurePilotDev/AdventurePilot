"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

Graph inputs beyond the ones jetlink feeds itself (behavior_cond): which they
are, how they ride the wire, where their values come from, and every way a
model that would run them on zeros is refused instead.
"""
from __future__ import annotations

import dataclasses
from types import SimpleNamespace
from unittest import mock

import numpy as np
import pytest

from jetlink.openpilot import link
from jetlink.openpilot.model_state import JetlinkModelState
from jetlink.registry.index import parse_index
from jetlink.spec import MAX_EXTRA_ELEMENTS, ModelSpec

# the behavior-conditioned model's inputs, as its ONNX has them
BEHAVIOR = {'new_img': (2, 6, 128, 256), 'desire': (8,), 'traffic_convention': (1, 2), 'action_t': (1, 2),
            'behavior_cond': (1, 1), 'state_img_q': (2, 5, 6, 128, 256), 'state_desire_q': (132, 1, 8),
            'state_feat_q': (128, 1, 16384)}
QUEUED = {'img': (1, 12, 128, 256), 'big_img': (1, 12, 128, 256), 'desire_pulse': (1, 33, 8), 'traffic_convention': (1, 2),
          'action_t': (1, 2), 'features_buffer': (1, 32, 32, 512)}
REF, OID, OTHER_REF = 'a' * 40, 'b' * 64, 'c' * 40


def spec(inputs=None, staged=(), **kw) -> ModelSpec:
  inputs = dict(BEHAVIOR if inputs is None else inputs)
  states = {f'next_{n}': s for n, s in inputs.items() if n.startswith('state_')}
  return ModelSpec(sha256=OID, nbytes=1, frame_skip=4, input_shapes=inputs, output_shapes={'outputs': (1, 18452), **states},
                   output_slices={'hidden_state': slice(2066, 18450)}, checkpoint=None, extra_inputs=staged, **kw)


def test_the_extra_inputs_are_what_neither_layout_consumes():
  assert spec().extra_input_names == ('behavior_cond',)
  assert spec(dict(BEHAVIOR, zeta=(2,), alpha=(1,))).extra_input_names == ('alpha', 'behavior_cond', 'zeta')
  assert spec(QUEUED).extra_input_names == ()
  assert spec(dict(QUEUED, behavior_cond=(1, 1))).extra_input_names == ('behavior_cond',)
  # Cinque Terre V3 and every model before the behavior-conditioned ones
  assert spec({k: v for k, v in BEHAVIOR.items() if k != 'behavior_cond'}).extra_input_names == ()


def test_staged_extra_inputs_ride_after_the_three_scalars_in_name_order():
  s = spec(dict(BEHAVIOR, alpha=(1, 3)), staged=('alpha', 'behavior_cond'))
  assert list(s.packed_layout) == ['desire', 'traffic_convention', 'action_t', 'alpha', 'behavior_cond']
  assert s.packed_layout['alpha'] == (slice(12, 15), (3,))
  assert s.packed_layout['behavior_cond'] == (slice(15, 16), (1,))
  assert s.packed_nelem == 16
  assert s.infer_req_nbytes == spec(staged=None).infer_req_nbytes + 4 * 4


def test_a_spec_round_trips_with_what_its_server_stages():
  s = spec(staged=('behavior_cond',))
  assert s.to_dict()['extra_inputs'] == ['behavior_cond']
  assert ModelSpec.from_dict(s.to_dict()) == s


def test_a_server_that_does_not_name_its_extra_inputs_stages_none():
  # an older server's spec has no extra_inputs: it sends three scalars and runs behavior_cond on zeros
  older = dataclasses.replace(spec(), extra_inputs=None)
  d = older.to_dict()
  assert 'extra_inputs' not in d
  back = ModelSpec.from_dict(d)
  assert back.extra_inputs is None
  assert back.unstaged_inputs == ('behavior_cond',)
  assert back.packed_nelem == 8 + 2 + 2


def test_an_input_too_big_for_conditioning_is_oversized():
  assert spec().oversized_inputs == ()
  s = spec(dict(BEHAVIOR, full_frame=(1, 3, 1208, 1928)))
  assert s.oversized_inputs == ('full_frame',)
  assert spec(dict(BEHAVIOR, edge=(MAX_EXTRA_ELEMENTS,))).oversized_inputs == ()
  assert spec(dict(BEHAVIOR, edge=(MAX_EXTRA_ELEMENTS + 1,))).oversized_inputs == ('edge',)


def test_spec_from_onnx_stages_every_extra_input_as_a_server_does(tmp_path):
  from tests.tiny_model import write_stateful
  from jetlink.spec import spec_from_onnx
  plain = spec_from_onnx(str(write_stateful(tmp_path / 'plain.onnx')))
  assert plain.extra_inputs == ()
  conditioned = spec_from_onnx(str(write_stateful(tmp_path / 'cond.onnx', conditioned=True)))
  assert conditioned.extra_inputs == ('behavior_cond',)
  assert conditioned.unstaged_inputs == ()


# --- the index's values ---------------------------------------------------------

def index(inputs=None, refs=None):
  listed = {REF: {'oid': OID, 'size': 9, **({'inputs': inputs} if inputs is not None else {})}}
  return parse_index({'schema': 1, 'models': [{'ref': REF, 'oid': OID, 'size': 9, 'name': 'Behavior'}], 'refs': {**listed, **(refs or {})}})


def test_the_index_gives_a_listed_models_values_by_its_ref_or_its_onnx():
  i = index({'behavior_cond': 1.0})
  assert i.values_for(REF, OID) == {'behavior_cond': 1.0}
  # a pick by hash alone (a stand-in, StarPilot) finds them through the listed model
  assert i.values_for(None, OID) == {'behavior_cond': 1.0}
  assert i.values_for(None, 'd' * 64) is None


def test_a_ref_carries_its_own_values():
  # a recompile of the listed ONNX whose commit set another value
  i = index({'behavior_cond': 1.0}, refs={OTHER_REF: {'oid': OID, 'size': 9, 'inputs': {'behavior_cond': 0.5}}})
  assert i.values_for(OTHER_REF, OID) == {'behavior_cond': 0.5}
  # a ref naming another ONNX than the one asked for does not speak for it
  assert i.values_for(OTHER_REF, 'd' * 64) is None


@pytest.mark.parametrize('bad', [None, [], {}, {'behavior_cond': 'one'}, {'behavior_cond': True}, {'behavior_cond': float('nan')},
                                 {'': 1.0}, 'behavior_cond'])
def test_values_it_cannot_use_are_none(bad):
  assert index(bad).values_for(REF, OID) is None


# --- the comma's join -----------------------------------------------------------

def parts(values: dict | None):
  return SimpleNamespace(models=SimpleNamespace(input_values=mock.Mock(return_value=dict(values or {}))))


def test_a_model_without_extra_inputs_asks_for_nothing():
  p = parts(None)
  assert link.extra_input_values(p, spec({k: v for k, v in BEHAVIOR.items() if k != 'behavior_cond'}), REF) == {}
  p.models.input_values.assert_not_called()


def test_the_values_come_from_the_index():
  p = parts({'behavior_cond': 1.0, 'unused': 3.0})
  assert link.extra_input_values(p, spec(staged=('behavior_cond',)), REF) == {'behavior_cond': 1.0}
  p.models.input_values.assert_called_once_with(REF, OID)


def test_an_older_server_is_refused():
  with pytest.raises(link.ModelUnsupported, match='does not stage behavior_cond') as e:
    link.extra_input_values(parts({'behavior_cond': 1.0}), spec(staged=None), REF)
  assert e.value.waiting == 'update jetlink on the device'
  assert e.value.code == 'model_unsupported'


def test_a_model_with_no_known_value_is_refused():
  with pytest.raises(link.ModelUnsupported, match='no value known for behavior_cond'):
    link.extra_input_values(parts({}), spec(staged=('behavior_cond',)), REF)


def test_an_input_too_big_to_be_conditioning_is_refused():
  s = spec(dict(BEHAVIOR, full_frame=(1, 3, 1208, 1928)), staged=('behavior_cond', 'full_frame'))
  with pytest.raises(link.ModelUnsupported, match='full_frame, which is not a few floats'):
    link.extra_input_values(parts({'behavior_cond': 1.0, 'full_frame': 0.0}), s, REF)


# --- the comma's frames ---------------------------------------------------------

def model_state(values):
  face = SimpleNamespace(constants=None, lat_smooth_seconds=0.0, long_smooth_seconds=0.3, get_action_from_model=None,
                         desire_len=8, parser=lambda: None)
  s = dataclasses.replace(spec(staged=('behavior_cond',)), input_values=values)
  return JetlinkModelState(SimpleNamespace(), s, warp=None, face=face, log=mock.Mock(), event=mock.Mock())


def inputs(**kw):
  return {'desire_pulse': np.zeros(8, np.float32), 'traffic_convention': np.array([1, 0], np.float32),
          'action_t': np.array([0.2, 0.3], np.float32), **kw}


def test_the_comma_sends_the_value_until_modeld_gives_its_own():
  state = model_state({'behavior_cond': 1.0})
  assert state.npy['behavior_cond'].tolist() == [1.0]
  state.warp = mock.Mock()
  state.client.drain = mock.Mock()
  state.client.last_state = None
  bufs = {'img': mock.Mock(), 'big_img': mock.Mock()}
  with mock.patch('jetlink.openpilot.model_state._address', return_value=0):
    state.prepare(bufs, {'img': None, 'big_img': None}, inputs())
    assert state.packed[-1] == 1.0
    state.prepare(bufs, {'img': None, 'big_img': None}, inputs(behavior_cond=np.array([0.25], np.float32)))
    assert state.packed[-1] == 0.25
    # modeld's ModelState keeps the last value it was given
    state.prepare(bufs, {'img': None, 'big_img': None}, inputs())
    assert state.packed[-1] == 0.25


def test_the_conditioned_graph_is_what_the_reference_computes():
  ort = pytest.importorskip('onnxruntime')
  from pathlib import Path

  from tests import tiny_model
  path = Path(__file__).resolve().parents[1] / 'JetlinkKit/Tests/JetlinkServerTests/Fixtures/tiny_conditioned.onnx'
  sess = ort.InferenceSession(str(path), providers=['CPUExecutionProvider'])
  frames = tiny_model.conditioned_frames(5, seed=3)
  state = tiny_model.empty_state()
  for f, want in zip(frames, tiny_model.stateful_reference(frames), strict=True):
    out = dict(zip([o.name for o in sess.get_outputs()], sess.run(None, {**f, **state}), strict=True))
    np.testing.assert_allclose(out['outputs'].reshape(-1), want, atol=1e-4)
    state = {n: out[f'next_{n}'] for n in state}

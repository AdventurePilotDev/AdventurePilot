"""
The fork's side of jetlink: the modeld seams and the no-checkout fallback.
"""
import inspect
import re
from pathlib import Path
from unittest import mock

from jetlink.openpilot.testing import check_adapter, check_fallback, check_seam

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot import jetlink_adapter
from openpilot.sunnypilot.jetlink_adapter.tests.support import GuardedTest

REPO = Path(__file__).resolve().parents[4]


class TestJetlinkSeam(GuardedTest, OpenpilotTestCase):
  def test_the_adapter_conforms(self):
    heavy = ("numpy", "capnp", "zmq", "cereal", "msgq", "tinygrad", "openpilot.cereal",
             "openpilot.common.params", "openpilot.common.swaglog")
    assert check_adapter(jetlink_adapter, heavy=heavy) == []

  def test_every_modeld_has_the_seam(self):
    for modeld in ("openpilot/selfdrive/modeld/modeld.py", "openpilot/sunnypilot/modeld_v2/modeld.py"):
      assert check_seam(str(REPO / modeld)) == [], modeld

  def test_the_large_model_takes_modeld_v2s_action_call(self):
    """modeld_v2 calls the model's get_action_from_model with its own arguments: blendful sixth, then
    lat_smooth_seconds as a keyword. The large model runs stock's function, whose sixth is lat_smooth_seconds:
    blendful's partial once reached smooth_value() there and modeld died once the truck moved. Stock's must get
    modeld_v2's first five, then the smoothing time, and never blendful.
    """
    from openpilot.sunnypilot.modeld_v2.modeld import ModelState
    names = [name for name in inspect.signature(ModelState.get_action_from_model).parameters if name != 'self']
    assert names[5] == 'blendful' and names[-1] == 'lat_smooth_seconds'
    # model_output, prev_action, lat_action_t, long_action_t, v_ego: the adapter reads prev_action's curvature and
    # compares v_ego with the lateral speed floor, so those two are real
    positional = [object(), mock.Mock(desiredCurvature=0.0), object(), object(), 10.0]
    for blendful in (None, lambda curvature: 0.0):
      with mock.patch('openpilot.selfdrive.modeld.modeld.get_action_from_model') as stock:
        stock.return_value = mock.Mock(desiredCurvature=0.0)
        action = jetlink_adapter.adapter().action_function()
        action(*positional, blendful, lat_smooth_seconds=0.25)
      args, kwargs = stock.call_args
      assert list(args[:5]) == positional[:5] and len(args) == 6 and kwargs == {}
      assert args[5] == (0.25 if blendful is None else 0.0)  # with blendful, the adapter smooths after the nudge

  def test_blendful_nudges_the_large_models_curvature_before_smoothing(self):
    """With the large model driving, Blendful was silently dropped. Its nudge now goes on the raw curvature,
    then the car's smoothing, as modeld_v2 does for the local model."""
    import numpy as np
    from openpilot.cereal import log
    from openpilot.selfdrive.modeld.modeld import get_action_from_model as stock
    action = jetlink_adapter.adapter().action_function()
    prev = log.ModelDataV2.Action(desiredCurvature=0.001, desiredAcceleration=0.2)
    output = {'action': np.array([[0.002 * 10. ** 2, 0.5]], dtype=np.float32)}  # curvature * v^2, then accel
    args = (output, prev, 0.2, 0.3, 10.)

    plain = action(*args, None, lat_smooth_seconds=0.0)
    expected = stock(*args, 0.0)
    assert np.isclose(plain.desiredCurvature, expected.desiredCurvature)
    assert np.isclose(plain.desiredAcceleration, expected.desiredAcceleration)

    nudged = action(*args, lambda curvature: 0.0005, lat_smooth_seconds=0.0)
    assert np.isclose(nudged.desiredCurvature, 0.0025)
    assert np.isclose(nudged.desiredAcceleration, expected.desiredAcceleration)

    smoothed = action(*args, lambda curvature: 0.001, lat_smooth_seconds=0.5)
    alpha = 1 - np.exp(-0.05 / 0.5)
    assert np.isclose(smoothed.desiredCurvature, alpha * 0.003 + (1 - alpha) * 0.001)

    crawling = action(output, prev, 0.2, 0.3, 0.1, lambda curvature: 0.01, lat_smooth_seconds=0.0)
    assert np.isclose(crawling.desiredCurvature, 0.001)  # below MIN_LAT_CONTROL_SPEED the wheel holds, nudge or not

  def test_every_modeld_v2_action_call_fits_the_adapter(self):
    """Whatever modeld_v2 passes to get_action_from_model, the large model's function must accept it
    (from Gerrylum's EVPilotGo d2fc1974a)."""
    import ast
    params = inspect.signature(jetlink_adapter.adapter().action_function()).parameters
    source = (REPO / "openpilot/sunnypilot/modeld_v2/modeld.py").read_text()
    calls = [n for n in ast.walk(ast.parse(source)) if isinstance(n, ast.Call)
             and isinstance(n.func, ast.Attribute) and n.func.attr == 'get_action_from_model']
    assert calls
    for call in calls:
      assert len(call.args) <= len(params)
      assert {k.arg for k in call.keywords} <= set(params)

  def test_every_hook_answers_as_the_link_off(self):
    assert check_fallback(jetlink_adapter._Off("why"), jetlink_adapter.HOOK_NAMES,
                          link_on=jetlink_adapter.link_on) == []

  def test_the_model_manager_keeps_its_own_big_model_list(self):
    """Its big_catalog() hook would make jetlink's unpinned model index the list
    the user picks from. Nothing outside the adapter calls the list hooks, so the
    list stays the catalog the model manager fetched from sunnypilot; keep it that
    way unless we choose otherwise.
    """
    hooks = re.compile(r"\b(?:jetlink_adapter|hooks|HOOKS)\.(?:big_catalog|lists_big_models|listed_ref)\b")
    adapter = REPO / "openpilot/sunnypilot/jetlink_adapter"
    callers = [path for path in (REPO / "openpilot").rglob("*.py")
               if adapter not in path.parents and hooks.search(path.read_text(errors="ignore"))]
    assert callers == []
    fetcher = (REPO / "openpilot/sunnypilot/models/fetcher.py").read_text()
    assert "big_catalog" not in fetcher
    assert "lists_big_models" not in fetcher
    assert "listed_ref" not in fetcher
    assert "jetlink_adapter." not in fetcher

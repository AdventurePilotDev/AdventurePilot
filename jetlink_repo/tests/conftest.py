"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.
"""
import shutil
import tempfile

import pytest

from tests.aio_fakes import FakeAio


@pytest.fixture(scope='session', autouse=True)
def sweep_mkdtemp():
  """Removes what the tests made with tempfile.mkdtemp once the run ends.
  Many make a directory and leave it, a model cache with a 700 MB sparse
  file among them: 25 runs in a night filled a 14 GB disk. The paths stay
  where they were made (the socket tests need them short)."""
  made = []
  real = tempfile.mkdtemp

  def tracked(*args, **kwargs):
    path = real(*args, **kwargs)
    made.append(path)
    return path

  tempfile.mkdtemp = tracked
  yield
  tempfile.mkdtemp = real
  for path in made:
    shutil.rmtree(path, ignore_errors=True)


@pytest.fixture(autouse=True)
def fake_aio(request, monkeypatch):
  """Gadget writes go through FakeAio: only Linux has the real one, and only a
  comma has the endpoint it was made for. tests/test_aio.py, marked real_aio,
  runs the real one on Linux."""
  if request.node.get_closest_marker('real_aio'):
    return
  from jetlink.transport import ffs
  monkeypatch.setattr(ffs, '_open_aio', FakeAio)

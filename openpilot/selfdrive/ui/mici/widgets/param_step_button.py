from collections.abc import Callable

from openpilot.common.params import Params
from openpilot.selfdrive.ui.mici.widgets.button import BigButton


class ParamStepButton(BigButton):
  """An int param stepped through a list of values, one step per tap (wrapping). A value set elsewhere (the 3X list,
  sunnylink) that is not in the list is shown as is; the next tap goes to the next larger listed value.
  values may be a callable, read on each tap, for a list that depends on the car.
  Private names carry a _step_ prefix: BigButton and its subclasses already use _label (the text widget), _param and
  _params, and overwriting _label crashed the comma 4 UI at boot."""

  def __init__(self, text: str, param: str, values: tuple[int, ...] | Callable[[], tuple[int, ...]], default: int,
               label: Callable[[int], str], description: str, on_change: Callable[[], None] | None = None):
    super().__init__(text, "", description=description)
    self._step_param, self._step_values, self._step_default, self._step_label = param, values, default, label
    self._step_on_change = on_change
    self._step_params = Params()
    self.refresh()

  def _current(self) -> int:
    try:
      return int(self._step_params.get(self._step_param, return_default=True))
    except (TypeError, ValueError):
      return self._step_default

  def _values(self) -> tuple[int, ...]:
    return self._step_values() if callable(self._step_values) else self._step_values

  def refresh(self):
    self.set_value(self._step_label(self._current()))

  def _handle_mouse_release(self, mouse_pos):
    super()._handle_mouse_release(mouse_pos)
    values = self._values()
    cur = self._current()
    nxt = next((v for v in values if v > cur), values[0])
    self._step_params.put(self._step_param, nxt, block=True)  # on_change may read it back
    self.set_value(self._step_label(nxt))
    if self._step_on_change:
      self._step_on_change()

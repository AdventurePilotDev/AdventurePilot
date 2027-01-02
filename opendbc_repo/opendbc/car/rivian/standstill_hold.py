"""Keep the brake on at a stop until openpilot clearly asks to move off.

openpilot decides between "stay stopped" and "go" with one threshold: the planned acceleration below 0.1 m/s^2 means
stop (drive_helpers.should_stop). Since upstream started taking the lead car's future path from the driving model
(commaai #39445, "long mpc: use model predicted lead traj"), the plan behind a stopped car can sit right on that
threshold: the model often predicts the car ahead will pull away, so the planner asks for about +0.1 m/s^2 while the
radar still sees the car stationary. The decision then flips about twice a second and the request swings between the
stop hold (-0.2) and a small push (+0.1 to +0.17), which the driver feels as the truck nudging forward. Seen on route
4440a486580ed7c6/00000108--aebbe70d47 segment 23: 51 flips in about 19 s stopped 5 m behind a stationary car. Other
brands are covered by their car's own standstill hold (cruiseState.standstill keeps openpilot in "stopping"); the
Rivian's (VDM_AdasVehicleHoldStatus) did not engage, so nothing else held openpilot still.

Once the truck is stopped and openpilot is in "stopping", this holds the stop request until openpilot asks for a real
move-off: at least RELEASE_ACCEL for RELEASE_FRAMES frames in a row. It never asks for less braking than openpilot does,
and it lets go at once when long control is not allowed (brake, gas, disengage) or the truck is moving.

With the driving model in charge of the speed, a real launch does not ask for much at once: it creeps up from 0.05 m/s^2
and can sit at 0.12 to 0.23 for a second or more, no higher than the chatter above, so the request alone cannot tell
the two apart. The car ahead can: in the chatter it was stationary. So when the radar sees the lead moving, openpilot's own
"go" is enough to let go.

A tap on the accelerator makes the planner start over, and it says "stopping" again for a few frames. That is not a new
stop, so the hold stays off for TAP_GRACE_FRAMES after the pedal is released.
"""
from opendbc.car import structs

LongCtrlState = structs.CarControl.Actuators.LongControlState

# The chatter peaked at +0.17 m/s^2 on the route above; real move-offs ask for 0.5 to 1+ m/s^2.
RELEASE_ACCEL = 0.25  # m/s^2
# 0.2 s at 100 Hz. Short "go" spells in the chatter lasted 0.05 to 0.7 s but stayed below RELEASE_ACCEL anyway.
RELEASE_FRAMES = 20
# The radar lead is pulling away: faster than this, with openpilot in "go", for LEAD_MOVING_FRAMES frames in a row.
LEAD_MOVING_SPEED = 0.5  # m/s
LEAD_MOVING_FRAMES = 10  # 0.1 s
# The planner's restart after a tap lasted up to 0.1 s of "stopping" on the drives checked.
TAP_GRACE_FRAMES = 50  # 0.5 s
# Moving faster than this is no longer a stop (the planner's own stop test uses 0.3 m/s): let go of the hold.
MOVING_SPEED = 0.3  # m/s


class StandstillHold:
  def __init__(self, stop_accel: float):
    self.stop_accel = stop_accel
    self.active = False
    self.go_frames = 0
    self.lead_frames = 0
    self.tap_grace_frames = 0

  def reset(self) -> None:
    self.active = False
    self.go_frames = 0
    self.lead_frames = 0

  def update(self, accel: float, long_control_state, standstill: bool, v_ego: float, long_allowed: bool,
             gas_pressed: bool = False, brake_pressed: bool = False, radar_lead_speed: float = 0.0) -> float:
    """Returns the acceleration to send, given what openpilot asks for this frame. radar_lead_speed is 0 without a radar lead."""
    if brake_pressed:
      self.tap_grace_frames = 0
    elif gas_pressed:
      self.tap_grace_frames = TAP_GRACE_FRAMES
    elif self.tap_grace_frames > 0:
      self.tap_grace_frames -= 1

    if not long_allowed or abs(v_ego) > MOVING_SPEED:
      self.reset()
      return accel

    if standstill and long_control_state == LongCtrlState.stopping and self.tap_grace_frames == 0:
      self.active = True
    if not self.active:
      return accel

    if long_control_state == LongCtrlState.pid and accel >= RELEASE_ACCEL:
      self.go_frames += 1
    else:
      self.go_frames = 0
    if long_control_state == LongCtrlState.pid and accel > 0.0 and radar_lead_speed > LEAD_MOVING_SPEED:
      self.lead_frames += 1
    else:
      self.lead_frames = 0
    if self.go_frames >= RELEASE_FRAMES or self.lead_frames >= LEAD_MOVING_FRAMES:
      self.reset()
      return accel

    # never brake less than the stop hold, but keep any harder braking openpilot asks for
    return min(accel, self.stop_accel)

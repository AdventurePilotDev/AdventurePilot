# AdventurePilot dev and dev-a: what's new (mid-December 2026)

This update covers everything that has reached `dev` and `dev-a` since the 5 December update, including
the sunnypilot and openpilot sync of 9 December.

The biggest change is ours: **`dev` and `dev-a` are now the same software, and it works with every
Rivian harness.**

## One branch for every harness

- `dev` and `dev-a` now carry identical code. Use either one, whichever harness you have.
- At the start of each drive the car checks for the angle harness and sets itself up to match:
  - **comma harness only:** torque steering, exactly as `dev` did before.
  - **Longitudinal harness:** torque steering and openpilot longitudinal, as before.
  - **Angle harness:** angle and torque steering, as `dev-a` did before.
- Before, `dev-a` only drove with the angle harness; with any other harness it fell back to dashcam
  mode. That fallback is gone.
- If the angle harness does not announce itself at the start of a drive, that drive runs like a truck
  without it: torque steering, and no steering-mode wheel icon on the comma 3 / 3X. On a truck with the
  angle harness, a missing icon is the sign. If it keeps happening, please send the route ID.
- Tested on the bench with all three harnesses (comma, longitudinal, angle) and driven on the angle
  harness before release. With only the comma harness it has been tested on the bench but not yet on
  the road. If you drive with just the comma harness, please send a route ID and say how it went.

Guide: [Rivian Angle / Torque Steering](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-angle-torque-steering.md#7-one-branch-for-every-harness)

## New: speed that matches GPS

These apply when openpilot controls the speed.

- **Live Learning Speed Correction** (Settings > Cruise, or Sunnylink; off by default). Wheel speed
  drifts with tire size, wear and pressure. With this on, the car learns how far its wheel speed is from
  GPS while cruising and aims your set speed at the GPS figure. With Always Display True Speed on, the
  comma 3 / 3X speedometer is corrected the same way.
  Guide: [Live Learning Speed Correction](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/live-speed-correction.md)
- **GPS / WHEEL badge** beside the true speed on the comma 3 / 3X: green GPS when GPS confirms the speed
  shown, gray WHEEL when it does not. Display only.
  Guide: [GPS / WHEEL Speed Badge](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/speed-badge.md)
- **Rivian: the stalk sets the speed on screen.** With Always Display True Speed on (comma 3 / 3X), a
  tap down on the stalk now sets cruise to the number on the comma's screen, not the dash cluster's
  slightly higher figure, so the car no longer speeds up after the tap.
  Guide: [Stalk Sets the Speed Shown on Screen](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-set-speed-snap.md)

## New: Rivian cruise speed buttons

- **A short press acts when you let go.** Holding the button for a long press no longer shows a stray
  1 mph bump before jumping to the round number.
- **Rivian: Cruise Button Offset** (Settings > Cruise, or Sunnylink's Rivian section; default 0). Shifts
  the round numbers a long press lands on: set it to 3 and a long press lands on 63, 68, 73 instead of 65,
  70, 75.

Guide: [Rivian: Cruise Speed Buttons](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-cruise-buttons.md)

## New: Custom Lead Sensitivity

When openpilot controls the speed: a new switch (Settings > Cruise, or Sunnylink; off by default) that
lets the car pick up a radar-confirmed car ahead sooner, keeps following the same car steadily, and stops
a parked car, pole or guardrail being mistaken for a stopped car ahead (a cause of phantom braking).
Thanks to pmalekian, who built it and brought it to AdventurePilot.

Guide: [Custom Lead Sensitivity](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/custom-lead-sensitivity.md)

## New: OSM maps for just the area around you

Settings > OSM > Map Area > **Around Me** downloads only the maps within a distance you choose (50 to
800 km, or 25 to 500 miles) of where the car last had GPS, instead of a whole country. 250 km around
Calgary is about 47 MB, against 1.4 GB for Canada. The old maps are only replaced once the whole new
area has arrived, so a failed download leaves you with the maps you had.

Guide: [OSM Maps: Download Only the Area Around You](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/osm-map-area.md)

## Rivian: no more nudging forward at a stop

Stopped behind a car with openpilot controlling the speed, the truck no longer eases off the brake and
pushes forward every second or so. It stays on the brake until openpilot clearly asks to move off. This
started with the 26 November upstream sync, and this fixes it.

## Angle harness

- **A new wheel icon on the comma 3 / 3X,** drawn like the comma 4's: it turns with the steering wheel,
  glows green (angle) or blue (torque) while engaged, fades to white when you take over, and dims when
  disengaged. Tap it to switch modes, as before.
- **A more patient hand-back** when you let go of the wheel: a light resting hand still counts, and the
  car waits a full second with no hand before going back to angle steering, and not beyond 25 degrees
  of wheel angle.
- **Steers with what it has learned** about the truck's steer ratio and stiffness, and responds a little
  sooner into a corner. The safety limits are unchanged.
- **A calm wheel at crawling speed:** below about 7 mph, while the path ahead is straight, the steering
  holds still instead of following the model's small wobbles. Stopping behind a car no longer leaves
  the wheel turned, and pulling away no longer swings it side to side.

Guide: [Rivian Angle / Torque Steering](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-angle-torque-steering.md)

## Lane Centering and Blendful: one or the other

Both pull the car toward the middle of the lane, and running them together double-corrects. Turning one
on now turns the other off, on the device and in Sunnylink.

## Fixes

- **Settings survive a drive where the car was not recognized.** If the car did not answer openpilot's
  identification at start-up, openpilot longitudinal and many cruise settings (Resume, Following Distance
  Offset, Stop Distance, ICBM, Smart Cruise Control, Curve Speed Control and others) were quietly
  deleted. They are now kept. This applies to every car brand.
- **Settings screens no longer freeze** after one bad setting, and the Sunnylink page notices changes
  made on the device.
- **Parked-only settings can no longer be changed from Sunnylink while driving.**
- **A big custom driving model loads even when memory is tight,** instead of failing with "Cannot
  allocate memory" on a drive started soon after another.
- **Jetlink:** the Models screen no longer says the big model failed while Jetlink has it driving.

## From openpilot and sunnypilot

- **Rivian Gen 1 can try openpilot longitudinal without the longitudinal harness** (from upstream). It
  is still a development option (openpilot Longitudinal Control (Alpha), off by default). Without the
  harness there is no radar, no blind-spot data and no steering-wheel speed buttons, and it has not been
  driven on a comma-harness-only truck yet. Gen 2 still needs the longitudinal harness.
- **Torque steering controller:** the newer version (v1) of the torque steering controller is now the
  default for every car that steers with torque, the Rivian included. Before, everyone was kept on the
  older version (v0). If you turned on Enforce Torque Lateral Control and chose v0 yourself, your choice
  is kept. If the steering feels different after the update, this is the likely reason.
- Many smaller fixes and improvements.

## After updating

- If a new setting does not appear after the update, reboot the device once more.
- If something looks wrong, please send the route ID along with a short description of what happened
  and when.

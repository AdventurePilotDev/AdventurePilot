# AdventurePilot dev and dev-a: what's new (December 2026)

This update brings `dev` (torque steering) and `dev-a` (angle steering, needs the angle harness) up to
the latest sunnypilot and openpilot (synced 26 November 2026), and adds two new AdventurePilot
features. It covers everything that has reached `dev` and `dev-a` since 31 October 2026.

The biggest change comes from upstream: **Experimental Mode is gone, and the driving model now always
controls the speed.** If you prefer the old Chill behaviour, see Use Legacy (Chill) Speed Control
below.

## Installing: dev and dev-a are now prebuilt

- `dev` and `dev-a` are now built for you by the build service, like `stg` and `rel`. The first start
  after an update no longer compiles the software on the device, so it is much quicker.
- The source code now lives on `dev-src` and `dev-a-src`. Do not point a device at those: they are
  for developers and are not built for the device.
- The branch switcher on the device now also lists `dev-a` and the other prebuilt branches under
  **Prebuilt Branches**.
- New changes are tested on a bench device (a comma 3X replaying recorded Rivian drives through the
  real safety code) and on the road before they reach `dev` / `dev-a`.

## From openpilot and sunnypilot: how the car manages speed

These apply when openpilot controls the speed (on a Rivian, with the longitudinal or angle harness).

- **No more Experimental Mode switch.** The driving model now always decides the speed, as
  Experimental Mode did. It slows for stop lights, stop signs, bends and slower traffic on its own.
- **Dynamic Experimental Control is retired.** We kept it in October, but with Experimental Mode gone
  there is nothing left for it to switch, so it has been removed, as it was upstream.
- **Driving personality now affects acceleration.** On Standard and Aggressive, the model's
  acceleration gets a boost, so the car picks up more readily. sunnypilot's separate Acceleration
  Boost setting has been removed upstream in favour of this.
- **Initial Max Speed.** A new setting (comma 3 / 3X: Settings > Toggles) chooses the max speed set when you engage.
  If you are already driving faster, your current speed is used.

## New: Use Legacy (Chill) Speed Control (dev and dev-a)

Brings back the old Chill way of holding your set speed: cruise holds the set speed and slows only for
a car ahead, instead of the model slowing below it. Off by default, so nothing changes until you turn
it on.

- Change it in **Settings > Cruise** (comma 4: **Settings > Driving**) or on Sunnylink, while parked.
- **Switch while driving** above 20 mph (30 km/h): tap the MAX box once on a comma 3 / 3X, or tap the
  top-left corner and then tap the MAX box while it shows on a comma 4.
- While it is on, the set speed shows **light blue** (and on a comma 4, the distance bars too).
- With it on, the car **will not stop for red lights or stop signs**. Curve Speed Control, Smart
  Cruise Control and Speed Limit Assist still slow the car.

Guide: [Use Legacy (Chill) Speed Control](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/legacy-chill-speed-control.md)

## New: Jetlink, the big driving model on a computer or phone (dev and dev-a)

Jetlink runs comma's big driving model on an NVIDIA Jetson, an Apple silicon Mac or an iPhone plugged
into the comma 3X or comma 4, with the comma's own small model ready to take over. It was on the
experimental `devj` / `devj-a` branches since 17 November and is now on `dev` and `dev-a`. Off unless
you turn it on (Settings > Models > Jetlink, while parked). Still experimental.

Thanks to Nimijneb, who brought Jetlink to AdventurePilot, and to zoompilot, who built it.

Guide: [Jetlink](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/jetlink.md)

## Angle steering only (dev-a)

- **Steadier wheel when creeping or stopping.** Recent driving models swing their steering request
  back and forth at walking pace, and the wheel followed it, by up to 160 degrees, pulling away from or
  rolling into a stop. The car's own low-speed smoothing now applies on the sunnypilot model path too,
  so the wheel stays calm at crawling speeds (the smoothing fades out by about 18 mph).
- The steering-mode wheel icon (green for angle, blue for torque; tap to switch) stays at the top of
  the comma 3 / 3X screen. Upstream removed that spot along with Experimental Mode, and we put it back.

## Also from openpilot and sunnypilot

- Newer driving models (the Cheddar series and others) and an updated model catalog. Model downloads
  now resume where they stopped, and retry from there after a failure.
- MADS now pauses steering if you are already holding the brake when it engages.
- Location now comes from a new GPS fusion, replacing the old live location filter.
- Blendful (Alpha), under Settings > Models: an optional gentle nudge toward the lane centre on top of
  the model's own steering. Needs a non-default model.
- comma 4: navigation (alpha) under developer settings.
- Notifications for offroad alerts, a new graphics library behind the on-screen display, and many
  smaller fixes.

## Fixed before release

Testing this update on the bench and on the road caught several ways the on-screen display could
crash at the start of a drive (so openpilot could not engage). All are fixed in this release, and a
new automatic test now catches the most common cause.

## After updating

- If a new setting does not appear after the update, reboot the device once more.
- If something looks wrong, please send the route ID along with a short description of what happened
  and when.

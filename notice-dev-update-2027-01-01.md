# AdventurePilot dev: what's new (1 January 2027)

This update covers everything that has reached `dev` since the update of 20 December, from version
2027.01.01-129. It is not on `stg` or `rel` yet. `dev-a` is retired: `dev` works with every Rivian harness.

## Rivian: pulls away sooner behind a departing car

For Rivian trucks where openpilot controls the speed.

Stopped behind a car, the truck was slow to follow and often needed a tap on the accelerator. It now lets
go of the brake as soon as openpilot decides to go and the radar sees the car ahead moving.

- A short tap on the accelerator no longer brings the brake back for a moment.
- First in line at a light, with no car ahead, it should feel the same as before.
- If the driving model itself hesitates, the truck still waits.

Tried on five drives on a comma 3X before release. On the last two, on the Standard personality, all six
starts behind a car needed no accelerator.

## New: tap to pause Speed Limit Assist

For Rivian trucks where openpilot controls the speed, with **Speed Limit** set to **Assist**. One tap
pauses Assist, and another resumes it.

- **comma 3 / 3X:** tap the speed limit sign, or the SLA badge under it.
- **comma 4:** tap the new SLA badge at the top right of the camera view. This has not been tried on a
  real comma 4 yet, so please say how it goes.
- The badge is green **SLA** when Assist is on and amber **SLA OFF** when it is paused.
- While it is paused, the truck drives at your own set speed. On the comma harness that is the stalk
  speed, which can be above the limit.
- Every drive starts with Assist on again.

Guide: [Rivian Speed Limit Assist: Pausing it for a drive](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-speed-limit-assist.md#pausing-it-for-a-drive)

## Jetlink: no more 800 MB download

With Jetlink on and no chestnut board fitted, picking a big model no longer makes the comma download its
own copy of about 800 MB, which it never used. **Clear model cache** also removes a copy it downloaded
earlier, and keeps your pick. If you fit a chestnut later, pick the big model again.

Guide: [Jetlink](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/jetlink.md)

## Always-Torque Below Speed in km/h

For Rivian trucks with the angle harness. On a metric device, Sunnylink now shows **Rivian: Always-Torque
Below Speed** in km/h. Your saved value is converted once, at the start of the next drive (20 mph becomes
32 km/h), and the truck switches to torque at the same road speed as before. After changing units, check
the value in Sunnylink once you have driven.

Guide: [Rivian Angle / Torque Steering](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-angle-torque-steering.md#2-settings-option-rivian-always-torque-below-speed)

## After updating

- Reboot the device once more after the update, so the new settings register.
- If something looks wrong, please send the route ID along with a short description of what happened
  and when.

# AdventurePilot dev and dev-a: what's new (20 December 2026)

This update covers everything that has reached `dev` and `dev-a` since the update of 17 December. As
before, `dev` and `dev-a` carry the same code and work with every Rivian harness.

## Rivian comma harness: the speed limit sets the cruising speed

For Rivian trucks on the comma harness without the longitudinal kit, with **Speed Limit = Assist**.

Until now the set speed on the comma harness was fixed at 90 mph. Assist held you at the limit plus
offset while it had a limit, but where there was none the truck headed for 90. In one tester's drive
it reached 82 mph in a 65 zone. Now:

- **With a limit, the truck cruises at the limit plus offset,** up or down as the limit changes, with
  no need to touch the stalk.
- **With no limit, it falls back to the stalk speed:** engaging sets your current speed, a stalk-down
  tap raises it to your current speed, and Resume restores the last one.
- **To override a wrong limit,** speed up and tap the stalk down. Assist steps aside until the next new
  limit.
- **New: Maximum Cruise Speed** (off by default) sets a top speed, for example when towing. Assist still
  follows the limits, but never above it. comma 3 / 3X: Settings > Cruise; Sunnylink: Vehicle > Rivian.
  It is in km/h or mph, whichever your device shows.

Trucks with the longitudinal kit or the angle harness are unchanged. A tester drove this build: the
truck held the limit plus offset within about 1 mph, from 45 mph roads up to 65 mph highway.

Guide: [Rivian Speed Limit Assist: On the comma harness](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-speed-limit-assist.md#on-the-comma-harness)

## Speed Limit Assist holds the last limit for 5 km

For every Rivian using Assist. When the map and the camera both lose the limit, Assist now keeps the
last one for 5 km (about 3 miles) instead of 10 seconds. On highways both often drop out for a mile or
two. With the longitudinal kit or the angle harness, holding the limit can never take you above your
own set speed; on the comma harness the truck keeps cruising at the last limit plus offset. A tester's
drive with this build had 90 seconds with no limit at 70 mph, and Assist held the speed throughout.

Guide: [Rivian Speed Limit Assist](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-speed-limit-assist.md)

## New: Rivian Steering Tune

For Rivian trucks on torque steering (no angle box). Stock by default. Thanks to Rawsignal, who built it.

A choice of steering limits under **Show Advanced Controls**: **Stock**, **Highway** (more torque at
highway speed for fast curves, unchanged below about 30 mph), **Aggressive** (more torque at every
speed, faster changes, low-speed smoothing) or **Custom**. Every choice stays within limits the panda
enforces. comma 3 / 3X: Settings > Steering > Rivian: Steering Tune; Sunnylink: Steering. Change it
parked; it applies on the next drive.

Guide: [Rivian Steering Tune](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-steering-tune.md)

## Jetlink v0.11.1

- **The comma downloads the picked big model itself,** parked or driving, so a model picked in the
  driveway can be ready by the next drive. It uses Wi-Fi when there is one and **cellular otherwise**.
  A future update, in testing now, will skip downloading the big model to the comma when it isn't needed there, to save space on the device. It will be released after more testing.
- **Models with extra inputs work,** such as the Behavior Conditioning Model. A model Jetlink cannot
  feed stays on the small model, with the reason on screen.
- Update the phone app or the computer's Jetlink to v0.11 as well.

Guide: [Jetlink](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/jetlink.md)

## Fixed: a red screen after engaging with the seatbelt unlatched

Thanks to Rawsignal. Pressing the stalk down to engage while openpilot could not (for example with the
seatbelt unlatched), then fixing the cause while driving, could end in a red "Controls Mismatch"
screen a couple of seconds later. Now steering stays off until you engage again.

## Small fixes

- Sunnylink showed **Rivian: Always-Torque Below Speed** as km/h on metric devices, but the number was
  always mph. It is now labeled mph. Showing it in km/h in Sunnylink for metric devices is planned for a
  later update; the comma 3 / 3X settings page already shows it in km/h.

## After updating

- New settings (Maximum Cruise Speed, Steering Tune) only appear after one more reboot.
- If something looks wrong, please send the route ID along with a short description of what happened
  and when.

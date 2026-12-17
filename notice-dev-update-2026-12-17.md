# AdventurePilot dev and dev-a: what's new (17 December 2026)

This update covers everything that has reached `dev` and `dev-a` since the mid-December update of
14 December. As before, `dev` and `dev-a` carry the same code and work with every Rivian harness.

## New: Rivian Speed Limit Assist

For Rivian trucks where openpilot controls the speed (longitudinal or angle harness).

Set **Speed Limit** to **Assist** (comma 3 / 3X: Settings > Cruise > Speed Limit; comma 4: Sunnylink,
Cruise > Speed Limits). The truck then stays at or below the speed limit plus your offset.

- **It never sets your cruise speed.** You choose your set speed as usual, and Assist only holds you
  below it. It never takes you above your set speed.
- **It slows before a lower limit.** With map data, it starts easing off early, so the truck reaches
  the new limit at the sign.
- **It uses the truck's camera.** The speed limit the truck reads from signs and shows on the dash is
  now available to openpilot, alongside OpenStreetMap. Yellow "recommended speed" signs, which the
  camera reports like a real limit, are ignored unless the map agrees.
- **Step it aside** by changing your set speed in any way (buttons, stalk, Resume). Assist then stops
  holding you down until the next new limit. Use this when the map or the camera is wrong.
- **On the comma 3 / 3X screen:** an **ADJUSTED** box under MAX shows the speed Assist is holding you
  to, and a green **SLA** badge under the speed limit sign shows that Assist is selected.

Map speed limits come from OpenStreetMap, which is often wrong or missing. You remain responsible for
your speed.

Guide: [Rivian Speed Limit Assist](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-speed-limit-assist.md)

## New: custom speed limit offsets (any car)

**Speed Limit Offset** has a new choice, **Custom**: you set the speed to drive at for each common
limit, from the limit itself up to 20 % above it. Set it on the comma 3 / 3X under Speed Limit > Offset
> Customize Offsets, or in Sunnylink under Cruise > Speed Limits.

Guide: [Rivian Speed Limit Assist: Custom offsets](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-speed-limit-assist.md#custom-offsets)

## New: Model Speed Boost

For any car where openpilot controls the speed. Off by default. Thanks to Rawsignal, who built it.

On an open road with no car ahead, the driving model often settles a little below your set speed.
Model Speed Boost makes it cruise **+5 to +20 %** faster than it would on its own.

- **The model still drives.** It still chooses every slowdown, for curves, lights, stops and traffic.
  Your set speed is still the maximum, and Speed Limit Assist and the curve controls still cap the speed.
- **It builds up gently,** eases off ahead of curves and slowdowns, and drops at once for a stop or a
  car ahead.
- **It works only between a minimum and a maximum speed** that you can set (default 20 to 80 mph, 32 to
  129 km/h).
- **Where to find it:** comma 3 / 3X: Settings > Cruise; comma 4: Settings > Driving; or Sunnylink,
  Cruise. It can be changed while driving. It is not available with Legacy (Chill) Speed Control on.

Guide: [Model Speed Boost](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/model-speed-boost.md)

## Jetlink

- **The big model loads again.** With the 14 December update, Jetlink connected but the big model never
  took over: the comma stayed on the small model. This is fixed. Jetlink is updated to zoompilot's
  fix.
- **Blendful now works while the big model drives.** Before, its lane-line nudge was silently skipped
  whenever the big model was driving.

Guide: [Jetlink](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/jetlink.md)

## Angle harness: a smoother wheel at crawling speed

The calm wheel at crawling speed from the last update could hold the wheel slightly off center through
a whole stop, then let go all at once when pulling away. On one drive, the wheel swung about 30
degrees in under a second at 7 to 10 mph. Now, below about 7 mph:

- slowing down, the wheel settles on where it had been pointing, not on one moment of a wobble;
- creeping, it slowly follows the path ahead;
- stopped, it stays still;
- pulling away, it hands back to the model gradually over about 2 seconds (half a second when turning
  from a stop).

On recorded drives, the swing when pulling away was roughly halved, and turns from a stop are
unchanged.

Guide: [Rivian Angle / Torque Steering](https://github.com/AdventurePilotDev/AdventurePilot/blob/instructions/rivian-angle-torque-steering.md#6-learned-steering-sooner-response-and-a-calm-wheel-at-crawling-speed)

## Speed limit changes for every car

These come with Speed Limit Assist but apply to every car's speed limit display, warnings and Assist:

- **A speed limit under 5 mph (8 km/h)** from the map or the camera is treated as no limit, so a bad
  map value cannot slow the car to a crawl.
- **Limit plus offset is rounded down** to a whole km/h or mph (35 mph + 10 % drives at 38).
- **Map limits are dropped after about 10 seconds without GPS.** A timing bug had let an old GPS
  position keep a map limit alive.

## After updating

- There are 32 new custom offset settings, and some new settings only appear after one more reboot.
- If something looks wrong, please send the route ID along with a short description of what happened
  and when.

# Model Speed Boost

**Applies to:** any car where openpilot controls the speed (openpilot longitudinal). On a Rivian R1T / R1S that means the xnor longitudinal harness or the xnor Extreme (angle) harness, both from xnor.shop; a Gen 1 truck can also use it on the comma harness, with **sunnypilot Longitudinal Control (Alpha)** turned on. Developed and driven on the Rivian.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since 17 December 2026, and on `stg` and `rel` since 29 December 2026.

**Menu location:**
- comma 3 / 3X: **Settings > Cruise > Model Speed Boost**, right under Use Legacy (Chill) Speed Control.
- comma 4: **Settings > Driving > model speed boost**, a button that steps to the next preset each time you tap it.
- Sunnylink: **Cruise > Model Speed Boost**.

Off by default. Thanks to Rawsignal, who built it.

---

## What it does

Without a car ahead, the driving model often settles a little below your set speed, even on an open road. Model Speed Boost makes it cruise a set percentage faster than it would on its own.

- **The model still drives.** It still chooses the speed and every slowdown: for curves, lights, stop signs, traffic. The boost only lifts its steady cruising speed.
- **Your set speed is still the maximum.** The boost never takes you past it, and Speed Limit Assist, Smart Cruise Control and Curve Speed Control still cap the speed as before.
- **Choose how much:** Off, +5 %, +10 %, +15 % or +20 %.

For example, with the boost at +10 % and the model cruising at 50 mph on its own, the truck settles at 55 mph, as long as your set speed is at least 55.

## When it boosts, and when it lets go

- **It builds up gently.** It starts only once the model has reached its own cruising speed, so pulling away feels the same as before. It then adds speed over a few seconds.
- **Only between a minimum and a maximum speed** that you can set (below). Defaults: 20 to 80 mph (32 to 129 km/h).
- **It eases off ahead of time** for things the model plans for: a curve or a slowdown in the path ahead, Curve Speed Control acting, a turn signal, slowing below the minimum speed, or you lowering the boost. It is gone by the time you reach the curve or slowdown.
- **It drops at once** for a stop, for hard braking by the model, and for a car ahead that you are following or closing in on.
- **It follows the model up.** If the model itself wants to go faster than the boosted speed for a couple of seconds, the boost starts from that new speed.

## Settings

| Setting | Options | Default |
|---|---|---|
| Model Speed Boost | Off, +5 %, +10 %, +15 %, +20 % | Off |
| Speed Boost: Minimum Speed | 0 to 60 mph, in steps of 5 | 20 mph (32 km/h) |
| Speed Boost: Maximum Speed | 30 to 100 mph, in steps of 5 | 80 mph (129 km/h) |

- The minimum and maximum speed settings appear only while the boost is on. They show in km/h when the device is set to metric.
- **Minimum Speed:** no boost below it. The boost eases off as you slow past it.
- **Maximum Speed:** the boosted speed never goes past it. Near the top, the truck settles at the maximum instead of going back and forth. If the model on its own goes faster than the maximum, the boost eases off.
- All three can be changed while driving. The change takes effect within half a second.
- On the comma 4 each setting is a button: tap it to step to the next value.

## Requirements

- openpilot must control the speed (openpilot longitudinal). The setting is unavailable without it.
- **Use Legacy (Chill) Speed Control must be off.** In legacy mode cruise holds your set speed anyway, so the setting is hidden and the boost does nothing.

## Things to keep in mind

- This assists you; it does not replace attention. Be ready to take over.
- When it is boosting, the truck is going faster than the model would have chosen. The boost is shed before braking, and in tests on recorded hard-braking and stopping events the peak braking and stopping position did not change. Stops behind another car ended a little closer, though: the median gap went from about 2.0 s to 1.8 s.
- It does not change how the truck behaves behind a car ahead. With a car ahead, following that car takes over, as before.
- If the truck seems slower than you expect on an open road with the boost on, check that the speed is between the minimum and maximum settings and that Legacy (Chill) Speed Control is off.
- If something looks wrong, please send the route ID with a short description of what happened and when.

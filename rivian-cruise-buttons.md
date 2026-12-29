# Rivian: Cruise Speed Buttons

**Applies to:** Rivian R1T / R1S. Rivian-only. Needs openpilot longitudinal control with the xnor longitudinal harness or the xnor Extreme (angle) harness, both from xnor.shop. On the comma harness openpilot cannot see these buttons.

Two changes to the steering-wheel speed buttons (right click = faster, left click = slower).

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since the mid-December 2026 update, and on `stg` and `rel` since 29 December 2026.

---

## Short press acts on release

A quick tap now changes the set speed when you let go of the button, not when you press it.

Before, every press added one the moment it went down. Holding the button for a long press therefore first showed a 1 mph (or 1 km/h) bump on screen, then jumped to the round number. The set speed still ended in the right place, but the stray bump looked like a mistake. Now releasing decides it: a press that never became a long press is a single step of 1 mph (or 1 km/h); a press that did is only the long press. Holding still repeats the long press about every two thirds of a second.

There is no setting for this; it is how the buttons work now.

---

## Rivian: Cruise Button Offset

A long press snaps the set speed to a round number: multiples of 5 mph, or 10 km/h. If you would rather sit on 73 than 75, the offset shifts that grid.

1. Park the car. The setting can only be changed while parked (OffRoad).
2. Open the **Cruise** menu on a comma 3 / 3X, or the **Rivian** section of the **Vehicle** page in Sunnylink. On a comma 4 use Sunnylink.
3. Set **Rivian: Cruise Button Offset** from 0 to 6. 0, the default, keeps the plain round numbers.

| Offset | Long press lands on (mph) | Long press lands on (km/h) |
| :---- | :---- | :---- |
| 0 | 60, 65, 70, 75 | 90, 100, 110, 120 |
| 1 | 61, 66, 71, 76 | 91, 101, 111, 121 |
| 3 | 58, 63, 68, 73 | 93, 103, 113, 123 |
| 4 | 59, 64, 69, 74 | 94, 104, 114, 124 |
| 6 | (same as 1) | 96, 106, 116, 126 |

In mph only 1 to 4 make a difference (5 is the same as 0, 6 the same as 1). In km/h all of 1 to 6 do. Short presses are not affected: they always step by one.

The new value takes effect after changing from OffRoad to OnRoad, and it is kept through a drive where the car was not recognized.

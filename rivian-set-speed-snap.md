# Rivian: Stalk Sets the Speed Shown on Screen

**Applies to:** Rivian R1T / R1S. Rivian-only. Needs openpilot longitudinal control: the xnor longitudinal harness or the xnor Extreme (angle) harness, both from xnor.shop. From the 20 December 2026 update a Gen 1 truck can also use it on the comma harness, with **sunnypilot Longitudinal Control (Alpha)** turned on. Matters on a comma 3 / 3X with **Speedometer: Always Display True Speed** turned on.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since the mid-December 2026 update, and on `stg` and `rel` since 29 December 2026.

---

## What it does

Tapping the cruise stalk down sets cruise to your current speed. That "current speed" is now the number on the comma's speedometer, not the dash cluster's.

The Rivian cluster reads a little high, as most cars do. With **Always Display True Speed** on, the comma shows the true speed instead, and before this change the stalk still set the cluster's figure, so a tap at 70 on screen could set cruise to 72 and the car sped up after the tap. Now the set speed lands on exactly what you see.

| Always Display True Speed | Live Learning Speed Correction | Speed the stalk uses |
| :---- | :---- | :---- |
| Off | Either | Dash cluster speed (as before) |
| On | Off | True (wheel) speed, as shown |
| On | On | Corrected true speed, as shown |

The same speed is used while cruise is off, when the set speed quietly follows your current speed ready for engaging.

---

## Things to keep in mind

- **No setting of its own.** It follows **Always Display True Speed** (Visuals menu) and [Live Learning Speed Correction](live-speed-correction.md). Changing either while parked takes effect within about a second.
- **comma 4:** its speedometer always shows the cluster speed, so the stalk keeps using the cluster speed there too.
- **A tap never lowers the set speed.** If 75 is set and you are doing 60, a tap down keeps 75, as before.
- The [GPS / WHEEL Speed Badge](speed-badge.md) shows whether the number you are setting is confirmed by GPS.

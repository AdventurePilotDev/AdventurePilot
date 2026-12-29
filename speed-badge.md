# GPS / WHEEL Speed Badge

**Applies to:** any car, on a comma 3 / 3X. Only useful with **Speedometer: Always Display True Speed** turned on. Not shown on the comma 4, which always displays the dash cluster's speed.

When the speedometer shows the true speed rather than the dash cluster's, a small badge beside the number tells you whether that speed is currently confirmed by GPS.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since the mid-December 2026 update, and on `stg` and `rel` since 29 December 2026.

---

## What the badge means

| Badge | Meaning |
| :---- | :---- |
| Green **GPS** | GPS is healthy and agrees with the speed shown. |
| Solid gray **WHEEL** | GPS is healthy but disagrees: the speed shown comes from the wheels and differs from GPS. This is what a tire size or pressure change looks like, or [Live Learning Speed Correction](live-speed-correction.md) still settling. |
| Gray outline **WHEEL** | No usable GPS to check against (poor sky view, no fix yet, or below about 10 km/h / 6 mph). The speed is wheel-derived and unverified. |
| No badge | The speedometer is hidden, or it is showing the cluster speed, so there is nothing to confirm. |

The badge is deliberately calm. It waits for a change to persist before switching, holds the last good GPS reading through brief accuracy dropouts, and needs the speed to drift a little further before giving up green than it needed to earn it. Expect more gray on hilly, wooded or built-up roads: GPS genuinely gets worse there.

---

## Turning it on

In the device's **Visuals** menu (or the **Visuals** page in Sunnylink) the speedometer settings now depend on each other:

1. **Speedometer: Hide from Onroad Screen** must be off.
2. **Speedometer: Always Display True Speed** must be on.
3. **Speedometer: Display Speed Badge** then shows the badge. It is on by default.

---

## Tuning

A **Speed Badge Tuning** button in Visuals (and a sub-page in Sunnylink) has four settings for roads that suit different numbers. Speeds are shown in your units.

| Setting | Default | Raise it to |
| :---- | :---- | :---- |
| GPS Accuracy Gate | 1.5 m/s (about 5.4 km/h / 3.4 mph) | trust GPS more readily, if green rarely appears |
| GPS Match Tolerance | 1.0 km/h (about 0.6 mph) | call a wider gap a match, for fewer gray flips |
| Stability (Debounce) | 1.5 s | calm the badge on bendy roads, at the cost of slower reaction |
| GPS Hold | 5.0 s | ride through longer GPS dropouts; 0 turns the hold off |

---

## Things to keep in mind

- **Display only.** The badge never changes how the car drives.
- **New settings need one reboot** after updating, or the new Visuals controls will not appear.

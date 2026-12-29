# Rivian Steering Tune

**Applies to:** Rivian R1T / R1S on torque steering: the comma harness or the longitudinal harness, without the xnor Extreme (angle) harness. Hidden on trucks that have it.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since 20 December 2026, and on `stg` and `rel` since 29 December 2026.

**Menu location:** turn on **Show Advanced Controls** first, then:
- comma 3 / 3X: **Settings > Steering > Rivian: Steering Tune**.
- Sunnylink: **Steering > Rivian: Steering Tune** (and the Custom settings under it). This is the only way to set it on a comma 4.

Stock by default. Change it with the truck parked; it takes effect on the next drive. Thanks to Rawsignal, who built it.

---

## What it does

On torque steering, openpilot steers by asking the truck's steering for a torque, within limits. The stock limits can run out on fast highway curves, where the truck drifts wide of the lane. Steering Tune lets you raise them.

| Choice | What changes |
|---|---|
| **Stock** | The standard limits, exactly as before. |
| **Highway** | More steering torque at highway speed, blending in from about 30 mph (50 km/h). Unchanged below that. |
| **Aggressive** | More torque at every speed, faster torque changes, and low-speed smoothing (below). |
| **Custom** | Set each value yourself (below). |

**Every choice stays within limits the panda enforces.** When you pick anything other than Stock, the panda is told at the start of the drive to allow the higher limits, and openpilot uses them only if it was. How hard you have to turn the wheel to take over is unchanged.

Highway is the measured improvement from earlier tuning work: less running wide on fast curves, with nothing changed at low speed. Try it first.

### Custom

| Setting | Range | Effect |
|---|---|---|
| Low-Speed Torque | stock (0 %) to 100 % | Extra torque below about 30 mph. More helps the truck finish tight turns; the wheel can feel busier. |
| Highway Torque | stock (0 %) to 100 % | Extra torque above about 55 mph, blending in from about 30 mph. More helps on fast curves. |
| Torque Ramp Up | 3 (stock) to 4 | How fast torque may build. Higher responds sooner and can feel twitchier. |
| Torque Ramp Down | 5 (stock) to 7 | How fast torque may release. Higher lets the wheel unwind sooner after a turn. |
| Smooth Low-Speed Steering | on / off | Smooths the model's steering below about 18 mph and holds the wheel steady when creeping to a stop, the same smoothing the angle harness uses. Damps low-speed wheel wobble. |

100 % on either torque setting is the same as Aggressive at those speeds.

Every choice other than Stock also smooths the torque request a little at low and middle speeds. On an early test drive on Aggressive, the wheel shimmied back and forth on near-straight road at 25 to 35 mph; with the smoothing, Aggressive's wheel movement there is no more than stock's.

## Things to keep in mind

- This assists you; it does not replace attention. Be ready to take over.
- More torque means openpilot can turn the wheel harder. If the wheel feels busy or twitchy, go back a step (Aggressive to Highway, or Highway to Stock).
- Changes need the truck parked and apply on the next drive.
- If something looks wrong, please send the route ID with a short description of what happened, when, and which tune you were on.

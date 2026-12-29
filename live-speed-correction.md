# Live Learning Speed Correction

**Applies to:** any car where openpilot controls the speed (openpilot longitudinal control). On a Rivian R1T / R1S that means the xnor longitudinal harness or the xnor Extreme (angle) harness, both from xnor.shop; a Gen 1 truck can also use it on the comma harness, with **sunnypilot Longitudinal Control (Alpha)** turned on.

Wheel speed is not the true speed. Tire size, wear and pressure all shift it, so a car set to 70 can quietly hold 68 or 72. Live Learning Speed Correction lets the car learn how far its wheel speed is from GPS, then aims the cruise set speed at the GPS figure instead.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since the mid-December 2026 update, and on `stg` and `rel` since 29 December 2026.

---

## What it does

With it on, the car compares its wheel speed with GPS during ordinary steady cruising and learns the difference. It then adds that difference to the cruise target, so the speed you set is the speed you actually travel at.

On a comma 3 / 3X with **Speedometer: Always Display True Speed** also on, the speedometer is corrected the same way, so the number on screen, the speed being held and GPS all agree. The comma 4 always shows the dash cluster's speed, so there only the cruise target is corrected.

On a car with standard tires the learned difference is usually 0 and nothing changes. It earns its keep after a tire change, on worn tires, or with non-standard tire sizes.

---

## Turning it on

1. Park the car. The settings can only be changed while parked (OffRoad).
2. Open the **Cruise** menu on a comma 3 / 3X, or the **Cruise** page in Sunnylink. On a comma 4 use Sunnylink: the settings are not in the comma 4's own menus.
3. Turn on **Live Learning Speed Correction**. It is off by default.

A second setting then appears: **Speed Correction Offset**, from -5 to +5. This is what has been learned so far, in whole km/h (on a car set to mph the device also shows the mph it amounts to, for example "+2 km/h (+1.2 mph)"). Positive means the wheels read high. You can also set it by hand if you already know your tire bias; learning carries on from your value.

Turning the setting on or off, or changing the offset by hand, takes effect after changing from OffRoad to OnRoad.

---

## When it learns

The car only learns when every one of these is true, so it ignores the moments when GPS and wheel speed are not comparable:

| Condition | Requirement |
| :---- | :---- |
| GPS fix | Good: speed accuracy 0.5 m/s or better |
| Speed | Above about 29 km/h (18 mph) |
| Acceleration | Steady: less than 0.3 m/s^2 |
| Steering | Near straight: under 5 degrees |
| openpilot | Engaged and controlling the speed |

The learning is deliberately slow, because tire bias is a property of the tires, not of one drive. A few seconds of steady cruising moves it a little; it settles after roughly half a minute of qualifying driving and keeps refining after that. The stored value is updated during the drive and is never more than 5 km/h either way.

---

## Things to keep in mind

- **Needs openpilot longitudinal control.** The settings are unavailable without it.
- **Only the cruise set speed is corrected.** Speed-limit and curve speed targets are not shifted.
- **Off means off.** With the setting off, neither the cruise target nor the speedometer uses the stored offset.
- **Kept through an unrecognized start.** A drive where the car was not recognized does not clear these settings.
- **Works with:** [GPS / WHEEL Speed Badge](speed-badge.md), which shows whether the speed on screen is confirmed by GPS, and on a Rivian the [stalk set speed](rivian-set-speed-snap.md), which uses the corrected figure.
- This assists you; it does not replace attention. Watch your actual speed, especially just after changing tires.

# AdventurePilot Instructions

User-facing documentation for AdventurePilot features.

This is an orphan branch: it shares no history with the code branches and is
never merged into them. It exists only to hold plain-English guides, FAQs, and
how-to notes for people driving with AdventurePilot, kept separate from the
source tree so the docs can change without touching a code branch.

## Guides

### Rivian: steering

- [Rivian MADS](rivian-mads.md)
- [Rivian Angle / Torque Steering - Driver Guide](rivian-angle-torque-steering.md)
- [Rivian Steering Tune](rivian-steering-tune.md)
- [Rivian R1T Wheelbase and Rear-Axle Off-Tracking](rivian-wheelbase-offtracking.md)
- [Torque-Primary Steering (the "inversion")](torque-primary-steering-inversion.md)
- [LKAS Fault Fix: steering lost after a double stalk-up](lkas-fault-fix-double-stalk-up.md)

### Rivian: speed

- [Rivian Speed Limit Assist](rivian-speed-limit-assist.md)
- [Rivian: Cruise Speed Buttons](rivian-cruise-buttons.md)
- [Rivian: Stalk Sets the Speed Shown on Screen](rivian-set-speed-snap.md)
- [Rivian Resume](rivian-resume.md)

### Speed control (any car where openpilot controls the speed)

- [Curve Speed Control](curve-speed-control.md)
- [Following Distance Offset](following-distance-offset.md)
- [Minimum Stop Distance](minimum-stop-distance.md)
- [Custom Lead Sensitivity](custom-lead-sensitivity.md)
- [Use Legacy (Chill) Speed Control](legacy-chill-speed-control.md)
- [Model Speed Boost](model-speed-boost.md)
- [Live Learning Speed Correction](live-speed-correction.md)

### Lane position, models, maps and display

- [Lane Centering](lane-centering.md)
- [Jetlink: Run the Big Driving Model on a Computer or Phone](jetlink.md)
- [OSM Maps: Download Only the Area Around You](osm-map-area.md)
- [GPS / WHEEL Speed Badge](speed-badge.md)
- [Screen Saver](screen-saver.md)
- [OPRivView](oprivview.md)

### Update notices, newest first

- [AdventurePilot dev and dev-a: what's new (20 December 2026)](notice-dev-update-2026-12-20.md)
- [AdventurePilot dev and dev-a: what's new (17 December 2026)](notice-dev-update-2026-12-17.md)
- [AdventurePilot dev and dev-a: what's new (mid-December 2026)](notice-dev-update-2026-12-unified.md)
- [AdventurePilot dev and dev-a: what's new (December 2026)](notice-dev-update-2026-12.md)
- [AdventurePilot dev and dev-a: what's new (October 2026)](notice-dev-update-2026-10.md)

## Rivian harnesses

| Harness | Steering | Speed |
| :---- | :---- | :---- |
| comma harness | Torque | The truck's own cruise. On `dev` / `dev-a` a Gen 1 truck can turn on sunnypilot Longitudinal Control (Alpha). |
| xnor longitudinal harness | Torque | openpilot, with sunnypilot Longitudinal Control (Alpha) on |
| xnor Extreme (angle) harness, Gen 1 | Angle and torque | openpilot, with sunnypilot Longitudinal Control (Alpha) on |

On `stg-a` and `rel-a` the Extreme harness is required. On `stg` and `rel` every harness steers with torque.

## Layout

One file (or folder) per feature. Add new pages here as features ship.

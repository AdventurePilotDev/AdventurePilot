# AdventurePilot Instructions

User-facing documentation for AdventurePilot features.

This is an orphan branch: it shares no history with the code branches and is
never merged into them. It exists only to hold plain-English guides, FAQs, and
how-to notes for people driving with AdventurePilot, kept separate from the
source tree so the docs can change without touching a code branch.

## Which branch has what

All three branches, `rel`, `stg` and `dev`, work with every Rivian harness. `rel` and `stg` carry the same
features. `dev` has moved ahead since 1 January 2027.

| Branch | What it has |
| :---- | :---- |
| `rel` | Everything up to the 20 December 2026 update, from version 2027.001.000 |
| `stg` | The same, from version 2026.12.20-114 |
| `dev` | The same, plus the [1 January 2027 update](notice-dev-update-2027-01-01.md), from version 2027.01.01-129 |

**Only on `dev` for now:**

- Rivian: the truck lets go of the brake sooner when the car ahead pulls away.
- Rivian: tap to pause Speed Limit Assist for the drive.
- Rivian: Always-Torque Below Speed shows km/h in Sunnylink on a metric device.
- Jetlink: picking a big model no longer downloads about 800 MB to the comma.

`rel-a`, `stg-a` and `dev-a` used to be separate builds for the xnor Extreme (angle) harness. You no longer need
an `-a` branch for that harness. `dev-a` is gone: use `dev`. `rel-a` and `stg-a` are copies of `rel` and `stg` for
now and will go away later, so switch to `rel` or `stg`.

New features reach `dev` first. Each guide says where its feature has landed.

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
- [GeoRivView](oprivview.md)

### Update notices, newest first

These were written when each update reached `dev` (and `dev-a`, until it was retired). The January 2027 update
is only on `dev` so far. Everything in the older ones is on `stg` and `rel` too.

- [AdventurePilot dev: what's new (1 January 2027)](notice-dev-update-2027-01-01.md)
- [AdventurePilot dev and dev-a: what's new (20 December 2026)](notice-dev-update-2026-12-20.md)
- [AdventurePilot dev and dev-a: what's new (17 December 2026)](notice-dev-update-2026-12-17.md)
- [AdventurePilot dev and dev-a: what's new (mid-December 2026)](notice-dev-update-2026-12-unified.md)
- [AdventurePilot dev and dev-a: what's new (December 2026)](notice-dev-update-2026-12.md)
- [AdventurePilot dev and dev-a: what's new (October 2026)](notice-dev-update-2026-10.md)

## Rivian harnesses

| Harness | Steering | Speed |
| :---- | :---- | :---- |
| comma harness | Torque | The truck's own cruise. A Gen 1 truck can turn on sunnypilot Longitudinal Control (Alpha). |
| xnor longitudinal harness | Torque | openpilot, with sunnypilot Longitudinal Control (Alpha) on |
| xnor Extreme (angle) harness, Gen 1 | Angle and torque | openpilot, with sunnypilot Longitudinal Control (Alpha) on |

Every branch works with all three harnesses. The truck checks which one is fitted at the start of each drive.

## Layout

One file (or folder) per feature. Add new pages here as features ship.

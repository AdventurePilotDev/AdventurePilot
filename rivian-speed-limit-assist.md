# Rivian Speed Limit Assist

**Applies to:** Rivian R1T / R1S with openpilot longitudinal control (the xnor longitudinal harness or the xnor Extreme (angle) harness, or, on a Gen 1 truck, alpha longitudinal on the comma harness). With stock longitudinal (the truck's own cruise control), Assist stays unavailable. Custom speed limit offsets work on any car.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since 17 December 2026, and on `stg` and `rel` since 29 December 2026. That includes the comma-harness changes (the limit sets the cruising speed, Maximum Cruise Speed) and the 5 km hold, which were added on 20 December 2026. [Pausing it with a tap](#pausing-it-for-a-drive) is only on `dev` so far.

**Menu location:**
- comma 3 / 3X: **Settings > Cruise > Speed Limit > Speed Limit**, set to **Assist**.
- Sunnylink: **Cruise > Speed Limits > Speed Limit Assist Mode**. This is the only way to set it on a comma 4.

Thanks to pmalekian, who decoded the truck's camera speed limit, and to the testers who shared drive data. Background and discussion: [issue #23](https://github.com/AdventurePilotDev/AdventurePilot/issues/23).

---

## What it does

With **Speed Limit = Assist**, the truck is held at or below the speed limit + your offset, and it slows down *before* a lower speed limit so that it reaches the new limit at the sign.

- **With the longitudinal kit, Assist never sets your cruise speed.** You choose your set speed as usual: buttons, stalk, Cruise Button Offset, Resume. Assist only caps the speed below it. It never takes you above your set speed.
- **On the comma harness (no longitudinal kit), the limit sets the cruising speed.** See [On the comma harness](#on-the-comma-harness) below.
- **Lower limits apply automatically**, with one "Auto adjusting to speed limit" alert each time Assist starts heading for a new limit below your set speed.
- **Slowing for a lower limit starts early**, gently (planned at 0.8 m/s^2), so the new limit + offset is reached at the change point. It allows 1 s for GPS delay and the truck's response, plus 15 m for error in where the map puts the change. On the first road test the earlier, larger margin (2 s + 35 m) arrived 60 to 100 m early. With the current margin, road tests reached the new speed about 35 to 60 m before the map's change point. The trade-off is that you can cross a sign a few km/h over when the map puts the change late.
- **Higher limits** apply once the map shows you've passed the change point. With the kit they never take you above your set speed.
- **Stepping Assist aside:** change your set speed in any way (+/-, stalk, Resume) and Assist stops capping until the **next new limit**, then comes back by itself. Use this when the map is wrong. Pressing the accelerator overrides it as usual.
- **What counts as a new limit:** a new reading from the camera, a new map limit, or the start of a slow-down for a lower limit ahead. A source dropping out does not count: the camera's held reading expiring, or the map limit vanishing and coming back at the same value. (On the first road test those woke Assist mid-section for no visible reason.)
- **ADJUSTED box (3X):** while Assist is holding you below your set speed, a box under MAX shows the speed it is holding you to. On the comma harness it also shows when the limit takes you above the stalk speed. MAX always shows your own set speed.
- **SLA badge (3X):** a green "SLA" badge under the speed limit sign (or under the AHEAD box, when that shows) whenever Speed Limit is set to Assist. It shows the mode only; the ADJUSTED box shows when Assist is lowering the speed.
- **No limit at all:** Assist keeps the last limit for 5 km (about 3 miles) of driving, then lets go and your own set speed applies. Map and camera limits often both drop out for a mile or two on a highway; before this change Assist let go after 10 seconds. On a tester's drive with the new hold, Assist kept holding 70 mph through about 90 seconds with no limit from either source.

### On the comma harness

Without the longitudinal kit, the stalk can only set the speed the truck is already doing, and until this update the set speed was fixed at 90 mph. So on the comma harness, with Speed Limit = Assist:

- **With a limit, the truck cruises at the limit plus offset,** up or down as the limit changes, even above the speed you set with the stalk. You don't need to touch the stalk when the limit changes. It never goes above 90 mph, or above your **Maximum Cruise Speed** if you set one (see below). Cars ahead, curves and the other speed controls still slow it.
- **With no limit, it falls back to the stalk speed:** engaging sets your current speed, a stalk-down tap raises it to your current speed (it never lowers it), and Resume restores the last one. The stalk speed is kept between 20 and 85 mph. Before this update, the truck headed for 90 mph whenever there was no limit.
- **To override a wrong limit,** speed up to the speed you want and tap the stalk down. That steps Assist aside, and the truck holds the tapped speed until the next new limit.
- **With Assist off,** the stalk speed always applies.
- **Maximum Cruise Speed** (off by default) sets a top speed for the comma harness, for example when towing: Assist still raises the speed to the limit plus offset and slows for lower limits, but never above it, and the stalk can't set a speed above it. Engaging faster than it brings the truck down to it.

Trucks with the longitudinal kit or the angle harness are unchanged.

### Pausing it for a drive

*On `dev` since 1 January 2027; not on `stg` or `rel` yet.*

With **Speed Limit = Assist**, one tap pauses Assist and another resumes it.

- **comma 3 / 3X:** tap the speed limit sign, or the SLA badge under it.
- **comma 4:** tap the SLA badge at the top right of the camera view. This has not been tried on a real comma 4 yet.
- The badge is green **SLA** when Assist is on and amber **SLA OFF** when it is paused.
- While it is paused, the truck drives at your own set speed. **On the comma harness that is the stalk speed, which can be above the limit.**
- The pause lasts for the drive. Your saved setting does not change, and the next drive starts with Assist on. A tap cannot turn Assist on if you use Warning or Information.

### Where the limits come from

There are two sources, chosen with **Speed Limit Source**:

- **Map data** (OpenStreetMap, from the offline maps). It knows about a lower limit *ahead*, so it is the only source that lets Assist slow down before the sign.
- **The truck's camera**: the limit the truck reads from signs and shows on the dash. It changes as you pass the sign, so with a camera limit Assist slows down *after* the sign, settling over roughly the next 100 to 150 m (an estimate: about 8 seconds from 45 to 25 mph at the planner's speed-cap braking). The camera value often goes blank part way along a road; openpilot keeps the last reading until a new sign, an "unlimited" sign or Park, and drops it after 1 km without a new reading or when you turn the wheel more than 90 degrees, as at a junction. A tester's data (about 107 drives) supports both: 1 km covers roughly 97% of the gaps between readings, and after a turn the next sign was usually a different limit.

**Advisory signs:** the camera also reads yellow "recommended speed" signs, for example 25 km/h on a highway slip road, and reports them like a real limit. A camera reading below half the limit in force is therefore ignored unless the map agrees. The limit in force is the map's (or its last one for 10 s after it stops), or else the camera's previous reading. It stays ignored until the camera shows something different. A real drop to half or more (80 to 40 km/h) still counts.

| Speed Limit Source (3X / Sunnylink) | What applies |
|---|---|
| Map First / Map Data Priority (default) | The map's limit; the camera's where the map has none |
| Combined | The lower of the two. Also covers the map being too high, but takes a camera reading that does not apply (see the school-zone caution) |
| Car First / Car State Priority | The camera's limit; the map's where the camera has none |
| Map Only, Car Only / Map Data Only, Car State Only | One source only. Car Only never slows early |

In drives logged by a tester, OpenStreetMap had no limit at all at 82% of the limit changes the camera saw, so the camera fills a lot of gaps.

This differs from upstream sunnypilot, where Assist on cars like the Rivian asks you to park the set speed at 70/80 mph (120/130 km/h) and confirm lower limits. That approach does not work well on Rivian (see [issue #23](https://github.com/AdventurePilotDev/AdventurePilot/issues/23) for the full comparison).

---

## Settings that matter

| Setting | Where | Effect |
|---|---|---|
| Speed Limit | Cruise > Speed Limit | Off / Info / Warning / **Assist** |
| Speed Limit Source | Speed Limit > Source | Map, camera ("Car") or a combination, see above. Slowing early for a limit ahead needs map data in the source. |
| Speed Limit Offset | Speed Limit > Offset | None, Fixed (km/h or mph), % or **Custom** (see below). Assist aims for limit + offset, also at the sign. Use None to cross signs at the posted limit. The limit + offset is rounded down to a whole km/h or mph (35 mph + 10% drives at 38). |
| Custom offsets | Speed Limit > Offset = Custom > Customize Offsets (3X); Cruise > Speed Limits > Custom Speed Limit Offsets (Sunnylink) | The speed to drive at for each limit. |
| Offline OSM maps | Settings > OSM | Map speed limits need the maps downloaded for your area. |
| Rivian: Maximum Cruise Speed | Cruise (3X); Vehicle > Rivian (Sunnylink) | Comma harness only, off by default. A top speed in km/h or mph, whichever the device shows (20 to 85 mph, 32 to 137 km/h). Check it after switching units, since the number is kept and read in the new unit. Hidden on the 3X with the longitudinal kit; Sunnylink shows it but it has no effect there. Takes effect on the next drive. |

New settings appear after one more reboot on the new build.

### Custom offsets

With **Offset = Custom**, you choose the speed to drive at for each common limit:

- km/h: limits 20 to 150 in tens, each adjustable from the limit itself up to 20% above it in steps of 2 km/h
- mph: limits 10 to 95 in fives, the same range in steps of 1 mph

The table for your display units applies. Every entry starts at the limit itself (no offset).

- **A higher limit never drives at a smaller increase than a lower one.** The increase carries up the table in km/h or mph, not as a percentage. If 50 km/h is set to 55 (+5), every higher limit drives at least 5 km/h over; one already set higher keeps its own value. On the 3X page each control shows the speed actually used and starts from it: with 60 km/h set to 70 (+10), the 70 km/h row shows 80, + takes it to 82, and - stops at 80 (to go lower, lower the 60 row first). Only the row you change is written, and the rule is applied when the offset is used, so it works the same whichever order you set the values in. Sunnylink shows each row's own setting, which may be below the value used.
- **Limits between the table's values** (45 km/h, or a mph limit converted to km/h) use the increase interpolated from the entries either side: 40 at 44 and 50 at 56 give 45 at 50. Below or above the table, the increase continues the trend of the two end entries, kept between no increase and 20%: 140 at 154 and 150 at 168 give 160 at 182.
- Custom works for any car, not just Rivian.

---

## Caution: map and camera data

A limit under 5 mph (8 km/h) from the map or the camera is treated as no limit, so a bad map value (one R1T owner saw 4 mph) can't slow the truck to a stop.

Map speed limits come from **OpenStreetMap**. It is crowd-sourced and often wrong: limits missing or out of date, limits placed on the wrong side of a junction, and construction or school zones rarely included. The limit "ahead" is also a guess about which road you will stay on, so a turn can bring a limit you never meet. **You remain responsible for your speed.** Step Assist aside with a set-speed change whenever the map is wrong.

The camera reads real signs, but it shows conditional limits all the time: a "20 when children present" school-zone sign is reported exactly like a plain 20, so openpilot cannot tell them apart. With Combined or Car State Priority, Assist will slow to that limit outside school hours too. Step it aside with a set-speed change. (The advisory-sign rule above ignores such a reading when it is below half the limit in force, for example a 20 mph zone on a 45 mph road, unless the map agrees.)

---

## Known limits

- Camera limits have been confirmed on two R1S trucks (one Gen 1). Some harness setups may not pass them through; the camera limit then simply never appears, and map limits still work.
- The comma 4 has no speed limit settings page; set the mode through Sunnylink.
- A GPS timing bug fixed alongside this (the age of the GPS fix was computed from two different clocks) also affects Information and Warning modes: map limits are now dropped after about 10 s without GPS.
- If something looks wrong, please send the route ID with a short description of what happened and when.

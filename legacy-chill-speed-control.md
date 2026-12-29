# Use Legacy (Chill) Speed Control

**Applies to:** any car where openpilot controls the speed (openpilot longitudinal control). On a
Rivian, that means the xnor longitudinal harness or the xnor Extreme (angle) harness, both from
xnor.shop; a Gen 1 truck can also use it on the comma harness, with **sunnypilot Longitudinal Control
(Alpha)** turned on. On cars where the car's own cruise control manages the speed, the setting is grayed
out or hidden.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since 5 December 2026,
and on `stg` and `rel` since 29 December 2026.

---

## In one line

Brings back the old Chill way of holding your set speed, instead of the driving model slowing the
car below it, and lets you switch between the two while driving with a tap on the set speed.

---

## Background: who decides the speed

openpilot no longer has an Experimental Mode switch. The driving model now always controls the
speed, the way Experimental Mode used to. That is what makes the car slow for stop lights, stop
signs, bends and traffic the radar has not picked up yet.

On open roads it has a cost. The model does not know your set speed. On some roads it settles the
car well below it (for example 45 to 50 mph with 60 mph set), and it can make cruise pulse gently
faster and slower.

**Use Legacy (Chill) Speed Control** puts that choice in your hands:

| Setting | What the car does |
| :---- | :---- |
| **OFF** (default) | The model can slow the car below the set speed. Nothing changes from how the car drives without this setting. |
| **ON** | Cruise holds the set speed and slows only for a car ahead, like the old Chill mode. |

With it **ON** the car **will not slow for stop lights, stop signs or bends on its own**. Turn on
**Curve Speed Control** (and Smart Cruise Control - Map if you want map curves) to keep slowing for
bends. Braking for a car ahead works the same either way.

---

## 1. The setting

Where to find it:

- **comma 3 / 3X:** **Settings > Cruise > Use Legacy (Chill) Speed Control**.
- **comma 4:** **Settings > Driving > use legacy (chill) speed control**.
- **Sunnylink:** the **Cruise** page.

Default: **OFF**.

- It only appears when openpilot controls the speed: grayed out on a comma 3 / 3X, hidden on a
  comma 4.
- It can only be changed in the settings **while parked**. To switch while driving, use the tap
  (section 2).
- It is remembered between drives. A switch made with the tap changes the same setting, so it
  carries over to the next drive and shows in the settings menu.

---

## 2. Switching while driving

You can switch without stopping, using the set speed (MAX) box in the top-left corner of the
driving screen. A tap only counts when:

- you are driving at **20 mph (30 km/h)** or faster, and
- openpilot is controlling the speed.

Below that speed a tap does nothing. This is deliberate: switching to legacy can then never set the
car moving from a stop, for example at a red light.

### comma 3 / 3X: one tap

**Tap the MAX box once** to switch.

| Use Legacy (Chill) Speed Control | Set speed number |
| :---- | :---- |
| OFF | White (or green while Speed Limit Assist is holding the speed limit) |
| ON | **Light blue** |

The word MAX keeps its usual color. When cruise is not set, the number is a dimmed light blue while
legacy is on. A tap on the MAX box no longer also opens the sidebar.

### comma 4: two taps

On the comma 4 the MAX box only shows for a couple of seconds after you engage or change the set
speed, then fades away. A single tap would usually land on a box you cannot see, so the comma 4 uses
two taps:

1. **Tap the top-left corner once.** The MAX box comes up. Nothing changes yet.
2. **Tap it again while it is showing** (after about half a second). The setting switches, and the
   box stays up for a moment in its new color so you can see that it took.

A quick double tap on a hidden box does not switch: the box has to have been showing for half a
second first. The same half second applies straight after a switch, so a stray extra tap cannot
switch it straight back.

| Use Legacy (Chill) Speed Control | Set speed number | Distance bars |
| :---- | :---- | :---- |
| OFF | White | White |
| ON | **Light blue** | **Light blue** |

The distance bars (the three bars by the lead car icon) show whenever the MAX box is hidden, so you
can tell which mode you are in for most of the drive. The lead car icon and the speed dial keep
their usual colors. A tap on the MAX corner no longer also takes you to the home screen. When the
MAX box cannot show at all (not engaged, cruise not set, or an alert covering the corner), a tap
there goes to the home screen as before.

---

## 3. How the switch feels

The car eases into the change rather than jumping:

- **Switching legacy ON** while the model was holding you back: the car picks up toward the set
  speed gradually rather than surging.
- **Switching legacy OFF** while the model wants to slow: its braking comes in at the same gentle
  rate.
- **Braking for a car ahead is never delayed** by the easing.

The car picks up a change within about half a second of the tap. As a second safety net, the switch
itself is never made below about **11 mph (18 km/h)** while openpilot controls the speed, whatever
changed the setting; it waits until you are above that speed.

---

## 4. Bends and speed limits with legacy on

With legacy on, these features still slow the car:

- **Curve Speed Control**
- **Smart Cruise Control - Map** and **- Vision**
- **Speed Limit Assist**

While one of them is slowing the car, cruise may brake at up to **1.2 m/s^2**, the rate those features
were designed for. Lowering the set speed yourself on the stalk still slows gently, as before. With
legacy off, nothing here changes.

---

## Things to keep in mind

- **With legacy ON, the car will not stop for red lights or stop signs.** You must brake yourself.
  The light blue set speed (and on a comma 4, the light blue distance bars) is your reminder.
- The model's extra acceleration on the Standard and Aggressive driving personalities acts on the
  model's request, so it does nothing while legacy is on. It starts again from zero after you switch
  legacy off.
- [Model Speed Boost](model-speed-boost.md) is not available while legacy is on, since cruise already holds your
  set speed.
- This assists you; it does not replace your attention. Keep your hands close to the wheel and be
  ready to take over.

---

## Quick reference

| I want to... | Do this |
| :---- | :---- |
| Hold my set speed on an open road | Switch legacy **ON** (light blue) |
| Have the car slow for lights, stops and traffic | Switch legacy **OFF** (white) |
| Keep slowing for bends with legacy on | Turn on **Curve Speed Control** (and Smart Cruise Control - Map for map curves) |
| Switch on a comma 3 / 3X while driving | Above 20 mph (30 km/h), tap the MAX box once |
| Switch on a comma 4 while driving | Above 20 mph (30 km/h), tap the MAX corner, then tap again while it shows |
| Change it while parked | Settings > Cruise (comma 4: Settings > Driving), or Sunnylink |

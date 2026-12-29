# Custom Lead Sensitivity

**Applies to:** any car with openpilot longitudinal control, where openpilot manages acceleration and braking. Tested on a first-generation Rivian R1S with the longitudinal harness.

Custom Lead Sensitivity lets you tune how soon your car starts following a vehicle ahead and how steadily it tracks that vehicle. It can also help prevent phantom braking when a radar return from a parked car, pole, or guardrail gets matched to what the camera sees as a moving car.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since the mid-December 2026 update, and on `stg` and `rel` since 29 December 2026. Off by default.

---

## What it does

Stock lead detection requires the camera model to be at least 50% confident it sees a car ahead before the system will follow it or checks for a radar match. **Custom Lead Sensitivity** lets your car pick up a lead sooner when radar backs up what the camera sees, while keeping a higher confidence requirement for the camera alone. It helps with two problems you might feel while driving:

- **Late pickup.** When you're approaching stopped or slow-moving traffic, the camera model may see the car ahead before it's confident enough to follow it. Picking it up sooner gives the driving model more room to slow down smoothly.
- **Phantom braking.** Radar can pick up a parked car, guardrail, or concrete barrier and mistakenly match it to the moving car the camera sees ahead. The cruise planner may then brake as if that car were stopped.

  It's most common on curves. The camera and radar face straight ahead, so on a highway ramp or big bend they point at the roadside on the outside of the curve.

Custom Lead Sensitivity is one switch. Turning it on unlocks four settings:

| Setting | Range | Stock | Recommended | What it does |
| :-- | :-- | :-- | --- | :-- |
| Camera-only Lead Confidence | 25-50% | 50% | **45%** | Sets how confident the camera model must be to follow a car using the camera alone, **without** a matching radar track. |
| Radar-matched Lead Confidence | 25-50% | 50% | **35%** | Sets how sure the camera model must be to follow a car when **radar confirms** the match. |
| Smooth Lead Handoffs | on / off | off | **on** | Keeps tracking the same car through small dips in camera and radar confidence. When the system switches between camera and radar, it eases in readings that suggest more room to avoid a sudden surge. If the car ahead looks closer or slower, the cruise planner still gets that update right away. |
| Ignore Stationary Radar Ghosts | on / off | off | **on** | Helps prevent phantom braking when a stationary radar return, such as a guardrail close to the lane on a tight curve, gets matched to what the camera thinks is a moving car. |

With Custom Lead Sensitivity off, the car uses its standard lead detection and these four settings are ignored. When you turn it on, Smooth Lead Handoffs and Ignore Stationary Radar Ghosts are on by default, and both sliders start at the standard 50%.

---

## Turning it on

1. Open the **Cruise** menu on a comma 3 / 3X, or the **Cruise** page in Sunnylink. On a comma 4 use Sunnylink: the settings are not in the comma 4's own menus.
2. Turn on **Custom Lead Sensitivity**. The four settings appear below it.
3. Adjust the two confidence sliders using Recommended settings below as a starting point. Smooth Lead Handoffs and Ignore Stationary Radar Ghosts are on by default. Setting either confidence slider too low can make false leads more likely and cause phantom braking.

Changes take effect within about a second, including during an active drive.

---

## The two confidence sliders: which one goes higher?

**Set Camera-only Lead Confidence at or above Radar-matched Lead Confidence.** Both sliders measure how confident the camera model must be to identify a lead vehicle.

A matching radar track gives the system a second source for the car's distance and speed, so it can pick up the car at lower camera confidence. When the camera is on its own, it has to clear the higher cutoff.

### What that means on the road

With Camera-only at 45% and Radar-matched at 35%, here's how the system picks up a new lead from the camera:

| Camera Confidence | What happens |
| :-- | :-- |
| 45% or more | The camera is confident enough to establish a lead without radar confirmation. |
| 35-45% | The camera can establish a lead sooner, **but only if radar confirms it**. |
| Below 35% | Ignored when picking up a new lead. |

### Why a lower radar slider helps

It lets your car pick up the car ahead **sooner**. With standard settings, the camera has to be more than 50% sure before the system looks for a radar match. By then, a slower car ahead may be close enough that you feel a harder brake. With **Radar-matched** at 35%, a matching radar track can establish the lead earlier, giving your car more room to slow down gently.

Your car also gets better numbers. Once radar confirms the match, your car uses radar's distance and speed measurements to plan the slowdown. Getting those measurements sooner can help it slow down earlier and more smoothly when you're approaching slower or stopped traffic, such as a highway backup or a queue at a light.

![Stock has no lead; Custom Lead Sensitivity picks up a car 155 m ahead](images/lead-sensitivity/early-pickup.jpg)

*At 50 mph, stock has no lead yet. With Custom Lead Sensitivity (45/35), the car 155 m ahead in your lane is picked up, using radar's distance and speed. Blue box = the car being followed.*

### What happens if they're flipped

Radar matching always starts at the **lower** of the two sliders. So if Radar-matched is set **above** Camera-only, the Radar-matched slider does nothing, and the camera alone is trusted at the low number.

| Camera-only | Radar-matched | What you actually get |
| :-- | :-- | :-- |
| 50% | 50% | Stock lead confidence behavior |
| **45%** | **35%** | **Recommended.** Radar-confirmed cars from 35%, camera-only cars from 45% |
| 35% | 45% | **Flipped.** Both use 35%. The camera alone can pick up a lead above 35%, which makes false leads more likely. |

If you see more phantom braking after turning this on, check these two first.

---

## Recommended settings

| Setting | Value |
| :-- | :-- |
| Custom Lead Sensitivity | On |
| Camera-only Lead Confidence | **45%** |
| Radar-matched Lead Confidence | **35%** |
| Smooth Lead Handoffs | On |
| Ignore Stationary Radar Ghosts | On |

- **Camera-only 45%:** A small step down from the standard 50% keeps the cutoff close to stock when the camera is on its own.
- **Radar-matched 35%:** matching radar track can establish a lead sooner, giving your car more room to slow down gently.
- **Smooth Lead Handoffs on:** Keeps tracking the same car through small dips in confidence and eases in readings that suggest more room when switching between camera and radar. That can reduce small surges.
- **Ignore Stationary Radar Ghosts on:** A lower radar cutoff means the system tries to match more camera detections. This helps catch bad matches, such as a guardrail on a tight curve being paired with what the camera sees as a moving car.

With these settings, a reading above 35% through 45% needs a radar match. Above 45%, the camera alone is enough.

---

## What changes in practice

How the recommended settings (Camera-only 45%, Radar-matched 35%, both toggles on) compare with stock:

| Situation | Stock | Recommended |
| :-- | :-- | :-- |
| A car far ahead that the camera is 38% sure of, and radar sees it | Ignored until the camera reaches 50% | Picked up, using radar's distance and speed |
| A car the camera is 40% sure of, with no radar match | Ignored | Still ignored: the camera alone needs 45% |
| A radar-confirmed lead whose confidence flickers between 32% and 55% | Drops in and out | Kept: it stays the lead until confidence falls below 30% (35% minus the 5-point margin) |
| Radar briefly loses the car, or switches to another radar point on it | Distance and speed jump between radar and camera | Held for up to half a second; more room is eased in over 0.75 seconds |
| A guardrail or parked car standing still, while the car ahead is doing 15 mph and isn't on radar | Pairs the stopped point and brakes for a "stopped car" | Ignores the stopped point and keeps following the moving car |
| The car ahead brakes hard | Follows it with radar | Same: the ghost guard steps aside, and braking is never delayed |
| Creeping in stop-and-go traffic | Standard low-speed radar check | Same: untouched |

---

## Smooth Lead Handoffs

The system can track the car ahead using radar or the camera, and it can switch between the two several times in a second. Even for the same lead, each switch can cause a small jump in the estimated distance or speed, which you may feel as small surges or brake taps. With Smooth Lead Handoffs on:

- **It sticks with the same car.** Once a car becomes the lead, camera confidence can dip up to 5 percentage points below the usual cutoff before that dip alone makes the system drop it.
- **It bridges short dropouts.** If a radar match drops out and the camera still sees the same car in your path, the system can keep tracking it for up to half a second using its last known motion.
- **More room eases in, less room applies at once.** When the system switches between radar and camera, the car ahead can suddenly look farther away or faster. Those changes ease in over about 0.75 seconds. If the car ahead looks closer, slower, or is suddenly braking harder, the cruise planner can still react to that update right away.
- **A car cutting in is still caught per usual.** When a different car cuts into your lane and qualifies as the new lead, the system uses its readings right away.

---

## Ignore Stationary Radar Ghosts

Radar can pick up parked cars, signs, guardrails, and other things standing still. If radar doesn't have a good return from the moving car ahead, the system can mistakenly pair one of those stationary returns with the car the camera sees. The match considers how far to the side the return is, but a roadside return can still look like a close enough match. Your car may then brake as if the moving car ahead were stopped.

Where this shows up:

- **Ramps and curves:** guardrails, barriers, parked cars and trees on the outside of the bend. This is the most common case: the camera and radar face straight ahead, so on a curve they point right at the roadside.
- **City and town streets:** parked cars along the curb, poles, signs and hydrants.
- **Construction zones:** barrels, cones and barriers close to the lane.
- **Slow highway traffic:** a stopped car in the next lane, a median barrier or a bridge pillar, when traffic is crawling.

With **Ignore Stationary Radar Ghosts** on, the system rejects a radar return moving under 1 m/s when the camera sees the lead moving over about 11 mph (5 m/s) and sees no hard braking. If the camera reading clears the camera-only cutoff, the system can follow that estimate instead.

![Stock follows a guardrail on a ramp; with the guard it is ignored](images/lead-sensitivity/ghost-ramp-guardrail.jpg)

*On a ramp curve at 18 mph, stock pairs the guardrail 15 m ahead with the car ahead and treats it as a stopped car (blue, "stationary"). With Ignore Stationary Radar Ghosts on, the guardrail is ignored (red) and the moving car ahead is followed (blue). Low-resolution camera.*

![Stock follows an SUV stopped at a red light; with the guard it is ignored](images/lead-sensitivity/ghost-stopped-suv.jpg)

*Turning at a light at 13 mph, stock treats the white SUV stopped at the red light, which isn't in your path, as the car ahead. With the guard on, it's ignored (red) and the moving car is followed (blue).*

A real stopped car is still caught:

- If the camera sees the car ahead as **stopped**, such as a broken-down car in your lane, the guard doesn't step in. It only acts when the camera thinks the car is moving, so the stopped car is treated as a stopped car ahead, just like stock.
- If the camera sees the car ahead **braking hard**, the radar point is used as normal.
- In **stop-and-go traffic** at very low speed, the standard radar check for a stopped car ahead is untouched.

---

## What to watch for

- **Braking for a car that isn't in your lane,** especially parked cars or cars on a curve: a confidence setting is probably too low. Raise it one step.
- **Picking up the car ahead later than you'd expect:** a confidence setting may be too high.
- **A small surge or brake tap when the lead changes,** such as after a car ahead changes lanes: Smooth Lead Handoffs should prevent this.
- **Braking in slow traffic with nothing stopped ahead,** such as on a ramp, past parked cars or in a construction zone: Ignore Stationary Radar Ghosts should prevent this.

If you notice one of these, note the time so the drive can be checked.

---

## Things to keep in mind

- **Requires openpilot longitudinal control.** These settings apply when openpilot controls acceleration and braking.
- **Keep Camera-only at or above Radar-matched.** If you flip them, both use the lower Camera-only cutoff.
- **Lower settings can pick up false leads.** If your car starts braking for parked cars or vehicles outside your lane, try raising the confidence settings by one step (5 percentage points). If you mostly drive on roads with clear sightlines and few roadside obstacles, you can try lowering the settings one step at a time and see how the car responds.
- **Stay ready to brake.** Keep watching the road and be ready to brake yourself.

---

## Credits

Thanks to pmalekian, who built this and brought it to AdventurePilot after 135 drives on their R1S. The adjustable confidence cutoff is adapted from FrogPilot's Lead Detection Sensitivity (FrogAi, MIT).

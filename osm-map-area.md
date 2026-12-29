# OSM Maps: Download Only the Area Around You

**Applies to:** any car, on a comma 3 / 3X that uses the offline OSM maps (for example for Speed Limit Assist or map-based Smart Cruise Control).

Until now the offline maps came a whole country or US state at a time. That can be a lot: picking Canada downloaded 1.4 GB, about 900 MB of it outside Canada. **Around Me** downloads only the maps within a distance you choose of where the car last had GPS. 250 km around Calgary is about 47 MB.

**comma 4:** Map Area is not in the comma 4's menus or in Sunnylink, so it cannot be set there yet.

**Where it has landed:** every current branch: `rel`, `stg` and `dev`. On `dev` since the mid-December 2026 update, and on `stg` and `rel` since 29 December 2026.

---

## Using it

1. Park the car. Open **Settings > OSM** on the device.
2. Set **Map Area** to **Around Me**. (**Country**, the default, works as before.)
3. Set **Distance**: 50 to 800 km in steps of 50, or 25 to 500 miles in steps of 25 if your device is set to imperial. The default is 250 km (about 150 miles).
4. **Download Size** shows how many map squares that is and roughly how big the download will be. It needs an internet connection to check the size.
5. Tap **Database Update > CHECK** and confirm with **Start Download**. The usual progress bar shows how it is going.

The maps are stored in squares of about 200 km (125 miles), so the area downloaded is a bit larger than the distance you pick.

---

## Where "around me" is

The center is the last place the car had a GPS fix. The device saves that position about once a minute while it has GPS. If it has never had a fix, **Download Size** says "No GPS position yet. Drive once with GPS." Drive once with a clear view of the sky and try again.

If you drive far from home, run the download again from the new area. Each Around Me download replaces the maps on the device with the new area.

---

## Safe if the download fails

The new maps download next to the old ones and only replace them once **all** of the area has arrived.

- If the download fails part way (no signal, a server error), it stops, the maps you had stay exactly as they were, and the download date is not changed.
- While a download is running, both the old and the new maps are on the device, so allow for that much free space.

---

## Things to keep in mind

- **Works anywhere,** including across the 180 degree line and near the poles.
- **DELETE** under **Downloaded Maps** still deletes all offline maps.

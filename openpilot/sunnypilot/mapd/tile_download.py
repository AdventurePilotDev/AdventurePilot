"""
Download OSM map tiles for an area around a point, instead of a whole country.

mapd stores its offline maps as 2x2 degree tiles on map-data.pfeifer.dev. Each tile unpacks into
<mapd root>/offline/<lat>/<lon>/..., which is where mapd looks for them, so tiles fetched here are used
by mapd exactly as if it had downloaded them itself. (mapd v1.12.0 has its own "download this box"
input, OSMDownloadBounds, but it crashes before downloading anything, so it can't be used.)
"""
import math
import os
import shutil
import tarfile
import time
from collections.abc import Callable, Iterable
from concurrent.futures import ThreadPoolExecutor

import requests

from openpilot.common.params import Params, UnknownKeyName
from openpilot.sunnypilot.navd.helpers import Coordinate, coordinate_from_param

TILE_DEGREES = 2
TILE_URL = "https://map-data.pfeifer.dev/offline/{lat}/{lon}.tar.gz"
KM_PER_DEGREE = 111.32
EARTH_RADIUS_KM = 6371.0

Tile = tuple[int, int]  # (south edge latitude, west edge longitude), both multiples of TILE_DEGREES

# Where "Around Me" is centered. MapdLastPosition is saved by mapd_manager from any GPS fix; the GPS fuser's
# LastGPSPositionFused only exists after a fused fix, which many drives never reach, so it is only a fallback.
POSITION_PARAMS = ("MapdLastPosition", "LastGPSPositionFused")


def last_known_position(params: Params) -> Coordinate | None:
  for key in POSITION_PARAMS:
    try:
      position = coordinate_from_param(key, params)
    except (ValueError, TypeError, UnknownKeyName):  # a key this build does not register is skipped
      position = None
    if position is not None:
      return position
  return None


def _tile_floor(value: float) -> int:
  return int(math.floor(value / TILE_DEGREES)) * TILE_DEGREES


def _wrap_lon(lon: float) -> float:
  """Longitude in [-180, 180)."""
  return ((lon + 180.0) % 360.0) - 180.0


def _distance_km(lat1: float, lon1: float, lat2: float, lon2: float) -> float:
  p1, p2 = math.radians(lat1), math.radians(lat2)
  dp, dl = p2 - p1, math.radians(_wrap_lon(lon2 - lon1))
  a = math.sin(dp / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin(dl / 2) ** 2
  return 2 * EARTH_RADIUS_KM * math.asin(min(1.0, math.sqrt(a)))


def _nearest_lat_on_meridian(lat: float, dlon: float) -> float:
  """Latitude of the point on a meridian dlon degrees away that is nearest to a point at lat. It is nearer the
  pole than lat, and is the pole itself once the meridian is 90 degrees or more away."""
  c = math.cos(math.radians(dlon))
  if c <= 1e-9:
    return 90.0 if lat >= 0 else -90.0
  return math.degrees(math.atan(math.tan(math.radians(lat)) / c))


def _distance_to_tile_km(lat: float, lon: float, tile: Tile) -> float:
  """Distance from a point to the nearest point of a tile (0 when the point is inside it)."""
  tile_lat, tile_lon = tile
  clamp = lambda x: min(max(x, tile_lat), tile_lat + TILE_DEGREES)  # noqa: E731
  if 0 <= _wrap_lon(lon - tile_lon) <= TILE_DEGREES:  # the point's meridian runs through the tile
    return _distance_km(lat, lon, clamp(lat), lon)
  # otherwise the nearest point is on the west or east edge; distance along a meridian has one minimum, so
  # clamping the nearest latitude of the whole meridian to the edge gives the edge's nearest point
  return min(_distance_km(lat, lon, clamp(_nearest_lat_on_meridian(lat, edge - lon)), edge)
             for edge in (tile_lon, tile_lon + TILE_DEGREES))


def tiles_around(lat: float, lon: float, radius_km: float) -> list[Tile]:
  """The tiles that any part of a circle of radius_km around (lat, lon) touches, nearest first."""
  dlat = radius_km / KM_PER_DEGREE
  min_lat, max_lat = max(-90.0, lat - dlat), min(90.0, lat + dlat)
  widest = max(abs(min_lat), abs(max_lat))
  if widest >= 89.0:
    lon_starts = list(range(-180, 180, TILE_DEGREES))  # the circle reaches a pole: every longitude
  else:
    dlon = min(180.0, radius_km / (KM_PER_DEGREE * math.cos(math.radians(widest))))
    first, last = _tile_floor(lon - dlon), _tile_floor(lon + dlon)
    lon_starts = sorted({int(_wrap_lon(x)) for x in range(first, last + 1, TILE_DEGREES)})

  lat_starts = range(_tile_floor(min_lat), min(_tile_floor(max_lat), 90 - TILE_DEGREES) + 1, TILE_DEGREES)
  tiles = [(t_lat, t_lon) for t_lat in lat_starts for t_lon in lon_starts
           if _distance_to_tile_km(lat, lon, (t_lat, t_lon)) <= radius_km]
  return sorted(tiles, key=lambda t: _distance_to_tile_km(lat, lon, t))


def tile_url(tile: Tile) -> str:
  return TILE_URL.format(lat=tile[0], lon=tile[1])


def tile_size(tile: Tile, timeout: float = 10.0) -> int | None:
  """Download size of one tile in bytes, or None if the map server didn't say."""
  try:
    resp = requests.head(tile_url(tile), timeout=timeout, allow_redirects=True)
    if resp.status_code != 200:
      return None
    return int(resp.headers.get("content-length", 0)) or None
  except (requests.RequestException, ValueError):
    return None


def tiles_size(tiles: Iterable[Tile], cache: dict[Tile, int | None] | None = None, workers: int = 8) -> tuple[int, int]:
  """Total download size of the tiles in bytes, and how many sizes could not be looked up."""
  cache = {} if cache is None else cache
  todo = [t for t in tiles if cache.get(t) is None]
  if todo:
    with ThreadPoolExecutor(workers) as ex:
      for t, size in zip(todo, ex.map(tile_size, todo), strict=True):
        cache[t] = size
  sizes = [cache.get(t) for t in tiles]
  return sum(s for s in sizes if s), sum(1 for s in sizes if not s)


def _safe_members(tar: tarfile.TarFile) -> list[tarfile.TarInfo]:
  """Only plain files and folders under offline/. Anything else (absolute paths, "..", links) is skipped, so one bad
  entry can't write outside the map folder or fail the whole tile."""
  members = []
  for m in tar.getmembers():
    name = os.path.normpath(m.name)
    if (m.isfile() or m.isdir()) and not os.path.isabs(name) and name.split(os.sep)[0] == "offline" and ".." not in name.split(os.sep):
      members.append(m)
  return members


# Beside the live maps (<root>/offline) and on the same disk, so the finished download can be swapped in by renaming
STAGING_DIR = "area_staging"
OLD_DIR = "offline_old"


def _download_one(tile: Tile, dest: str, retries: int = 3, timeout: float = 60.0) -> bool:
  tmp_file = os.path.join(dest, f"{tile[0]}_{tile[1]}.tar.gz")
  try:
    for attempt in range(retries):
      try:
        with requests.get(tile_url(tile), stream=True, timeout=timeout) as resp:
          resp.raise_for_status()
          with open(tmp_file, "wb") as f:
            for chunk in resp.iter_content(chunk_size=1 << 20):
              f.write(chunk)
        with tarfile.open(tmp_file, "r:gz") as tar:
          tar.extractall(dest, members=_safe_members(tar), filter="data")
        return True
      except (requests.RequestException, tarfile.TarError, OSError):
        if attempt < retries - 1:
          time.sleep(1.0 + attempt)
    return False
  finally:
    if os.path.exists(tmp_file):
      os.remove(tmp_file)


def _recover_interrupted_swap(root: str) -> None:
  """If a swap was cut off between its two renames (power lost), the old maps are still in OLD_DIR: put them back."""
  live, old = os.path.join(root, "offline"), os.path.join(root, OLD_DIR)
  if os.path.isdir(old) and not os.path.exists(live):
    os.rename(old, live)


def _swap_in(staging: str, root: str) -> None:
  """Replace <root>/offline with the staged maps. Two renames on one disk, so mapd never sees a half-filled folder."""
  new, live, old = os.path.join(staging, "offline"), os.path.join(root, "offline"), os.path.join(root, OLD_DIR)
  if not os.path.isdir(new):
    raise OSError("no map data was unpacked")
  shutil.rmtree(old, ignore_errors=True)
  had_maps = os.path.exists(live)
  if had_maps:
    os.rename(live, old)
  try:
    os.rename(new, live)
  except OSError:
    if had_maps:
      os.rename(old, live)
    raise
  shutil.rmtree(old, ignore_errors=True)


def download_tiles(tiles: list[Tile], root: str, on_progress: Callable[[int, int, int], None] | None = None) -> tuple[int, int]:
  """Download the tiles and, only once every one has arrived, replace the maps in <root>/offline with them.
  Tiles are unpacked into a staging folder first. The first tile that still fails after its retries (no signal, a server
  error) stops the download and leaves the maps already on the device exactly as they were, with no gaps.
  Calls on_progress(done, failed, total) after each tile. Returns (done, failed); failed is 0 or 1, and when it is 0 the
  new maps are in place."""
  _recover_interrupted_swap(root)
  staging = os.path.join(root, STAGING_DIR)
  shutil.rmtree(staging, ignore_errors=True)
  os.makedirs(staging)
  done = failed = 0
  total = len(tiles)
  try:
    if on_progress:
      on_progress(done, failed, total)
    for tile in tiles:
      if _download_one(tile, staging):
        done += 1
      else:
        failed += 1
      if on_progress:
        on_progress(done, failed, total)
      if failed:
        break
    if not failed and done:
      _swap_in(staging, root)
  finally:
    shutil.rmtree(staging, ignore_errors=True)
  return done, failed

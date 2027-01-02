#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import json
import time
import platform
import os
import glob
import shutil
import threading
from datetime import datetime

from openpilot.common.params import Params
from openpilot.common.realtime import Ratekeeper, config_realtime_process
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.selfdrived.alertmanager import set_offroad_alert
from openpilot.sunnypilot.mapd.live_map_data.osm_map_data import OsmMapData
from openpilot.common.hardware.hw import Paths
from openpilot.sunnypilot.mapd import AREA_MODE_AROUND, MAPD_PATH
from openpilot.sunnypilot.mapd.mapd_installer import VERSION, update_installed_version
from openpilot.sunnypilot.mapd.tile_download import download_tiles, last_known_position, tiles_around

# PFEIFER - MAPD {{
params = Params()
mem_params = Params("/dev/shm/params") if platform.system() != "Darwin" else params
# }} PFEIFER - MAPD


def get_files_for_cleanup() -> list[str]:
  paths = [
    f"{Paths.mapd_root()}/db",
    f"{Paths.mapd_root()}/v*"
  ]
  files_to_remove = []
  for path in paths:
    if os.path.exists(path):
      files = glob.glob(path + '/**', recursive=True)
      files_to_remove.extend(files)
  # check for version and mapd files
  if not os.path.isfile(MAPD_PATH):
    files_to_remove.append(MAPD_PATH)
  return files_to_remove


def cleanup_old_osm_data(files_to_remove: list[str]) -> None:
  for file in files_to_remove:
    # Remove trailing slash if path is file
    if file.endswith('/') and os.path.isfile(file[:-1]):
      file = file[:-1]
    # Try to remove as file or symbolic link first
    if os.path.islink(file) or os.path.isfile(file):
      os.remove(file)
    elif os.path.isdir(file):  # If it's a directory
      shutil.rmtree(file, ignore_errors=False)


def clear_downloaded_maps() -> None:
  """Deletes downloaded OSM map data and resets params."""
  path = f"{Paths.mapd_root()}/offline"
  if os.path.exists(path):
    shutil.rmtree(path, ignore_errors=True)

  for param in ("OsmDownloadedDate", "OsmLocal", "OsmLocationName", "OsmLocationTitle",
                "OsmStateName", "OsmStateTitle"):
    params.remove(param)

  cloudlog.info("mapd: downloaded maps cleared")


def request_refresh_osm_location_data(nations: list[str], states: list[str] | None = None) -> None:
  params.put("OsmDownloadedDate", str(datetime.now().timestamp()), block=True)
  params.put_bool("OsmDbUpdatesCheck", False, block=True)

  osm_download_locations = {
    "nations": nations,
    "states": states or []
  }

  print(f"Downloading maps for {json.dumps(osm_download_locations)}")
  mem_params.put("OSMDownloadLocations", osm_download_locations, block=True)


def filter_nations_and_states(nations: list[str], states: list[str] | None = None) -> tuple[list[str], list[str]]:
  """Filters and prepares nation and state data for OSM map download.

  If the nation is 'US' and a specific state is provided, the nation 'US' is removed from the list.
  If the nation is 'US' and the state is 'All', the 'All' is removed from the list.
  The idea behind these filters is that if a specific state in the US is provided,
  there's no need to download map data for the entire US. Conversely,
  if the state is unspecified (i.e., 'All'), we intend to download map data for the whole US,
  and 'All' isn't a valid state name, so it's removed.

  Parameters:
  nations (list): A list of nations for which the map data is to be downloaded.
  states (list, optional): A list of states for which the map data is to be downloaded. Defaults to None.

  Returns:
  tuple: Two lists. The first list is filtered nations and the second list is filtered states.
  """

  if "US" in nations and states and not any(x.lower() == "all" for x in states):
    # If a specific state in the US is provided, remove 'US' from nations
    nations.remove("US")
  elif "US" in nations and states and any(x.lower() == "all" for x in states):
    # If 'All' is provided as a state (case invariant), remove those instances from states
    states = [x for x in states if x.lower() != "all"]
  elif "US" not in nations and states and any(x.lower() == "all" for x in states):
    states.remove("All")
  return nations, states or []


class AreaDownloader:
  """Downloads the map tiles within OsmRadiusKm of the last known position, and replaces the maps on the device with
  them only if every tile arrives. Runs in its own thread so the live map data keeps flowing while it downloads."""
  def __init__(self, root: str | None = None):
    self._root = root or Paths.mapd_root()
    self._thread: threading.Thread | None = None

  @property
  def busy(self) -> bool:
    return self._thread is not None and self._thread.is_alive()

  def start(self) -> bool:
    if self.busy:
      return False
    position = last_known_position(params)
    if position is None:
      cloudlog.warning("mapd: no saved position, can't download maps around it")
      return False
    radius_km = params.get("OsmRadiusKm", return_default=True)
    tiles = tiles_around(position.latitude, position.longitude, radius_km)
    params.put_bool("OsmAreaDownloading", True, block=True)
    self._thread = threading.Thread(target=self._run, args=(tiles,), daemon=True)
    self._thread.start()
    return True

  @staticmethod
  def _write_progress(done: int, failed: int, total: int) -> None:
    # same shape mapd writes, so the settings screen's progress bar works unchanged
    params.put("OSMDownloadProgress", {"total_files": total, "downloaded_files": done, "failed_files": failed,
                                       "locations_to_download": ["AROUND"], "location_details": {}}, block=True)

  def _run(self, tiles) -> None:
    try:
      cloudlog.info(f"mapd: downloading {len(tiles)} map tiles around the last position")
      done, failed = download_tiles(tiles, self._root, self._write_progress)
      if failed or not done:
        # the old maps are untouched, and the date still says when they were downloaded
        cloudlog.warning(f"mapd: area download stopped after {done} of {len(tiles)} tiles, kept the maps already on the device")
        return
      params.put("OsmDownloadedDate", str(datetime.now().timestamp()), block=True)
      params.put_bool("OsmLocal", True, block=True)
      cloudlog.info(f"mapd: area download finished, {done} tiles, old maps replaced")
    except Exception:
      cloudlog.exception("mapd: area download failed")
    finally:
      params.put_bool("OsmAreaDownloading", False, block=True)


class PositionSaver:
  """Saves the car's position about once a minute while there is a GPS fix, fused or plain, so "Around Me" can be
  centered on it later while parked."""
  INTERVAL = 60.0

  def __init__(self):
    self._last_save = -self.INTERVAL

  def update(self, live_map, now: float) -> None:
    if not live_map.localizer_valid or live_map.last_position is None or now - self._last_save < self.INTERVAL:
      return
    position = live_map.last_position
    params.put("MapdLastPosition", json.dumps({"latitude": position.latitude, "longitude": position.longitude}), block=True)
    self._last_save = now


def update_osm_db(area_downloader: AreaDownloader | None = None) -> None:
  if params.get_bool("OsmDbUpdatesCheck") and params.get("OsmAreaMode", return_default=True) == AREA_MODE_AROUND:
    params.put_bool("OsmDbUpdatesCheck", False, block=True)
    cleanup_old_osm_data(get_files_for_cleanup())
    if area_downloader is not None:
      area_downloader.start()
  elif params.get_bool("OsmDbUpdatesCheck"):
    cleanup_old_osm_data(get_files_for_cleanup())
    country = params.get("OsmLocationName", return_default=True)
    state = params.get("OsmStateName", return_default=True)
    filtered_nations, filtered_states = filter_nations_and_states([country], [state])
    request_refresh_osm_location_data(filtered_nations, filtered_states)

  if not mem_params.get("OSMDownloadBounds"):
    mem_params.put("OSMDownloadBounds", "", block=True)

  # mapd reads LastGPSPosition from the memory params as JSON, and it is registered as BYTES upstream
  if not mem_params.get("LastGPSPosition"):
    mem_params.put("LastGPSPosition", b"{}", block=True)


def main_thread():
  update_installed_version(VERSION, params)
  config_realtime_process([0, 1, 2, 3], 5)

  rk = Ratekeeper(1, print_delay_threshold=None)
  live_map_sp = OsmMapData()
  area_downloader = AreaDownloader()
  position_saver = PositionSaver()

  # Create folder needed for OSM
  try:
    os.mkdir(Paths.mapd_root())
  except FileExistsError:
    pass
  except PermissionError:
    cloudlog.exception(f"mapd: failed to make {Paths.mapd_root()}")

  while True:
    show_alert = bool(get_files_for_cleanup() and params.get_bool("OsmLocal"))
    set_offroad_alert("Offroad_OSMUpdateRequired", show_alert, "This alert will be cleared when new maps are downloaded.")

    if params.get("Mapd_ClearCache"):
      clear_downloaded_maps()
      params.remove("Mapd_ClearCache")

    update_osm_db(area_downloader)
    live_map_sp.tick()
    position_saver.update(live_map_sp, time.monotonic())
    rk.keep_time()


def main():
  main_thread()


if __name__ == "__main__":
  main()

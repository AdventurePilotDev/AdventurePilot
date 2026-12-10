"""
"Around My Location" map downloads: which tiles are picked, how they are unpacked, and how mapd_manager starts them.
"""
import io
import json
import tarfile

import pytest
import requests

from openpilot.common.params import Params
from openpilot.sunnypilot.mapd import AREA_MODE_AROUND, AREA_MODE_COUNTRY, tile_download
from openpilot.sunnypilot.mapd.tile_download import TILE_DEGREES, download_tiles, last_known_position, tiles_around
from openpilot.sunnypilot.navd.helpers import Coordinate

TORONTO = (43.65, -79.38)


class TestTilesAround:
  def test_home_tile_first(self):
    tiles = tiles_around(*TORONTO, 250)
    assert tiles[0] == (42, -80)

  def test_tiles_on_the_grid_and_unique(self):
    tiles = tiles_around(*TORONTO, 800)
    assert len(tiles) == len(set(tiles))
    assert all(lat % TILE_DEGREES == 0 and lon % TILE_DEGREES == 0 for lat, lon in tiles)
    assert all(-90 <= lat <= 90 - TILE_DEGREES and -180 <= lon <= 180 - TILE_DEGREES for lat, lon in tiles)

  def test_bigger_radius_is_superset(self):
    small, big = set(tiles_around(*TORONTO, 50)), set(tiles_around(*TORONTO, 250))
    assert small < big

  def test_circle_not_box(self):
    # 250 km around Toronto touches 11 tiles; the bounding box would be 12 (the far corner is out of reach)
    assert len(tiles_around(*TORONTO, 250)) == 11

  def test_wraps_across_180(self):
    lons = {lon for _, lon in tiles_around(-17.7, 179.5, 300)}  # Fiji
    assert 178 in lons and -180 in lons

  def test_near_pole_takes_every_longitude(self):
    lons = {lon for _, lon in tiles_around(89.5, 10.0, 100)}
    assert lons == set(range(-180, 180, TILE_DEGREES))


def _tile_tar(members: dict[str, bytes]) -> bytes:
  buf = io.BytesIO()
  with tarfile.open(fileobj=buf, mode="w:gz") as tar:
    for name, data in members.items():
      info = tarfile.TarInfo(name)
      info.size = len(data)
      tar.addfile(info, io.BytesIO(data))
  return buf.getvalue()


class _FakeResponse:
  def __init__(self, body: bytes | None):
    self._body = body

  def __enter__(self):
    return self

  def __exit__(self, *args):
    return False

  def raise_for_status(self):
    if self._body is None:
      raise requests.HTTPError("404")

  def iter_content(self, chunk_size):
    yield self._body


@pytest.fixture
def fake_server(mocker):
  tiles = {
    tile_download.tile_url((42, -80)): _tile_tar({"offline/42/-80/a": b"road data", "../escape": b"bad", "offline/../../escape2": b"bad"}),
    tile_download.tile_url((44, -80)): _tile_tar({"offline/44/-80/b": b"more road data"}),
  }
  mocker.patch.object(tile_download.time, "sleep")
  mocker.patch.object(tile_download.requests, "get", side_effect=lambda url, **kw: _FakeResponse(tiles.get(url)))
  return tiles


def _old_maps(root):
  (root / "offline/40/-80").mkdir(parents=True)
  (root / "offline/40/-80/old").write_bytes(b"old road data")


class TestDownloadTiles:
  def test_all_tiles_replace_the_old_maps(self, tmp_path, fake_server):
    _old_maps(tmp_path)
    progress = []
    done, failed = download_tiles([(42, -80), (44, -80)], str(tmp_path), lambda *p: progress.append(p))
    assert (done, failed) == (2, 0)
    assert (tmp_path / "offline/42/-80/a").read_bytes() == b"road data"
    assert (tmp_path / "offline/44/-80/b").read_bytes() == b"more road data"
    assert not (tmp_path / "offline/40/-80").exists()  # replaced, not merged
    assert progress == [(0, 0, 2), (1, 0, 2), (2, 0, 2)]
    assert sorted(p.name for p in tmp_path.iterdir()) == ["offline"]  # no staging or old folder left behind

  def test_a_failed_tile_keeps_the_old_maps(self, tmp_path, fake_server):
    # no signal, or the server fails, part way through: the maps on the device must not be lost or left with gaps
    _old_maps(tmp_path)
    progress = []
    done, failed = download_tiles([(42, -80), (46, -80), (44, -80)], str(tmp_path), lambda *p: progress.append(p))
    assert (done, failed) == (1, 1)  # (46, -80) is not on the fake server, and the download stops there
    assert progress == [(0, 0, 3), (1, 0, 3), (1, 1, 3)]
    assert tile_download.requests.get.call_count == 2 + 2  # (42, -80) once, (46, -80) three tries, (44, -80) never
    assert (tmp_path / "offline/40/-80/old").read_bytes() == b"old road data"
    assert not (tmp_path / "offline/42/-80").exists()
    assert sorted(p.name for p in tmp_path.iterdir()) == ["offline"]

  def test_a_failed_first_download_leaves_no_maps_folder(self, tmp_path, fake_server):
    assert download_tiles([(46, -80)], str(tmp_path)) == (0, 1)
    assert list(tmp_path.iterdir()) == []

  def test_old_maps_kept_if_the_swap_fails(self, tmp_path, fake_server, mocker):
    _old_maps(tmp_path)
    real_rename = tile_download.os.rename
    def rename(src, dst):
      if src.endswith("area_staging/offline"):
        raise OSError("disk full")
      real_rename(src, dst)
    mocker.patch.object(tile_download.os, "rename", side_effect=rename)
    with pytest.raises(OSError):
      download_tiles([(42, -80)], str(tmp_path))
    assert (tmp_path / "offline/40/-80/old").read_bytes() == b"old road data"
    assert sorted(p.name for p in tmp_path.iterdir()) == ["offline"]

  def test_interrupted_swap_is_undone_on_the_next_download(self, tmp_path, fake_server):
    # power lost between the two renames: the old maps sit in offline_old and offline is missing
    (tmp_path / "offline_old/40/-80").mkdir(parents=True)
    (tmp_path / "offline_old/40/-80/old").write_bytes(b"old road data")
    download_tiles([(46, -80)], str(tmp_path))  # fails, so only the recovery runs
    assert (tmp_path / "offline/40/-80/old").read_bytes() == b"old road data"
    assert not (tmp_path / "offline_old").exists()

  def test_nothing_written_outside_the_map_folder(self, tmp_path, fake_server):
    root = tmp_path / "osm"
    root.mkdir()
    download_tiles([(42, -80)], str(root))
    assert not (tmp_path / "escape").exists() and not (tmp_path / "escape2").exists()
    assert not (root / "escape").exists()


class TestMapdManagerAreaDownload:
  @pytest.fixture(autouse=True)
  def setup(self, mocker, tmp_path):
    from openpilot.sunnypilot.mapd import mapd_manager
    self.mm = mapd_manager
    self.params = Params()
    # mapd_manager opens its params at import; point it at this test's params folder
    mocker.patch.object(mapd_manager, "params", self.params)
    mocker.patch.object(mapd_manager, "mem_params", self.params)
    for key in ("OsmAreaMode", "OsmRadiusKm", "OsmDbUpdatesCheck", "OsmAreaDownloading", "OSMDownloadProgress", "OsmLocal",
                "OsmDownloadedDate", "LastGPSPositionFused", "MapdLastPosition"):
      self.params.remove(key)
    mapd_manager.mem_params.remove("OSMDownloadLocations")
    mocker.patch.object(mapd_manager, "cleanup_old_osm_data")
    self.root = tmp_path
    yield
    for key in ("OsmAreaMode", "OsmRadiusKm", "OsmDbUpdatesCheck", "OsmAreaDownloading", "OsmLocal", "OsmDownloadedDate",
                "LastGPSPositionFused", "MapdLastPosition"):
      self.params.remove(key)

  def _request_update(self, mode: int, position=TORONTO):
    self.params.put("OsmAreaMode", mode, block=True)
    if position:
      self.params.put("LastGPSPositionFused", json.dumps({"latitude": position[0], "longitude": position[1]}), block=True)
    self.params.put_bool("OsmDbUpdatesCheck", True, block=True)

  def test_around_mode_downloads_tiles_around_last_position(self, mocker):
    download = mocker.patch.object(self.mm, "download_tiles", return_value=(3, 0))
    self.params.put("OsmRadiusKm", 100, block=True)
    self._request_update(AREA_MODE_AROUND)

    downloader = self.mm.AreaDownloader(str(self.root))
    self.mm.update_osm_db(downloader)
    downloader._thread.join(5)

    tiles = download.call_args.args[0]
    assert tiles == tiles_around(*TORONTO, 100)
    assert self.params.get("OsmDownloadedDate")
    assert not self.params.get_bool("OsmDbUpdatesCheck")
    assert not self.params.get_bool("OsmAreaDownloading")
    assert self.params.get_bool("OsmLocal")
    assert not self.mm.mem_params.get("OSMDownloadLocations")  # mapd's country download was not asked for

  def test_failed_download_keeps_date_and_maps_flag(self, mocker):
    # the date must keep saying when the maps on the device were downloaded, not when a download last failed
    mocker.patch.object(self.mm, "download_tiles", return_value=(2, 1))
    self.params.put("OsmDownloadedDate", "1700000000.0", block=True)
    self.params.put_bool("OsmLocal", True, block=True)
    self._request_update(AREA_MODE_AROUND)
    downloader = self.mm.AreaDownloader(str(self.root))
    self.mm.update_osm_db(downloader)
    downloader._thread.join(5)
    assert self.params.get("OsmDownloadedDate") == "1700000000.0"
    assert self.params.get_bool("OsmLocal")
    assert not self.params.get_bool("OsmAreaDownloading")

  def test_old_maps_not_deleted_before_download(self, mocker):
    (self.root / "offline").mkdir()
    seen = []
    mocker.patch.object(self.mm, "download_tiles", side_effect=lambda *a: seen.append((self.root / "offline").exists()) or (1, 0))
    self._request_update(AREA_MODE_AROUND)
    downloader = self.mm.AreaDownloader(str(self.root))
    self.mm.update_osm_db(downloader)
    downloader._thread.join(5)
    assert seen == [True]

  def test_progress_has_the_shape_the_settings_screen_reads(self):
    self.mm.AreaDownloader._write_progress(2, 1, 5)
    progress = self.params.get("OSMDownloadProgress")
    assert progress["total_files"] == 5 and progress["downloaded_files"] == 2

  def test_no_position_downloads_nothing(self, mocker):
    download = mocker.patch.object(self.mm, "download_tiles")
    self._request_update(AREA_MODE_AROUND, position=None)
    downloader = self.mm.AreaDownloader(str(self.root))
    self.mm.update_osm_db(downloader)
    assert not downloader.busy and not download.called
    assert not self.params.get_bool("OsmAreaDownloading")

  def test_country_mode_unchanged(self, mocker):
    self.params.put("OsmLocationName", "CA", block=True)
    self.params.put("OsmStateName", "All", block=True)
    download = mocker.patch.object(self.mm, "download_tiles")
    self._request_update(AREA_MODE_COUNTRY)
    self.mm.update_osm_db(self.mm.AreaDownloader(str(self.root)))
    assert not download.called
    assert self.mm.mem_params.get("OSMDownloadLocations") == {"nations": ["CA"], "states": []}
    self.mm.mem_params.remove("OSMDownloadLocations")
    self.params.remove("OsmLocationName")
    self.params.remove("OsmStateName")


  def test_any_gps_fix_position_is_used(self, mocker):
    # MapdLastPosition (any GPS fix) wins over the fuser's position, which may be older or missing
    download = mocker.patch.object(self.mm, "download_tiles", return_value=(1, 0))
    self.params.put("OsmRadiusKm", 50, block=True)
    self.params.put("MapdLastPosition", json.dumps({"latitude": 51.05, "longitude": -114.07}), block=True)
    self._request_update(AREA_MODE_AROUND)  # also writes Toronto as LastGPSPositionFused
    downloader = self.mm.AreaDownloader(str(self.root))
    self.mm.update_osm_db(downloader)
    downloader._thread.join(5)
    assert download.call_args.args[0] == tiles_around(51.05, -114.07, 50)


class _FakeLiveMap:
  def __init__(self, valid, position):
    self.localizer_valid, self.last_position = valid, position


class TestPositionSaver:
  @pytest.fixture(autouse=True)
  def setup(self, mocker):
    from openpilot.sunnypilot.mapd import mapd_manager
    self.params = Params()
    mocker.patch.object(mapd_manager, "params", self.params)
    self.params.remove("MapdLastPosition")
    self.saver = mapd_manager.PositionSaver()
    yield
    self.params.remove("MapdLastPosition")

  def _saved(self):
    return last_known_position(self.params)

  def test_saves_with_a_fix(self):
    self.saver.update(_FakeLiveMap(True, Coordinate(43.65, -79.38)), now=100.0)
    pos = self._saved()
    assert (pos.latitude, pos.longitude) == (43.65, -79.38)

  def test_nothing_without_a_fix(self):
    self.saver.update(_FakeLiveMap(False, Coordinate(43.65, -79.38)), now=100.0)
    self.saver.update(_FakeLiveMap(True, None), now=200.0)
    assert self._saved() is None

  def test_at_most_once_a_minute(self):
    self.saver.update(_FakeLiveMap(True, Coordinate(43.65, -79.38)), now=100.0)
    self.saver.update(_FakeLiveMap(True, Coordinate(45.0, -75.0)), now=130.0)
    assert self._saved().latitude == 43.65
    self.saver.update(_FakeLiveMap(True, Coordinate(45.0, -75.0)), now=161.0)
    assert self._saved().latitude == 45.0


def test_last_known_position_fallback_and_bad_data():
  params = Params()
  params.remove("MapdLastPosition")
  params.remove("LastGPSPositionFused")
  assert last_known_position(params) is None
  params.put("LastGPSPositionFused", json.dumps({"latitude": 1.0, "longitude": 2.0}), block=True)
  assert last_known_position(params).latitude == 1.0
  params.put("MapdLastPosition", "not json", block=True)
  assert last_known_position(params).latitude == 1.0  # bad saved value skipped
  params.remove("MapdLastPosition")
  params.remove("LastGPSPositionFused")


def test_unregistered_position_key_is_skipped(mocker):
  # a build without one of the position keys must not crash the settings screen or mapd
  mocker.patch.object(tile_download, "POSITION_PARAMS", ("NotARealPositionKey", "MapdLastPosition"))
  params = Params()
  params.put("MapdLastPosition", json.dumps({"latitude": 3.0, "longitude": 4.0}), block=True)
  assert last_known_position(params).latitude == 3.0
  params.remove("MapdLastPosition")

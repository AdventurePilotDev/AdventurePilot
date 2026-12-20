"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

The comma's own download of the pick: the pieces over a real HTTP server on
localhost, the Wi-Fi policy over a fake route table, and the fetch run's
record and exit status over the fake adapter.
"""
from __future__ import annotations

import hashlib
import http.server
import os
import tempfile
import threading
import unittest
from pathlib import Path
from unittest import mock

from jetlink.comma import network
from jetlink.openpilot import fetch
from jetlink.registry.index import NetworkError, Pointer, VerifyError
from tests.openpilot.fakes import OpenpilotTest

ROUTE_HEADER = 'Iface\tDestination\tGateway\tFlags\tRefCnt\tUse\tMetric\tMask\tMTU\tWindow\tIRTT\n'


def route_table(*routes: tuple[str, int]) -> str:
  """/proc/net/route with a default route per (iface, metric), and a local one."""
  lines = [ROUTE_HEADER, 'usb0\t003CA8C0\t00000000\t0001\t0\t0\t0\t00FFFFFF\t0\t0\t0\n']
  lines += [f'{iface}\t00000000\t0101A8C0\t0003\t0\t0\t{metric}\t00000000\t0\t0\t0\n' for iface, metric in routes]
  return ''.join(lines)


class Server:
  """An HTTP server for one body that answers ranges, as a CDN does. `fail`
  is how many ranged requests to drop mid-piece; `ranges` False sends 200
  with the whole body, as a server without them does."""

  def __init__(self, body: bytes, *, ranges: bool = True):
    self.body = body
    self.ranges = ranges
    self.fail = 0
    self.requests: list[str] = []
    server = self

    class Handler(http.server.BaseHTTPRequestHandler):
      def log_message(self, *args):
        pass

      def do_GET(self):
        rng = self.headers.get('Range')
        server.requests.append(rng or '')
        if rng and server.ranges:
          start, end = (int(x) for x in rng.removeprefix('bytes=').split('-'))
          end = min(end, len(server.body) - 1)
          chunk = server.body[start:end + 1]
          self.send_response(206)
          self.send_header('Content-Range', f'bytes {start}-{end}/{len(server.body)}')
          self.send_header('Content-Length', str(len(chunk)))
          self.end_headers()
          if server.fail > 0 and start > 0:
            server.fail -= 1
            self.wfile.write(chunk[:len(chunk) // 2])
            self.wfile.flush()
            self.connection.close()
            return
          self.wfile.write(chunk)
          return
        self.send_response(200)
        self.send_header('Content-Length', str(len(server.body)))
        self.end_headers()
        self.wfile.write(server.body)

    self.httpd = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Handler)
    self.url = f'http://127.0.0.1:{self.httpd.server_address[1]}/model.onnx'
    threading.Thread(target=self.httpd.serve_forever, daemon=True).start()

  def close(self):
    self.httpd.shutdown()
    self.httpd.server_close()


class DownloadTest(unittest.TestCase):
  PIECE = 4096

  def setUp(self):
    self.tmp = Path(tempfile.mkdtemp())
    self.body = os.urandom(self.PIECE * 5 + 123)
    self.pointer = Pointer(hashlib.sha256(self.body).hexdigest(), len(self.body))
    self.dest = self.tmp / 'model.onnx'

  def serve(self, **kw) -> Server:
    server = Server(self.body, **kw)
    self.addCleanup(server.close)
    return server

  def download(self, server: Server, **kw) -> fetch.ParallelDownload:
    kw.setdefault('piece', self.PIECE)
    return fetch.ParallelDownload(server.url, self.pointer, self.dest, **kw)


class TestParallelDownload(DownloadTest):
  def test_the_pieces_land_whole_and_hashed(self):
    server = self.serve()
    reports = []
    path = self.download(server, report=lambda *a: reports.append(a)).run()
    self.assertEqual(path, self.dest)
    self.assertEqual(self.dest.read_bytes(), self.body)
    # one ranged request a piece, and nothing left beside the model
    self.assertEqual(len(server.requests), 6)
    self.assertEqual(sorted(p.name for p in self.tmp.iterdir()), ['model.onnx'])

  def test_whole_pieces_are_kept_across_attempts(self):
    # a network that drops: the first attempt keeps the pieces it finished,
    # the second asks for the rest only
    server = self.serve()
    server.fail = 10
    with self.assertRaises(NetworkError):
      self.download(server, connections=1).run()
    kept = fetch.ParallelDownload(server.url, self.pointer, self.dest, piece=self.PIECE)
    kept._load()
    self.assertIn(0, kept.done)
    server.fail = 0
    server.requests.clear()
    self.download(server).run()
    self.assertEqual(self.dest.read_bytes(), self.body)
    self.assertNotIn(f'bytes=0-{self.PIECE - 1}', server.requests)

  def test_a_sequential_part_is_taken_as_a_prefix(self):
    # what lfs.lfs_download left: its whole pieces count, the rest is fetched
    part = self.dest.with_name(self.dest.name + '.part')
    part.write_bytes(self.body[:self.PIECE * 2 + 10])
    server = self.serve()
    self.download(server).run()
    self.assertEqual(self.dest.read_bytes(), self.body)
    self.assertFalse(part.exists())
    self.assertNotIn(f'bytes=0-{self.PIECE - 1}', server.requests)
    self.assertNotIn(f'bytes={self.PIECE}-{2 * self.PIECE - 1}', server.requests)

  def test_bytes_that_hash_wrong_never_take_the_name(self):
    server = self.serve()
    self.pointer = Pointer('0' * 64, len(self.body))
    with self.assertRaises(VerifyError):
      self.download(server).run()
    self.assertFalse(self.dest.exists())
    self.assertEqual(list(self.tmp.iterdir()), [])

  def test_a_server_without_ranges_is_said(self):
    server = self.serve(ranges=False)
    with self.assertRaises(fetch.NoRanges):
      fetch.resolve_url(server.url)
    with self.assertRaises(fetch.NoRanges):
      self.download(server).run()

  def test_a_redirect_is_followed_once(self):
    server = self.serve()
    self.assertEqual(fetch.resolve_url(server.url), server.url)

  def test_a_network_it_may_not_use_stops_it(self):
    server = self.serve()
    with self.assertRaises(fetch.NotAllowed) as caught:
      self.download(server, block=lambda: fetch.OFFLINE, connections=1).run()
    self.assertEqual(caught.exception.reason, fetch.OFFLINE)

  def test_a_stop_is_a_stop(self):
    server = self.serve()
    with self.assertRaises(fetch.Stopped):
      self.download(server, block=lambda: 'stopped', connections=1).run()


class TestRoutes(unittest.TestCase):
  def table(self, text: str) -> Path:
    path = Path(tempfile.mkdtemp()) / 'route'
    path.write_text(text)
    return path

  def test_the_lowest_metric_default_route_decides(self):
    self.assertEqual(network.route_kind(self.table(route_table(('wlan0', 600), ('rmnet_data0', 1000)))), network.WIFI)
    self.assertEqual(network.route_kind(self.table(route_table(('rmnet_data0', 1000)))), network.CELL)
    self.assertEqual(network.route_kind(self.table(route_table(('eth0', 100), ('wlan0', 600)))), network.WIFI)

  def test_no_default_route_is_offline(self):
    # the gadget's usb0 is local, never a way out
    self.assertEqual(network.route_kind(self.table(route_table())), network.NONE)

  def test_no_route_table_is_free_to_use(self):
    self.assertEqual(network.route_kind(Path(tempfile.mkdtemp()) / 'missing'), network.UNKNOWN)
    self.assertIsNone(network.route_mark(Path(tempfile.mkdtemp()) / 'missing'))

  def test_an_unknown_interface_is_used(self):
    self.assertEqual(network.route_kind(self.table(route_table(('tun0', 50)))), network.UNKNOWN)


class TestPolicy(OpenpilotTest):
  def route(self, *routes):
    network.ROUTES.write_text(route_table(*routes))

  def test_wifi_is_used(self):
    self.route(('wlan0', 600))
    self.assertIsNone(fetch.network_block())

  def test_cellular_is_used(self):
    self.route(('rmnet_data0', 1000))
    self.assertIsNone(fetch.network_block())

  def test_no_route_is_offline(self):
    self.route()
    self.assertEqual(fetch.network_block(), fetch.OFFLINE)


class TestFetchRun(OpenpilotTest):
  MODEL = {'name': 'Light Speed 2', 'ref': 'b' * 40, 'oid': 'a' * 64, 'size': 4096}

  def setUp(self):
    super().setUp()
    self.op.set_mode('usb')
    self.patch(self.parts.models, 'selected_model', return_value=dict(self.MODEL))
    network.ROUTES.write_text(route_table(('wlan0', 600)))
    self.run_ = fetch.FetchRun(self.parts)

  def record(self) -> dict | None:
    return self.op.get(self.op.keys.fetch)

  def test_nothing_picked_is_nothing_to_do(self):
    self.parts.models.selected_model.return_value = None
    self.assertEqual(self.run_.run(), fetch.EXIT_NOTHING)

  def test_a_model_built_on_the_jetson_is_not_fetched(self):
    self.patch(self.parts.spec, 'engine_ready_for', return_value=True)
    with mock.patch.object(self.parts.models, 'fetch_shipped_model') as download:
      self.assertEqual(self.run_.run(), fetch.EXIT_NOTHING)
    download.assert_not_called()

  def test_a_download_is_told_of_and_cleared_once_done(self):
    def download(**kw):
      kw['transfer'](fetch.DOWNLOADING, 1024, 4096, 2048.0)
      self.seen = self.record()
      return Path('/m.onnx')

    with mock.patch.object(self.parts.models, 'fetch_shipped_model', side_effect=download) as fetched:
      self.assertEqual(self.run_.run(), fetch.EXIT_FETCHED)
    self.assertEqual(self.seen['state'], fetch.DOWNLOADING)
    self.assertEqual((self.seen['got'], self.seen['total'], self.seen['name']), (1024, 4096, 'Light Speed 2'))
    self.assertEqual(self.seen['speed'], 2048)
    self.assertEqual(self.seen['pid'], os.getpid())
    # retried without end, until the run is stopped
    self.assertIsNotNone(fetched.call_args.kwargs['delays'])
    # done: the record goes
    self.assertIsNone(self.record())

  def test_cellular_downloads(self):
    network.ROUTES.write_text(route_table(('rmnet_data0', 1000)))
    with mock.patch.object(self.parts.models, 'fetch_shipped_model', return_value=Path('/m.onnx')) as download:
      self.assertEqual(self.run_.run(), fetch.EXIT_FETCHED)
    download.assert_called_once()

  def test_no_network_waits_without_starting(self):
    network.ROUTES.write_text(route_table())
    with mock.patch.object(self.parts.models, 'fetch_shipped_model') as download:
      self.assertEqual(self.run_.run(), fetch.EXIT_WAITING)
    download.assert_not_called()
    self.assertEqual(self.record()['state'], fetch.OFFLINE)

  def test_the_network_going_mid_download_waits(self):
    with mock.patch.object(self.parts.models, 'fetch_shipped_model', side_effect=fetch.NotAllowed(fetch.OFFLINE)):
      self.assertEqual(self.run_.run(), fetch.EXIT_WAITING)
    self.assertEqual(self.record()['state'], fetch.OFFLINE)

  def test_a_stop_leaves_it_for_the_next_run(self):
    with mock.patch.object(self.parts.models, 'fetch_shipped_model', side_effect=fetch.Stopped('stopped')):
      self.assertEqual(self.run_.run(), fetch.EXIT_UNFINISHED)

  def test_a_failure_is_said(self):
    with mock.patch.object(self.parts.models, 'fetch_shipped_model', side_effect=VerifyError('bad bytes')):
      self.assertEqual(self.run_.run(), fetch.EXIT_UNFINISHED)
    self.assertEqual(self.record()['state'], fetch.FAILED)

  def test_the_record_is_written_as_the_percent_moves(self):
    # a param write is a file and an fsync: not one a tick for minutes of driving
    self.run_.model = dict(self.MODEL)
    with mock.patch.object(self.op, 'put', wraps=self.op.put) as put:
      for got in (0, 10, 20, 41, 50):
        self.run_.note(fetch.DOWNLOADING, got, 4096, 1.0)
      self.run_.note(fetch.VERIFYING, 50, 4096, 0.0)
    self.assertEqual(put.call_count, 3)

  def test_a_retry_says_how_long(self):
    self.run_.model = dict(self.MODEL)
    self.run_.retrying(NetworkError('reset'), 20.0)
    self.assertEqual((self.record()['state'], self.record()['retry_s']), (fetch.RETRYING, 20))


class TestTheRecordInTheSnapshot(OpenpilotTest):
  def setUp(self):
    super().setUp()
    self.op.set_mode('usb')

  def test_a_download_whose_run_is_gone_is_no_record(self):
    from jetlink.openpilot.status import fetch_record
    self.op.put(self.op.keys.fetch, {'state': fetch.DOWNLOADING, 'pid': os.getpid()})
    self.assertEqual(fetch_record(self.parts, 'usb')['state'], fetch.DOWNLOADING)
    self.op.put(self.op.keys.fetch, {'state': fetch.DOWNLOADING, 'pid': 2 ** 22 + 7})
    self.assertIsNone(fetch_record(self.parts, 'usb'))

  def test_a_waiting_one_stands_on_its_own(self):
    from jetlink.openpilot.status import fetch_record
    self.op.put(self.op.keys.fetch, {'state': fetch.OFFLINE, 'pid': 2 ** 22 + 7})
    self.assertEqual(fetch_record(self.parts, 'usb')['state'], fetch.OFFLINE)
    self.assertIsNone(fetch_record(self.parts, 'ios'), 'a phone fetches its own')


if __name__ == '__main__':
  unittest.main()

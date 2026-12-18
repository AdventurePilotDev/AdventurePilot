#!/usr/bin/env python3
"""
Copyright (c) 2026-, Zeph Leggett.

This file is part of jetlink and is licensed under the MIT License.
See the LICENSE file in the root directory for more details.

Writes JetlinkKit/Sources/JetlinkKit/Pinned.swift: the constants the Swift
server must share with the comma's Python, as the Python defines them.

  .venv/bin/python JetlinkKit/Scripts/make_pins.py [--out FILE]

Python is the source for those. The Swift constants (Wire.version,
Wire.maxMessage and the rest) are tested against Pinned in the Swift suites,
and tests/test_conformance.py fails when the committed file is not what this
script writes now. docs/conformance.md has the whole story.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
# This checkout's jetlink and tests, ahead of any jetlink the environment has
# installed: a venv's editable install can point at another checkout.
sys.path.insert(0, str(ROOT))
OUT = ROOT / 'JetlinkKit' / 'Sources' / 'JetlinkKit' / 'Pinned.swift'
# The releases the fixtures were made with, onnxruntime's among them
FIXTURE_PINS = Path(__file__).resolve().parent / 'fixture-pins.txt'


def fixture_pins(path: Path = FIXTURE_PINS) -> dict[str, str]:
  """{package: version} from the pins file's `name==version` lines."""
  pins = {}
  for line in path.read_text().splitlines():
    line = line.split('#', 1)[0].strip()
    if line:
      name, _, version = line.partition('==')
      pins[name.strip()] = version.strip()
  return pins


def values() -> list[tuple[str, str, str, str]]:
  """(swift name, swift type, swift literal, where it is kept)."""
  from jetlink import __version__
  from jetlink import protocol as P
  from jetlink.spec import CHUNK, DEFAULT_FRAME_SKIP, MAX_EXTRA_ELEMENTS, MODEL_CONTEXT_FREQ, MODEL_RUN_FREQ, QUEUED_INPUTS, STATEFUL_INPUTS
  from jetlink.transport import base, tcp

  def hex32(v: int) -> str:
    text = f'{v:08X}'
    return f'0x{text[:4]}_{text[4:]}'

  def pairs(enum) -> str:
    rows = ''.join(f'    ("{m.name}", {int(m)}),\n' for m in enum)
    return f'[\n{rows}  ]'

  return [
    ('productVersion', 'String', f'"{__version__}"', 'jetlink.__version__'),
    ('magic', 'UInt32', hex32(P.MAGIC), 'jetlink.protocol.MAGIC'),
    ('protocolVersion', 'UInt16', str(P.VERSION), 'jetlink.protocol.VERSION'),
    ('headerSize', 'Int', str(P.HEADER_SIZE), 'jetlink.protocol.HEADER_SIZE'),
    ('packetMultiple', 'Int', str(P.PACKET_MULTIPLE), 'jetlink.protocol.PACKET_MULTIPLE'),
    ('gadgetTxAlign', 'Int', str(P.GADGET_TX_ALIGN), 'jetlink.protocol.GADGET_TX_ALIGN'),
    ('inferReqSize', 'Int', str(P.INFER_REQ_SIZE), 'jetlink.protocol.INFER_REQ_SIZE'),
    ('inferRespSize', 'Int', str(P.INFER_RESP_SIZE), 'jetlink.protocol.INFER_RESP_SIZE'),
    ('maxMessage', 'Int', str(base.MAX_MESSAGE), 'jetlink.transport.base.MAX_MESSAGE'),
    ('datagramMagic', 'UInt32', hex32(P.DATAGRAM_MAGIC), 'jetlink.protocol.DATAGRAM_MAGIC'),
    ('datagramHeaderSize', 'Int', str(P.DATAGRAM_HEADER_SIZE), 'jetlink.protocol.DATAGRAM_HEADER_SIZE'),
    ('datagramPayload', 'Int', str(P.DATAGRAM_PAYLOAD), 'jetlink.protocol.DATAGRAM_PAYLOAD'),
    ('framePartSize', 'Int', str(P.FRAME_PART_SIZE), 'jetlink.protocol.FRAME_PART_SIZE'),
    ('framePieceSize', 'Int', str(P.FRAME_PIECE_SIZE), 'jetlink.protocol.FRAME_PIECE_SIZE'),
    ('framePartMaxPieces', 'Int', str(P.FRAME_PART_MAX_PIECES), 'jetlink.protocol.FRAME_PART_MAX_PIECES'),
    ('framePartRestart', 'UInt32', str(P.FRAME_PART_RESTART), 'jetlink.protocol.FRAME_PART_RESTART'),
    ('defaultPort', 'UInt16', str(tcp.DEFAULT_PORT), 'jetlink.transport.tcp.DEFAULT_PORT'),
    ('messageTypes', '[(name: String, value: UInt16)]', pairs(P.Msg), 'jetlink.protocol.Msg'),
    ('flags', '[(name: String, value: UInt32)]', pairs(P.Flag), 'jetlink.protocol.Flag'),
    ('statuses', '[(name: String, value: UInt32)]', pairs(P.Status), 'jetlink.protocol.Status'),
    ('usbVendorID', 'UInt16', f'0x{P.USB_VID:04X}', 'jetlink.protocol.USB_VID'),
    ('usbProductID', 'UInt16', f'0x{P.USB_PID:04X}', 'jetlink.protocol.USB_PID'),
    ('usbVendorClass', '[UInt8]', '[' + ', '.join(f'0x{v:02X}' for v in P.USB_VENDOR_CLASS) + ']',
     'jetlink.protocol.USB_VENDOR_CLASS'),
    ('usbMaxPacket', 'Int', str(P.USB_MAX_PACKET), 'jetlink.protocol.USB_MAX_PACKET'),
    ('usbSpeedMedia', '[String: String]',
     '[\n' + ''.join(f'    "{k}": "{v}",\n' for k, v in base.USB_MEDIA.items()) + '  ]', 'jetlink.transport.base.USB_MEDIA'),
    ('cableAddress', 'String', f'"{tcp.CABLE_ADDRESS}"', 'jetlink.transport.tcp.CABLE_ADDRESS'),
    ('leaveReasons', '[String]', '[' + ', '.join(f'"{r}"' for r in P.LEAVE_REASONS) + ']', 'jetlink.protocol.LEAVE_REASONS'),
    ('modelRunFrequency', 'Int', str(MODEL_RUN_FREQ), 'jetlink.spec.MODEL_RUN_FREQ'),
    ('modelContextFrequency', 'Int', str(MODEL_CONTEXT_FREQ), 'jetlink.spec.MODEL_CONTEXT_FREQ'),
    ('defaultFrameSkip', 'Int', str(DEFAULT_FRAME_SKIP), 'jetlink.spec.DEFAULT_FRAME_SKIP'),
    ('uploadChunk', 'Int', str(CHUNK), 'jetlink.spec.CHUNK'),
    ('statefulInputs', '[String]', '[' + ', '.join(f'"{n}"' for n in sorted(STATEFUL_INPUTS)) + ']', 'jetlink.spec.STATEFUL_INPUTS'),
    ('queuedInputs', '[String]', '[' + ', '.join(f'"{n}"' for n in sorted(QUEUED_INPUTS)) + ']', 'jetlink.spec.QUEUED_INPUTS'),
    ('maxExtraElements', 'Int', str(MAX_EXTRA_ELEMENTS), 'jetlink.spec.MAX_EXTRA_ELEMENTS'),
    ('onnxruntimeVersion', 'String', f'"{fixture_pins()["onnxruntime"]}"',
     f'{FIXTURE_PINS.relative_to(ROOT)}: onnxruntime'),
  ]


def render() -> str:
  lines = [
    '// Generated by JetlinkKit/Scripts/make_pins.py from the Python in this',
    '// checkout. Do not edit: change the Python, run the script, commit both.',
    '// docs/conformance.md says what each value pins and how.',
    '',
    "/// The constants the Swift server shares with the comma's Python, as the",
    '/// Python defines them. Each Swift constant that means the same thing is',
    '/// tested against these, and the Python tests that this file is current.',
    'public enum Pinned {',
  ]
  for name, kind, literal, source in values():
    lines.append(f'  /// {source}')
    lines.append(f'  public static let {name}: {kind} = {literal}')
  lines.append('}')
  return '\n'.join(lines) + '\n'


def generate(out: Path = OUT) -> None:
  out.parent.mkdir(parents=True, exist_ok=True)
  out.write_text(render())


if __name__ == '__main__':
  parser = argparse.ArgumentParser(description='Writes the constants Swift pins to the Python.')
  parser.add_argument('--out', type=Path, default=OUT, help='the Swift file to write (default: Pinned.swift in JetlinkKit)')
  generate(parser.parse_args().out)

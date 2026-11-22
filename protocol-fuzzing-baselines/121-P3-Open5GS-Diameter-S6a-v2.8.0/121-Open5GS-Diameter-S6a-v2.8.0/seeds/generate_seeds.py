#!/usr/bin/env python3
"""Build deterministic Diameter/S6a frames from RFC and Open5GS dictionary layouts."""
from __future__ import annotations

import csv
import hashlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CORPUS = ROOT / "corpus"
CORPUS.mkdir(parents=True, exist_ok=True)
VENDOR = 10415
S6A_APP = 16777251


def avp(code: int, value: bytes, *, vendor: int | None = None, flags: int = 0x40) -> bytes:
    vendor_bytes = b"" if vendor is None else struct.pack(">I", vendor)
    if vendor is not None:
        flags |= 0x80
    length = 8 + len(vendor_bytes) + len(value)
    raw = struct.pack(">I", code) + bytes([flags]) + length.to_bytes(3, "big") + vendor_bytes + value
    return raw + b"\0" * ((-length) % 4)


def u32(code: int, number: int, *, vendor: int | None = None, flags: int = 0x40) -> bytes:
    return avp(code, struct.pack(">I", number), vendor=vendor, flags=flags)


def text(code: int, value: str, *, vendor: int | None = None, flags: int = 0x40) -> bytes:
    return avp(code, value.encode("ascii"), vendor=vendor, flags=flags)


def grouped(code: int, children: bytes, *, vendor: int | None = None) -> bytes:
    return avp(code, children, vendor=vendor, flags=0x40)


def message(command: int, app: int, body: bytes = b"", *, flags: int = 0xC0) -> bytes:
    length = 20 + len(body)
    return bytes([1]) + length.to_bytes(3, "big") + bytes([flags]) + command.to_bytes(3, "big") + struct.pack(">III", app, 0x11223344, 0x55667788) + body


session = text(263, "hss.example;mme.example;0001")
origin = text(264, "mme.example") + text(296, "example")
dest = text(283, "example")
auth_state = u32(277, 1)
username = text(1, "001010123456789")
vsai = grouped(260, u32(266, VENDOR) + u32(258, S6A_APP))
ulr_fields = u32(1405, 1, vendor=VENDOR, flags=0xC0) + avp(1407, b"\x00\xf1\x10", vendor=VENDOR, flags=0xC0) + u32(1032, 1004, vendor=VENDOR, flags=0xC0)
air_flags = u32(1679, 0, vendor=VENDOR, flags=0xC0)
requested_eutran = grouped(1408, u32(1410, 2, vendor=VENDOR, flags=0xC0), vendor=VENDOR)
rand = avp(1447, bytes(range(16)), vendor=VENDOR, flags=0xC0)
xres = avp(1448, bytes(range(8)), vendor=VENDOR, flags=0xC0)
autn = avp(1449, bytes(range(16, 32)), vendor=VENDOR, flags=0xC0)
kasme = avp(1450, bytes(range(32)), vendor=VENDOR, flags=0xC0)
vector = grouped(1414, rand + xres + autn + kasme, vendor=VENDOR)
auth_info = grouped(1413, vector, vendor=VENDOR)

seeds: dict[str, tuple[bytes, str, str]] = {
    "s6a-ulr-request.diam": (message(316, S6A_APP, session + vsai + auth_state + origin + dest + username + ulr_fields), "valid-framing", "Synthetic Update-Location-Request following Open5GS lib/diameter/s6a/dict.c command rule order and TS 29.272 AVPs."),
    "s6a-air-request.diam": (message(318, S6A_APP, session + vsai + auth_state + origin + dest + username + avp(1407, b"\x00\xf1\x10", vendor=VENDOR, flags=0xC0) + air_flags + requested_eutran), "valid-framing", "Synthetic Authentication-Information-Request; includes AIR-Flags and nested Requested-EUTRAN-Authentication-Info."),
    "s6a-aia-answer-vector.diam": (message(318, S6A_APP, session + u32(268, 2001) + auth_state + origin + auth_info, flags=0x40), "valid-framing", "Synthetic Authentication-Information-Answer with nested Authentication-Info/E-UTRAN-Vector and 3GPP vector AVPs."),
    "s6a-ula-answer.diam": (message(316, S6A_APP, session + vsai + u32(268, 2001) + auth_state + origin + u32(1406, 0, vendor=VENDOR, flags=0xC0), flags=0x40), "valid-framing", "Synthetic Update-Location-Answer with result and ULA-Flags."),
    "s6a-idr-command.diam": (message(319, S6A_APP, session + vsai + auth_state + origin + text(1, "001010123456789") + grouped(1400, b"", vendor=VENDOR)), "valid-framing", "Synthetic Insert-Subscriber-Data-Request shape with Subscription-Data grouped AVP boundary."),
    "diameter-base-cer.diam": (message(257, 0, origin + u32(266, 10415), flags=0x80), "valid-framing", "Synthetic RFC 6733 Capabilities-Exchange-Request base message (non-proxiable)."),
    "diameter-base-dwr.diam": (message(280, 0, origin + u32(278, 1)), "valid-framing", "Synthetic RFC 6733 Device-Watchdog-Request, dictionary-independent base command."),
    "unknown-optional-avp.diam": (message(316, S6A_APP, session + avp(0xF00001, b"unknown", flags=0x00)), "valid-framing", "Unknown optional AVP appended to an S6a command to exercise dictionary fallback."),
    "unknown-mandatory-avp.diam": (message(316, S6A_APP, session + avp(0xF00002, b"unknown", flags=0x40)), "valid-framing", "Unknown mandatory AVP in S6a message; semantic rejection path."),
    "s6a-wrong-application-id.diam": (message(316, 4, session + origin), "valid-framing", "S6a command code paired with a different Diameter application id."),
    "header-only-s6a.diam": (message(316, S6A_APP), "valid-framing", "20-byte Diameter header without AVPs; exercises command rule handling."),
    "bad-version.diam": (b"\x02" + message(280, 0, origin)[1:], "negative", "Only the RFC 6733 version octet is changed."),
    "truncated-header.diam": (message(280, 0, origin)[:19], "negative", "Truncated inside the fixed 20-byte Diameter header."),
    "message-length-below-header.diam": (message(280, 0)[:1] + (19).to_bytes(3, "big") + message(280, 0)[4:], "negative", "Declared Diameter message length is below the fixed header length."),
    "message-length-overrun.diam": (message(280, 0, origin)[:1] + (20 + len(origin) + 1).to_bytes(3, "big") + message(280, 0, origin)[4:], "negative", "Declared message length exceeds bytes supplied by one byte."),
    "truncated-avp-header.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00"), "negative", "Message body ends inside the fixed AVP header."),
    "avp-length-seven.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00\x00\x07"), "negative", "AVP declares length 7, below the base 8-byte AVP header."),
    "avp-length-overrun.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00\x00\x20"), "negative", "AVP declares more bytes than remain in the enclosing Diameter message."),
    "vendor-short-header.diam": (message(280, 0, b"\x00\x00\x01\x0c\xc0\x00\x00\x0c"), "negative", "Vendor flag set but AVP length is too short for vendor id and payload."),
    "grouped-truncated-child.diam": (message(318, S6A_APP, session + grouped(1414, b"\x00\x00\x05" , vendor=VENDOR)), "negative", "Nested E-UTRAN-Vector ends inside a child AVP header."),
    "concat-two-base-messages.diam": (message(280, 0, origin) + message(282, 0, u32(268, 2001), flags=0x40), "valid-framing", "Two complete RFC 6733 messages concatenated; target harness intentionally parses one message per input."),
}

with (ROOT / "SEED-MANIFEST.tsv").open("w", newline="", encoding="utf-8") as out:
    writer = csv.writer(out, delimiter="\t", lineterminator="\n")
    writer.writerow(["filename", "category", "bytes", "sha256", "basis"])
    for name, (data, category, basis) in sorted(seeds.items()):
        (CORPUS / name).write_bytes(data)
        writer.writerow([name, category, len(data), hashlib.sha256(data).hexdigest(), basis])
print(f"wrote {len(seeds)} deterministic Diameter/S6a seeds")

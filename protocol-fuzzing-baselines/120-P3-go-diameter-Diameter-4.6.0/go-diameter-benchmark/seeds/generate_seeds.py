#!/usr/bin/env python3
"""Generate reproducible Diameter parser seeds from RFC layouts and one upstream fixture."""
from __future__ import annotations

import csv
import hashlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CORPUS = ROOT / "corpus"
CORPUS.mkdir(parents=True, exist_ok=True)


def avp(code: int, value: bytes, flags: int = 0x40, vendor: int | None = None) -> bytes:
    vendor_bytes = b"" if vendor is None else struct.pack(">I", vendor)
    if vendor is not None:
        flags |= 0x80
    length = 8 + len(vendor_bytes) + len(value)
    encoded = struct.pack(">I", code) + bytes([flags]) + length.to_bytes(3, "big") + vendor_bytes + value
    return encoded + b"\0" * ((-length) % 4)


def u32(code: int, value: int, flags: int = 0x40) -> bytes:
    return avp(code, struct.pack(">I", value), flags)


def text(code: int, value: str, flags: int = 0x40) -> bytes:
    return avp(code, value.encode("ascii"), flags)


def message(command: int, app: int, body: bytes = b"", flags: int = 0xC0) -> bytes:
    length = 20 + len(body)
    return bytes([1]) + length.to_bytes(3, "big") + bytes([flags]) + command.to_bytes(3, "big") + struct.pack(">III", app, 0x10203040, 0x50607080) + body


common = text(264, "client.example") + text(296, "example")
session = text(263, "bench;client.example;1")
origin_state = u32(278, 1)

seeds: dict[str, tuple[bytes, str, str]] = {
    "upstream-test-cer.diam": ((ROOT / "source-testMessage-CER.bin").read_bytes(), "valid", "Exact 204-byte CER vector extracted from upstream diam/message_test.go; retain its released source bytes."),
    "base-cer-nonproxiable.diam": (message(257, 0, common, flags=0x80), "valid", "Synthetic RFC 6733 Capabilities-Exchange-Request; CER is non-proxiable."),
    "header-only-dwr.diam": (message(280, 0), "boundary", "RFC 6733 20-byte Diameter base header with zero-length payload."),
    "dwr-with-origin-state.diam": (message(280, 0, common + origin_state), "valid", "RFC 6733 Device-Watchdog-Request shape with Origin-Host, Origin-Realm and Origin-State-Id."),
    "dwa-answer.diam": (message(280, 0, u32(268, 2001), flags=0x40), "valid", "RFC 6733 Device-Watchdog-Answer shape with Result-Code."),
    "dpr-request.diam": (message(282, 0, common + u32(273, 0)), "valid", "RFC 6733 Disconnect-Peer-Request shape and Disconnect-Cause AVP."),
    "dpa-answer.diam": (message(282, 0, u32(268, 2001), flags=0x40), "valid", "RFC 6733 Disconnect-Peer-Answer shape."),
    "aa-request.diam": (message(265, 1, session + common + u32(258, 1)), "valid", "RFC 6733 NASREQ AA-Request base command and AVP framing."),
    "str-request.diam": (message(275, 0, session + common + u32(258, 1)), "valid", "RFC 6733 Session-Termination-Request framing."),
    "acr-request.diam": (message(271, 3, session + common + u32(259, 3)), "valid", "RFC 6733 Accounting-Request framing with Accounting-Record-Type."),
    "ccr-initial.diam": (message(272, 4, session + common + u32(416, 1) + u32(415, 0)), "valid", "RFC 4006 Credit-Control-Request INITIAL_REQUEST shape."),
    "cca-answer.diam": (message(272, 4, u32(268, 2001) + u32(416, 1) + u32(415, 0), flags=0), "valid", "RFC 4006 Credit-Control-Answer framing."),
    "unknown-command-optional-avp.diam": (message(0xABCDE, 0, avp(0xF00001, b"unknown", flags=0)), "valid", "Unknown command plus unknown optional AVP to exercise generic dictionary fallbacks."),
    "vendor-avp.diam": (message(280, 0, avp(999001, b"test", vendor=10415)), "valid", "Vendor-flagged AVP includes the extra four-byte Vendor-Id field."),
    "grouped-avp.diam": (message(257, 0, common + avp(260, u32(266, 10415) + u32(258, 4))), "valid", "Nested/grouped Vendor-Specific-Application-Id AVP with RFC base fields."),
}

# Header and AVP length boundaries are intentionally malformed and marked separately.
good = message(280, 0, u32(268, 2001), flags=0)
seeds.update({
    "bad-version.diam": (b"\x02" + good[1:], "negative", "Mutate only the RFC 6733 version octet."),
    "message-length-below-header.diam": (good[:1] + (19).to_bytes(3, "big") + good[4:], "negative", "Declared message length is one byte shorter than the 20-byte header."),
    "message-length-overrun.diam": (good[:1] + (len(good) + 1).to_bytes(3, "big") + good[4:], "negative", "Declared message length exceeds available bytes by one."),
    "message-length-underrun.diam": (good[:1] + (20).to_bytes(3, "big") + good[4:], "negative", "Header length omits a physically present AVP body."),
    "truncated-header.diam": (good[:19], "negative", "Truncate the fixed 20-byte Diameter header."),
    "truncated-avp-header.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00"), "negative", "Body ends inside the fixed AVP header."),
    "avp-length-below-header.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00\x00\x07"), "negative", "AVP length 7 is shorter than the base 8-byte AVP header."),
    "avp-length-overrun.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00\x00\x20"), "negative", "AVP length declares bytes beyond its enclosing message."),
    "vendor-avp-short-header.diam": (message(280, 0, b"\x00\x00\x01\x0c\xc0\x00\x00\x0c"), "negative", "V-bit set with a declared AVP too short for vendor id plus value."),
    "bad-avp-padding.diam": (message(280, 0, b"\x00\x00\x01\x0c\x40\x00\x00\x09x\xff\xff\xff"), "negative", "One-byte AVP payload with nonzero padding bytes."),
    "concatenated-three-messages.diam": (good + message(280, 0, common + origin_state) + message(282, 0, u32(268, 2001), flags=0), "valid", "Three complete RFC-shaped Diameter messages concatenated in stream order."),
})

manifest = ROOT / "SEED-MANIFEST.tsv"
with manifest.open("w", newline="", encoding="utf-8") as out:
    writer = csv.writer(out, delimiter="\t", lineterminator="\n")
    writer.writerow(["filename", "category", "bytes", "sha256", "basis"])
    for name, (data, category, basis) in sorted(seeds.items()):
        path = CORPUS / name
        path.write_bytes(data)
        writer.writerow([name, category, len(data), hashlib.sha256(data).hexdigest(), basis])

print(f"wrote {len(seeds)} deterministic Diameter seeds to {CORPUS}")

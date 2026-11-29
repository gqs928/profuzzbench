#!/usr/bin/env python3
"""Generate deterministic synthetic NTP messages for OpenNTPD 7.9p1."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path

MAX_UDP_PAYLOAD = 65507


def packet(length: int, version: int = 4, mode: int = 3, fill: int = 0x5A) -> bytes:
    data = bytearray(length)
    if length:
        data[0] = ((version & 7) << 3) | (mode & 7)
    for i in range(1, length):
        data[i] = (i * 31 + fill + version + mode) & 0xFF
    return bytes(data)


def main() -> int:
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent / "corpus"
    out.mkdir(parents=True, exist_ok=True)
    for path in out.glob("*.bin"):
        path.unlink()

    cases: list[tuple[str, bytes, str, str]] = []

    def add(name: str, data: bytes, expected: str, basis: str) -> None:
        cases.append((name, data, expected, basis))

    add("empty.bin", b"", "REJECT", "ntp_getmsg accepts only 48 or 68 bytes")
    for length, label in ((1, "one-byte"), (47, "header-minus-one"), (48, "header"),
                          (49, "header-plus-one"), (67, "auth-minus-one"),
                          (68, "auth-sized"), (69, "auth-plus-one")):
        add(f"{label}.bin", packet(length), "ACCEPT" if length in (48, 68) else "REJECT",
            f"exact parser length boundary: {length} bytes")

    # Header values are deliberately varied because ntp_getmsg() copies the
    # fixed struct and does not validate version, mode, leap, or stratum.
    for version in range(8):
        add(f"v{version}-48.bin", packet(48, version, version), "ACCEPT",
            "length-only entry: upstream function does not inspect version or mode")
    for mode in range(8):
        add(f"mode{mode}-68.bin", packet(68, 4, mode, 0xA3), "ACCEPT",
            "68-byte accepted length with varied NTP mode and trailing auth-sized bytes")

    add("forty-seven-byte-random-tail.bin", packet(47, 3, 5, 0x11), "REJECT",
        "invalid datagram length; parser returns before memcpy")
    add("sixty-seven-byte-random-tail.bin", packet(67, 7, 7, 0xE1), "REJECT",
        "invalid datagram length immediately below 68")
    add("sixty-nine-byte-random-tail.bin", packet(69, 0, 0, 0x72), "REJECT",
        "invalid datagram length immediately above 68")
    add("max-udp-payload.bin", packet(MAX_UDP_PAYLOAD), "REJECT",
        "maximum UDP payload supplied to bounded direct parser harness")
    add("one-over-udp-payload.bin", packet(MAX_UDP_PAYLOAD + 1), "OUTSIDE_DATAGRAM",
        "one byte above maximum IPv4 UDP payload; outside modeled domain")

    manifest = []
    for name, data, expected, basis in cases:
        (out / name).write_bytes(data)
        manifest.append({
            "filename": name,
            "size": len(data),
            "sha256": hashlib.sha256(data).hexdigest(),
            "expected_parser_result": expected,
            "construction_basis": basis,
            "synthetic": True,
            "source": "NTP wire layout from RFC 5905 and OpenNTPD 7.9p1 src/ntp_msg.c::ntp_getmsg()",
        })
    manifest_path = out.parent / "SEED-MANIFEST.json"
    manifest_path.write_text(json.dumps({
        "protocol": "NTP",
        "implementation": "OpenNTPD portable",
        "version": "7.9p1",
        "target": "src/ntp_msg.c::ntp_getmsg",
        "source_basis": ["RFC 5905", "OpenNTPD 7.9p1 exact length gate and ntp_msg struct"],
        "input_policy": "synthetic packet bytes; no captures, addresses, identities, or keys",
        "fixtures": manifest,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} fixtures in {out}; manifest={manifest_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

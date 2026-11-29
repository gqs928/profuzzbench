#!/usr/bin/env python3
"""Generate deterministic synthetic NTP wire packets for NTPsec 1.2.6."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path

RX_BUFF_SIZE = 48 + 24 + 4096


def packet(version: int, mode: int = 3, tail: bytes = b"", li: int = 0) -> bytes:
    header = bytearray(48)
    header[0] = ((li & 0x3) << 6) | ((version & 0x7) << 3) | (mode & 0x7)
    header[1] = 2
    header[2] = 6
    header[3] = 0xEC  # signed precision -20
    header[4:48] = bytes((i * 29 + version * 7 + mode) & 0xFF for i in range(44))
    return bytes(header) + tail


def main() -> int:
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent / "corpus"
    out.mkdir(parents=True, exist_ok=True)
    for existing in out.glob("*.bin"):
        existing.unlink()

    cases: list[tuple[str, bytes, str, str]] = []

    def add(name: str, data: bytes, expected: str, basis: str) -> None:
        cases.append((name, data, expected, basis))

    add("empty.bin", b"", "REJECT", "parser minimum-length check")
    add("one-byte.bin", b"\x23", "REJECT", "truncated fixed header")
    add("header-minus-one.bin", packet(4)[:47], "REJECT", "47-byte short of LEN_PKT_NOMAC=48")

    for version in (0, 1, 2, 3, 4):
        add(f"ntpv{version}-header-only.bin", packet(version), "ACCEPT",
            "48-byte header; parser has no version lower-bound check")
    for version in (5, 6, 7):
        add(f"ntpv{version}-unsupported.bin", packet(version), "REJECT",
            "version above NTP_VERSION=4")

    add("ntpv2-old-mac-6.bin", packet(2, tail=bytes(range(6))), "ACCEPT",
        "legacy NTPv2 six-byte authenticator case")
    add("ntpv1-old-mac-6.bin", packet(1, tail=bytes(range(6))), "REJECT",
        "six-byte authenticator is restricted to NTPv2")
    add("ntpv3-crypto-nak-4.bin", packet(3, tail=b"\x00\x00\x00\x00"), "ACCEPT",
        "four-byte crypto-NAK accepted from NTPv3")
    add("ntpv2-crypto-nak-4.bin", packet(2, tail=b"\x00\x00\x00\x00"), "REJECT",
        "four-byte crypto-NAK is not allowed before NTPv3")
    add("ntpv1-mac-20.bin", packet(1, tail=bytes(20)), "REJECT",
        "20-byte authenticator is not allowed before NTPv3")
    add("ntpv3-mac-20.bin", packet(3, tail=bytes(range(20))), "ACCEPT",
        "20-byte AES-128-CMAC/MD5-sized authenticator")
    add("ntpv2-mac-24.bin", packet(2, tail=bytes(24)), "REJECT",
        "24-byte authenticator is not allowed before NTPv3")
    add("ntpv4-mac-24.bin", packet(4, tail=bytes(range(24))), "ACCEPT",
        "24-byte SHA-1-sized authenticator")
    add("ntpv3-mssntp-72.bin", packet(3, tail=bytes((i ^ 0xA5) & 0xFF for i in range(72))), "ACCEPT",
        "72-byte MS-SNTP authenticator accepted only for NTPv3")
    add("ntpv4-long-mssntp-shaped-extension-120.bin", packet(4, tail=bytes(72)), "ACCEPT",
        "NTPv4 length 120 exceeds the 72-byte extension shortcut and returns before authenticator checks")
    add("ntpv4-auth-length-5.bin", packet(4, tail=bytes(5)), "REJECT",
        "unrecognized authenticator length")
    add("ntpv3-auth-length-73.bin", packet(3, tail=bytes(73)), "REJECT",
        "unrecognized authenticator length outside the NTPv4 extension shortcut")

    # NTPsec's parser uses MAX_MAC_LEN=24, so the NTPv4 extension shortcut
    # begins at total length 73 and returns before authenticator checks.
    add("ntpv4-ext-threshold-minus-one.bin", packet(4, tail=bytes(23)), "REJECT",
        "total length 71: immediately below LEN_PKT_NOMAC + MAX_MAC_LEN (72)")
    add("ntpv4-ext-threshold-exact.bin", packet(4, tail=bytes(24)), "ACCEPT",
        "total length 72: exact maximum-MAC boundary, accepted as 24-byte SHA-1-sized authenticator")
    add("ntpv4-ext-threshold-plus-one.bin", packet(4, tail=bytes(25)), "ACCEPT",
        "total length 73: first byte above the 72-byte extension shortcut threshold")
    malformed_ext = bytearray(73)
    malformed_ext[:4] = b"\x00\x01\x00\x03"  # invalid, non-4-byte field length
    add("ntpv4-malformed-extension-over-threshold.bin", packet(4, tail=bytes(malformed_ext)), "ACCEPT",
        "over-72-byte NTPv4 packet returns before extension-field framing is validated")
    valid_ext = bytearray(80)
    valid_ext[:4] = b"\x01\x02\x00\x08"
    add("ntpv4-extension-shaped-over-threshold.bin", packet(4, mode=4, tail=bytes(valid_ext)), "ACCEPT",
        "NTPv4 extension-shaped payload and server mode; parser only marks extensions present")

    add("ntpv4-maximum-recvbuf.bin", packet(4, tail=bytes(RX_BUFF_SIZE - 48)), "ACCEPT",
        "exact struct recvbuf receive-buffer limit")
    add("one-byte-over-recvbuf.bin", packet(4, tail=bytes(RX_BUFF_SIZE - 47)), "OUTSIDE_RECVBUF",
        "one byte beyond struct recvbuf.recv_buffer; harness boundary classification")

    manifest = []
    for name, data, expected, basis in cases:
        path = out / name
        path.write_bytes(data)
        manifest.append({
            "filename": name,
            "size": len(data),
            "sha256": hashlib.sha256(data).hexdigest(),
            "expected_parser_result": expected,
            "construction_basis": basis,
            "synthetic": True,
            "source": "RFC 5905 packet layout plus NTPsec 1.2.6 ntpd/ntp_proto.c::parse_packet()",
        })
    manifest_path = out.parent / "SEED-MANIFEST.json"
    manifest_path.write_text(json.dumps({
        "protocol": "NTP",
        "implementation": "NTPsec",
        "version": "1.2.6",
        "target": "ntpd/ntp_proto.c::parse_packet",
        "source_basis": ["RFC 5905", "NTPsec 1.2.6 parser branches and fixed recvbuf representation"],
        "input_policy": "synthetic wire-format bytes; no packet captures, identities, or real authentication keys",
        "fixtures": manifest,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} fixtures in {out}; manifest={manifest_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

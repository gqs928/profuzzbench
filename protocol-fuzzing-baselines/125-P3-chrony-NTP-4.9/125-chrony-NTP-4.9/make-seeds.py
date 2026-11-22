#!/usr/bin/env python3
"""Generate deterministic, synthetic NTP packet parser seeds for chrony 4.9."""
from __future__ import annotations

import hashlib
import json
import pathlib
import struct
import sys


HEADER = 48
NTP_VERSION = 4
NTP_MAX_PACKET = 48 + 1024 + (4 + 64)
RFC_BASIS = "RFC 5905 NTP header layout; RFC 7822 extension-field and MAC boundary rules; RFC 8915 NTS extension-field type assignments; chrony 4.9 ntp_core.c parse_packet() and test/unit/ntp_core.c behavior."


def header(version: int = 4, mode: int = 3) -> bytes:
    # LI=0, version in bits 3..5, mode in bits 0..2; ordinary synthetic header.
    return bytes([((version & 7) << 3) | (mode & 7), 0, 6, 0xEC]) + bytes(44)


def ef(kind: int, body: bytes) -> bytes:
    # NTP extension fields are four-byte aligned. Pad with synthetic zeroes.
    body += bytes((-len(body)) % 4)
    if len(body) < 12:
        body += bytes(12 - len(body))
    return struct.pack("!HH", kind, 4 + len(body)) + body


def packet(name: str, data: bytes, expected: str, reason: str) -> tuple[str, bytes, str, str]:
    if len(data) > NTP_MAX_PACKET:
        raise ValueError(f"{name} exceeds chrony NTP_Packet size")
    return name, data, expected, reason


def seeds() -> list[tuple[str, bytes, str, str]]:
    h4 = header(4, 3)
    p: list[tuple[str, bytes, str, str]] = []
    add = lambda name, data, expected, reason: p.append(packet(name, data, expected, reason))

    add("empty-datagram", b"", "reject", "Zero-byte datagram; minimum NTP header boundary.")
    add("short-header-1", b"\x23", "reject", "Truncated first-octet-only packet.")
    add("short-header-47", h4[:47], "reject", "One byte shorter than the 48-byte NTP header.")
    for version in range(1, 5):
        add(f"v{version}-client-header", header(version, 3), "accept", "Supported NTP version with a header-only client packet.")
    add("v4-server-header", header(4, 4), "accept", "Header-only server-mode packet.")
    add("v4-peer-header", header(4, 1), "accept", "Header-only active-peer packet.")
    add("v4-reserved-mode", header(4, 7), "accept", "Parser version/length seam does not validate mode semantics.")
    add("invalid-version-0", header(0, 3), "reject", "Version below chrony's supported minimum.")
    add("invalid-version-5", header(5, 3), "reject", "Version above chrony's supported maximum.")
    add("v4-unaligned-length", h4 + b"\x00", "reject", "NTP packet length not divisible by four.")

    add("v4-crypto-nak", h4 + bytes(4), "accept", "RFC 5905 crypto-NAK framing; four zero octets after header.")
    add("v4-min-mac-20", h4 + bytes(range(20)), "accept", "RFC 7822 lower NTPv4 MAC boundary.")
    add("v4-max-short-mac-24", h4 + bytes(range(24)), "accept", "RFC 7822 upper short NTPv4 MAC boundary.")
    add("v3-mac-20", header(3, 3) + bytes(range(20)), "accept", "NTPv3 trailing authentication bytes are treated as a MAC.")
    add("v3-short-trailer-4", header(3, 3) + bytes(4), "accept", "NTPv3 compatibility path with a short synthetic trailer.")

    add("v4-nts-unique-id", h4 + ef(0x0104, b"synthetic-id"), "accept", "RFC 8915 Unique Identifier extension type; opaque synthetic body.")
    add("v4-nts-cookie", h4 + ef(0x0204, b"synthetic-cookie"), "accept", "RFC 8915 Cookie extension type; opaque synthetic body.")
    add("v4-nts-cookie-placeholder", h4 + ef(0x0304, bytes(12)), "accept", "RFC 8915 Cookie Placeholder extension type.")
    add("v4-nts-authenticator", h4 + ef(0x0404, b"synthetic-auth"), "accept", "RFC 8915 Authenticator and Encrypted Extension Fields type; parser classification only, no cryptographic validation.")
    add("v4-unknown-extension", h4 + ef(0xA5A5, b"unknown-data"), "accept", "Structurally valid unknown NTPv4 extension type.")
    add("v4-two-extensions", h4 + ef(0x0104, b"id") + ef(0x0204, b"cookie"), "accept", "Two consecutive RFC 8915 extension fields.")
    add("v4-extension-plus-min-mac", h4 + ef(0x0104, b"id") + bytes(range(20)), "accept", "One NTS-type extension followed by the RFC 7822 minimum MAC.")
    add("v4-network-correction", h4 + ef(0x010A, bytes(24)), "accept", "Chrony's recognized Network Correction extension with its exact body width.")
    add("v4-experimental-mono-root", h4 + ef(0xF323, bytes.fromhex("f5bedd9a") + bytes(20)), "accept", "Chrony's experimental monotonic-root extension with expected magic and body width.")

    add("v4-short-remainder-4", h4 + bytes(4), "accept", "Four-byte remainder follows the parser's crypto-NAK/MAC framing path.")
    add("v4-short-remainder-8", h4 + bytes(8), "reject", "Too-short data for an NTPv4 extension field and shorter than MAC minimum.")
    add("v4-short-remainder-12", h4 + bytes(12), "reject", "Too-short data for an NTPv4 extension field and shorter than MAC minimum.")
    add("v4-short-remainder-16-invalid-ef", h4 + bytes(16), "reject", "Minimum-length extension region with zero declared field length.")
    add("v4-ef-length-4", h4 + struct.pack("!HH", 0xA5A5, 4) + bytes(24), "reject", "Extension header fits but chrony's minimum extension-field length is 16.")
    add("v4-ef-length-12", h4 + struct.pack("!HH", 0xA5A5, 12) + bytes(24), "reject", "Declared extension field is below chrony's 16-byte minimum.")
    add("v4-ef-length-unaligned", h4 + struct.pack("!HH", 0xA5A5, 17) + bytes(24), "reject", "Extension length is not four-byte aligned.")
    add("v4-ef-length-exceeds-packet", h4 + struct.pack("!HH", 0xA5A5, 64) + bytes(24), "reject", "Extension length exceeds remaining datagram bytes.")
    add("v4-ef-trailing-12", h4 + ef(0xA5A5, b"data") + bytes(12), "reject", "Valid extension followed by a 12-byte remainder that is neither a valid EF nor minimum MAC.")
    add("v4-max-extension-region", h4 + (ef(0xA5A5, b"") * 64) + ef(0xA5A5, bytes(64)), "accept", "Maximum-size NTP_Packet with aligned extension fields, exercising the upper buffer boundary.")

    return p


def main() -> None:
    out_dir = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else "seeds/corpus")
    manifest_path = pathlib.Path(sys.argv[2] if len(sys.argv) > 2 else "seeds/SEED-MANIFEST.json")
    out_dir.mkdir(parents=True, exist_ok=True)
    for old in out_dir.glob("*.bin"):
        old.unlink()
    rows = []
    for name, data, expected, reason in seeds():
        path = out_dir / f"{name}.bin"
        path.write_bytes(data)
        rows.append({"file": path.name, "length": len(data), "expected_parser_result": expected,
                     "basis": RFC_BASIS, "case_basis": reason,
                     "sha256": hashlib.sha256(data).hexdigest()})
    manifest_path.parent.mkdir(parents=True, exist_ok=True)
    manifest_path.write_text(json.dumps({"protocol": "NTP", "implementation": "chrony 4.9",
                                        "target": "parse_packet() in ntp_core.c",
                                        "seed_count": len(rows), "seed_basis": RFC_BASIS,
                                        "synthetic_only": True, "seeds": rows},
                                       indent=2) + "\n")
    print(f"generated {len(rows)} seeds under {out_dir}")


if __name__ == "__main__":
    main()

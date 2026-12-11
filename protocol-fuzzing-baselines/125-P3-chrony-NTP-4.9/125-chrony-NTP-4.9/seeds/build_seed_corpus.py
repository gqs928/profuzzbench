#!/usr/bin/env python3
"""Build deterministic NTPv4 extension-field seeds from RFC/source layouts."""

from hashlib import sha256
from pathlib import Path
import struct


ROOT = Path(__file__).resolve().parent
CORPUS = ROOT / "corpus"
NTP_HEADER = 48


def header(version: int = 4) -> bytes:
    data = bytearray(NTP_HEADER)
    data[0] = ((version & 7) << 3) | 3
    data[1] = 2
    data[2] = 6
    data[3] = 0xEC  # representative signed precision
    return bytes(data)


def field(field_type: int, declared_length: int, body: bytes = b"") -> bytes:
    return struct.pack("!HH", field_type & 0xFFFF, declared_length & 0xFFFF) + body


def build() -> None:
    CORPUS.mkdir(parents=True, exist_ok=True)
    mac20 = bytes.fromhex("00000001") + bytes(16)  # key ID plus 16-byte digest
    body12 = bytes(range(12))
    body16 = bytes(range(16))
    body28 = bytes(range(28))

    cases = [
        ("ntp-empty.bin", b"", "Empty datagram below the fixed-header boundary"),
        ("ntp-one-byte.bin", b"\x23", "One-byte datagram below the fixed-header boundary"),
        ("ntp-truncated-fixed-header-47.bin", header()[:47], "One byte short of the 48-byte fixed header"),
        ("ntpv4-header-only.bin", header(), "48-byte NTPv4 fixed header; no extension"),
        ("ntpv0-unsupported.bin", header(0), "Unsupported version below chrony's configured minimum"),
        ("ntpv1-legacy-mac.bin", header(1) + mac20, "NTPv1 header with a 20-byte legacy authenticator layout"),
        ("ntpv2-legacy-mac.bin", header(2) + mac20, "NTPv2 header with a 20-byte legacy authenticator layout"),
        ("ntpv3-ms-sntp-20.bin", header(3) + mac20, "NTPv3 20-byte MS-SNTP layout with nonzero key ID and zero digest"),
        ("ntpv3-ms-sntp-ext-72.bin", header(3) + bytes.fromhex("00000001") + bytes(68), "NTPv3 72-byte extended MS-SNTP layout"),
        ("ntpv3-legacy-mac-shaped.bin", header(3) + bytes(24), "NTPv3 with post-header bytes treated as legacy authenticator"),
        ("ntpv7-unsupported.bin", header(7), "Unsupported version above chrony's configured maximum"),
        ("ntpv5-extension-shaped.bin", header(5) + field(0x0104, 16, body12) + mac20, "Unsupported NTP version with otherwise valid extension layout"),
        ("ntpv4-crypto-nak.bin", header() + bytes(4), "Four-byte zero crypto NAK recognized before extension parsing"),
        ("ntpv4-mac-only-20.bin", header() + mac20, "20-byte NTP MAC boundary; too short to be an extension field"),
        ("ntpv4-mac-only-24.bin", header() + bytes(24), "24-byte NTPv4 MAC boundary"),
        ("ntpv4-remainder-exact-v4-mac-24.bin", header() + field(0x0000, 4) + bytes(20), "24-byte remainder equals the maximum deterministic NTPv4 MAC"),
        ("ntpv4-remainder-28-boundary.bin", header() + field(0x0000, 16, body12) + bytes(12), "28-byte remainder just exceeds MAC ambiguity threshold"),
        ("ntpv4-unknown-extension-16-plus-mac20.bin", header() + field(0x7FFE, 16, body12) + mac20, "Unknown type with minimum 16-byte extension and 20-byte MAC"),
        ("ntpv4-nts-unique-identifier.bin", header() + field(0x0104, 16, body12) + mac20, "RFC 8915 NTS Unique Identifier type and minimum extension size"),
        ("ntpv4-nts-cookie-32.bin", header() + field(0x0204, 32, body28) + mac20, "RFC 8915 NTS Cookie extension with 28-byte body"),
        ("ntpv4-nts-cookie-placeholder-16.bin", header() + field(0x0304, 16, body12) + mac20, "RFC 8915 NTS Cookie Placeholder extension"),
        ("ntpv4-nts-authenticator-16.bin", header() + field(0x0404, 16, body12) + mac20, "RFC 8915 Authenticator and Encrypted Extension Fields type"),
        ("ntpv4-two-fields-and-mac.bin", header() + field(0x7FFE, 16, body12) + field(0x0204, 16, body12) + mac20, "Two contiguous minimum-sized fields followed by a 20-byte MAC"),
        ("ntpv4-field-length-4.bin", header() + field(0x0104, 4) + bytes(24), "Structurally readable field header below NTP extension minimum"),
        ("ntpv4-field-length-8.bin", header() + field(0x0104, 8, bytes(4)) + bytes(20), "Aligned field length below NTP extension minimum"),
        ("ntpv4-field-length-12.bin", header() + field(0x0104, 12, bytes(8)) + bytes(20), "Largest aligned field length below NTP extension minimum"),
        ("ntpv4-field-length-zero.bin", header() + field(0x0104, 0) + bytes(24), "Zero declared field length"),
        ("ntpv4-field-length-unaligned-15.bin", header() + field(0x0104, 15, bytes(11)) + bytes(21), "Non-four-byte-aligned declared field length in a four-byte-aligned packet"),
        ("ntpv4-field-length-overrun.bin", header() + field(0x0104, 0x0100, body12) + bytes(20), "Declared extension length exceeds packet boundary"),
        ("ntpv4-field-length-ffff.bin", header() + field(0x0104, 0xFFFF, body12) + bytes(20), "Maximum 16-bit declared extension length"),
        ("ntpv4-minimum-field-no-tail.bin", header() + field(0x0104, 16, body12), "Minimum extension field with no bytes to disambiguate it from MAC"),
        ("ntpv4-field16-plus-mac16.bin", header() + field(0x0104, 16, body12) + bytes(16), "Minimum field with a 16-byte trailing authenticator-like tail"),
        ("ntpv4-cookie-plus-unique-and-mac.bin", header() + field(0x0204, 32, body28) + field(0x0104, 16, body12) + mac20, "Long NTS Cookie followed by Unique Identifier and MAC"),
        ("ntpv4-unaligned-packet-73.bin", header() + bytes(25), "NTPv4 datagram with non-four-byte-aligned total length"),
    ]

    rows = ["file\tbytes\tsha256\tconstruction_basis"]
    for name, data, basis in cases:
        (CORPUS / name).write_bytes(data)
        rows.append(f"{name}\t{len(data)}\t{sha256(data).hexdigest()}\t{basis}")
    (ROOT / "SEED-MANIFEST.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")


if __name__ == "__main__":
    build()

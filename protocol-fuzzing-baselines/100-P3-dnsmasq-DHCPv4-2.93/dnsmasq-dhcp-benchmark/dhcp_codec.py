#!/usr/bin/env python3
"""Small deterministic DHCPv4/BOOTP packet builder for seeds and smoke."""
from __future__ import annotations

import ipaddress

MAGIC_COOKIE = b"\x63\x82\x53\x63"
CLIENT_MAC = bytes.fromhex("020000000001")


def _options(items: list[tuple[int, bytes]], *, end: bool = True) -> bytes:
    out = bytearray()
    for code, value in items:
        if not 0 <= code <= 254 or len(value) > 255:
            raise ValueError("invalid DHCP option")
        out.extend((code, len(value)))
        out.extend(value)
    if end:
        out.append(255)
    return bytes(out)


def packet(
    message_type: int,
    *,
    xid: int = 0xD15EA5E0,
    ciaddr: str = "0.0.0.0",
    flags: int = 0,
    extra_options: list[tuple[int, bytes]] | None = None,
    raw_options: bytes | None = None,
    cookie: bool = True,
    file_field: bytes = b"",
) -> bytes:
    """Build a BOOTREQUEST with RFC 2131 fixed fields and option 53."""
    header = bytearray(236)
    header[0:4] = bytes((1, 1, 6, 0))
    header[4:8] = xid.to_bytes(4, "big")
    header[10:12] = flags.to_bytes(2, "big")
    header[12:16] = ipaddress.IPv4Address(ciaddr).packed
    header[28:34] = CLIENT_MAC
    if file_field:
        header[108:108 + min(128, len(file_field))] = file_field[:128]
    opts = raw_options if raw_options is not None else _options(
        [(53, bytes([message_type]))] + list(extra_options or [])
    )
    return bytes(header) + (MAGIC_COOKIE if cookie else b"") + opts


def dhcp_message_type(data: bytes) -> int | None:
    """Return option 53 while safely walking ordinary TLV options."""
    if len(data) < 240 or data[236:240] != MAGIC_COOKIE:
        return None
    offset = 240
    while offset < len(data):
        code = data[offset]
        offset += 1
        if code == 0:
            continue
        if code == 255:
            return None
        if offset >= len(data):
            return None
        length = data[offset]
        offset += 1
        if length > len(data) - offset:
            return None
        if code == 53 and length:
            return data[offset]
        offset += length
    return None

#!/usr/bin/env python3
"""Build deterministic Couchbase KV binary-protocol seed sequences."""
from __future__ import annotations

import hashlib
import json
import os
import struct
from pathlib import Path

SEEDS = Path(__file__).resolve().parent / "seeds"
USER = os.environ.get("COUCHBASE_USER", "Administrator").encode()
PASSWORD = os.environ.get("COUCHBASE_PASSWORD", "password").encode()
BUCKET = os.environ.get("COUCHBASE_BUCKET", "default").encode()
KEY = b"fuzz-key"


def packet(opcode: int, *, key: bytes = b"", extras: bytes = b"",
           value: bytes = b"", opaque: int = 1, cas: int = 0) -> bytes:
    body = extras + key + value
    if len(key) > 0xFFFF or len(body) > 0xFFFFFFFF or len(extras) > 0xFF:
        raise ValueError("binary request field exceeds protocol header capacity")
    return struct.pack(
        ">BBHBBHIIQ", 0x80, opcode, len(key), len(extras), 0, 0,
        len(body), opaque, cas,
    ) + body


def auth() -> bytes:
    return packet(0x21, key=b"PLAIN", value=b"\0" + USER + b"\0" + PASSWORD)


def select_bucket() -> bytes:
    return packet(0x89, key=BUCKET)


def storage(opcode: int, value: bytes, *, cas: int = 0) -> bytes:
    # SET/ADD/REPLACE have flags + expiration (8 bytes). APPEND has no extras.
    extras = struct.pack(">II", 0, 0) if opcode in (0x01, 0x02, 0x03) else b""
    return packet(opcode, key=KEY, extras=extras, value=value, cas=cas)


EXPECTED_EXTRAS = {
    0x00: 0,   # GET
    0x01: 8,   # SET
    0x02: 8,   # ADD
    0x03: 8,   # REPLACE
    0x04: 0,   # DELETE
    0x05: 20,  # INCREMENT
    0x08: 4,   # FLUSH (valid opcode; this implementation returns NOT_SUPPORTED)
    0x0A: 0,   # NOOP
    0x0E: 0,   # APPEND
    0x10: 0,   # STAT
    0x1C: 4,   # TOUCH
    0x20: 0,   # SASL_LIST_MECHS
    0x21: 0,   # SASL_AUTH
    0x89: 0,   # SELECT_BUCKET
}


def validate_sequence(data: bytes) -> None:
    """Reject malformed seed construction before writing the corpus."""
    pos = 0
    while pos < len(data):
        if len(data) - pos < 24 or data[pos] != 0x80:
            raise ValueError(f"invalid binary request header at offset {pos}")
        opcode = data[pos + 1]
        key_size = int.from_bytes(data[pos + 2:pos + 4], "big")
        extras_size = data[pos + 4]
        body_size = int.from_bytes(data[pos + 8:pos + 12], "big")
        if opcode not in EXPECTED_EXTRAS:
            raise ValueError(f"seed uses an unreviewed opcode 0x{opcode:02x}")
        if extras_size != EXPECTED_EXTRAS[opcode]:
            raise ValueError(
                f"opcode 0x{opcode:02x} has {extras_size} extras bytes; "
                f"expected {EXPECTED_EXTRAS[opcode]}"
            )
        if key_size + extras_size > body_size or pos + 24 + body_size > len(data):
            raise ValueError(f"inconsistent body length for opcode 0x{opcode:02x}")
        pos += 24 + body_size


def main() -> None:
    if SEEDS.exists():
        for p in SEEDS.iterdir():
            if p.is_file():
                p.unlink()
    else:
        SEEDS.mkdir(parents=True)

    prefix = packet(0x20) + auth() + select_bucket()
    corpus = {
        "01-auth-select-get.raw": prefix + packet(0x00, key=KEY),
        "02-set-get-delete.raw": prefix + storage(0x01, b"value") +
            packet(0x00, key=KEY) + packet(0x04, key=KEY),
        "03-add-replace-append.raw": prefix + storage(0x02, b"one") +
            storage(0x03, b"two") + packet(0x0E, key=KEY, value=b"!") +
            packet(0x00, key=KEY),
        "04-counter-touch-stat.raw": prefix + packet(0x05, key=KEY,
            extras=struct.pack(">QQI", 1, 1, 0)) +
            packet(0x1C, key=KEY, extras=struct.pack(">I", 60)) +
            packet(0x10),
        "05-missing-key-and-flush.raw": prefix + packet(0x00, key=b"absent") +
            packet(0x08, extras=struct.pack(">I", 0)) + packet(0x0A),
    }
    manifest = []
    for name, data in corpus.items():
        validate_sequence(data)
        (SEEDS / name).write_bytes(data)
        manifest.append({"name": name, "bytes": len(data),
                         "sha256": hashlib.sha256(data).hexdigest(),
                         "purpose": "Couchbase Memcached binary KV request sequence"})
    (SEEDS / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    lines = [f"{item['sha256']}  {item['name']}" for item in manifest]
    (SEEDS / "SHA256SUMS").write_text("\n".join(lines) + "\n")
    print(f"wrote {len(manifest)} Couchbase binary-protocol seed sequences")


if __name__ == "__main__":
    main()

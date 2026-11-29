#!/usr/bin/env python3
import hashlib
import ipaddress
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SEEDS = ROOT / "seeds"
MARKER = b"\xff" * 16


def message(kind, body=b""):
    length = 19 + len(body)
    return MARKER + struct.pack(">HB", length, kind) + body


def open_message(version=4):
    body = struct.pack(">BHH", version, 65002, 90)
    body += ipaddress.IPv4Address("192.0.2.2").packed + b"\x00"
    return message(1, body)


def update():
    attrs = bytes((0x40, 1, 1, 0, 0x40, 2, 4, 2, 1, 0xfd, 0xea,
                   0x40, 3, 4, 198, 51, 100, 1))
    nlri = bytes((24, 203, 0, 113))
    return message(2, b"\x00\x00" + struct.pack(">H", len(attrs)) + attrs + nlri)


def main():
    SEEDS.mkdir(parents=True, exist_ok=True)
    opened = open_message()
    keepalive = message(4)
    update_message = update()
    route_refresh = message(5, b"\x00\x01\x00\x01")
    entries = {
        "open.bin": opened,
        "open-keepalive.bin": opened + keepalive,
        "open-update.bin": opened + keepalive + update_message + keepalive,
        "open-route-refresh.bin": opened + route_refresh,
        "invalid-open-version.bin": open_message(version=3),
        "invalid-short-length.bin": MARKER + struct.pack(">HB", 18, 4),
    }
    manifest = []
    for name, data in entries.items():
        (SEEDS / name).write_bytes(data)
        manifest.append({"file": name, "bytes": len(data),
                         "sha256": hashlib.sha256(data).hexdigest()})
    (SEEDS / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    (SEEDS / "SHA256SUMS").write_text("".join(
        f"{hashlib.sha256(data).hexdigest()}  {name}\n"
        for name, data in entries.items()))
    print(f"wrote {len(entries)} BGP seed sequences")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
SEEDS = ROOT / "seeds"

for index, path in enumerate(sorted(SEEDS.glob("clienthello-*.tls")), start=1):
    packet = path.read_bytes()
    if len(packet) < 9 or packet[0] != 22:
        raise SystemExit(f"invalid TLS handshake record: {path}")
    record_size = int.from_bytes(packet[3:5], "big")
    if record_size != len(packet) - 5:
        raise SystemExit(f"truncated or concatenated TLS record: {path}")
    handshake = packet[5:]
    if handshake[0] != 1 or int.from_bytes(handshake[1:4], "big") != len(handshake) - 4:
        raise SystemExit(f"record does not contain exactly one ClientHello: {path}")
    fuzz_input = struct.pack(">II", 0, len(handshake)) + handshake
    output = SEEDS / f"gnutls-handshake-{index:02d}.bin"
    output.write_bytes(fuzz_input)
    print(f"{output.name}: {len(fuzz_input)} bytes, TLS 1.3 ClientHello")

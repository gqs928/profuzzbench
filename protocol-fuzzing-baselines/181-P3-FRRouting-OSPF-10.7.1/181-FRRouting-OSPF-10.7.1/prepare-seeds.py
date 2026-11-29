#!/usr/bin/env python3
import struct
from pathlib import Path

root = Path(__file__).resolve().parent
seeds = root / "seeds"
seeds.mkdir(exist_ok=True)

def header(kind, size):
    return struct.pack("!BBHIIHH8s", 2, kind, size, 0x01010101, 0, 0, 0, bytes(8))

def lsa(kind=2, body=bytes(8)):
    size = 20 + len(body)
    return struct.pack("!HBBII IHH", 0, 0, kind, 0x02020202, 0x03030303,
                       0x80000001, 0, size) + body

samples = {
    "hello.bin": header(1, 44) + bytes(20),
    "database-description.bin": header(2, 32) + bytes(8),
    "link-state-request.bin": header(3, 24),
    "link-state-update.bin": header(4, 56) + struct.pack("!I", 1) + lsa(),
    "link-state-ack.bin": header(5, 44) + lsa()[:20],
}
for name, packet in samples.items():
    (seeds / name).write_bytes(packet)

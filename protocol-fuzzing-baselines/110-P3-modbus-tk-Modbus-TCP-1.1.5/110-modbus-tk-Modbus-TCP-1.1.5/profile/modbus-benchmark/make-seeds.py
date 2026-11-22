#!/usr/bin/env python3
"""Generate checked, deterministic Modbus/TCP MBAP request streams."""
from __future__ import annotations
import hashlib
import os
import struct
from pathlib import Path
ROOT = Path(__file__).resolve().parent
SEEDS = Path(os.environ.get("MODBUS_SEEDS_DIR", ROOT / "seeds"))

def adu(tid: int, function: int, data: bytes, unit: int = 1, protocol: int = 0) -> bytes:
    pdu = bytes([function]) + data
    return struct.pack(">HHHB", tid, protocol, len(pdu) + 1, unit) + pdu

def validate_stream(data: bytes, *, malformed: bool = False) -> None:
    if malformed:
        return
    offset = 0
    while offset < len(data):
        if len(data) - offset < 7:
            raise ValueError(f"short MBAP header at offset {offset}")
        protocol = int.from_bytes(data[offset+2:offset+4], "big")
        length = int.from_bytes(data[offset+4:offset+6], "big")
        if protocol != 0:
            raise ValueError(f"nonzero Protocol ID at offset {offset}")
        if not 2 <= length <= 254:
            raise ValueError(f"invalid MBAP Length {length} at offset {offset}")
        total = 6 + length
        if offset + total > len(data):
            raise ValueError(f"truncated ADU at offset {offset}")
        offset += total
    if offset != len(data):
        raise ValueError("stream has trailing bytes")

def main() -> int:
    SEEDS.mkdir(parents=True, exist_ok=True)
    seeds = {
        "01-read-coils.raw": adu(1, 1, struct.pack(">HH", 0, 8)),
        "02-read-discrete-inputs.raw": adu(2, 2, struct.pack(">HH", 0, 8)),
        "03-read-holding-registers.raw": adu(3, 3, struct.pack(">HH", 0, 2)),
        "04-read-input-registers.raw": adu(4, 4, struct.pack(">HH", 0, 2)),
        "05-write-single-coil.raw": adu(5, 5, struct.pack(">HH", 0, 0xFF00)),
        "06-write-single-register.raw": adu(6, 6, struct.pack(">HH", 0, 0x1234)),
        "07-write-multiple-coils.raw": adu(7, 15, struct.pack(">HHB", 0, 8, 1) + b"\xa5"),
        "08-write-multiple-registers.raw": adu(8, 16, struct.pack(">HHBHH", 0, 2, 4, 0x1111, 0x2222)),
        "09-mask-write-register.raw": adu(9, 22, struct.pack(">HHH", 0, 0xFF00, 1)),
        "10-read-write-registers.raw": adu(10, 23, struct.pack(">HHHHBH", 0, 2, 1, 1, 2, 0x3333)),
        "11-pipelined-read-write.raw": adu(11, 6, struct.pack(">HH", 1, 0x4567)) + adu(12, 3, struct.pack(">HH", 1, 1)),
        "12-illegal-function.raw": adu(13, 0x41, b""),
        "13-invalid-length.raw": b"\x00\x0e\x00\x00\x00\x01\x01\x03",
        "14-truncated-adu.raw": b"\x00\x0f\x00\x00\x00\x06\x01\x03\x00\x00",
    }
    for name, content in seeds.items():
        validate_stream(content, malformed=name.startswith(("13-", "14-")))
        (SEEDS / name).write_bytes(content)
    names = sorted(name for name in seeds)
    (SEEDS / "SHA256SUMS").write_text("".join(
        f"{hashlib.sha256((SEEDS / name).read_bytes()).hexdigest()}  {name}\n" for name in names),
        encoding="ascii")
    print(f"wrote {len(seeds)} deterministic Modbus/TCP seeds; checked MBAP Length and Protocol ID")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())

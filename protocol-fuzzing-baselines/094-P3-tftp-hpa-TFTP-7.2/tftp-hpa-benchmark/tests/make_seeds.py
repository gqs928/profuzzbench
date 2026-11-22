#!/usr/bin/env python3
from pathlib import Path
import hashlib

root = Path(__file__).resolve().parents[1] / "seeds"
def z(s): return s.encode("ascii") + b"\x00"
seeds = {
    "01-rrq-octet.bin": b"\x00\x01" + z("seed.txt") + z("octet"),
    "02-rrq-netascii.bin": b"\x00\x01" + z("seed.txt") + z("netascii"),
    "03-rrq-options.bin": b"\x00\x01" + z("seed.txt") + z("octet") + z("blksize") + z("512") + z("timeout") + z("1") + z("tsize") + z("0"),
    "04-wrq.bin": b"\x00\x02" + z("upload.txt") + z("octet"),
    "05-ack-zero.bin": b"\x00\x04\x00\x00",
    "06-data-block-one.bin": b"\x00\x03\x00\x01X",
    "07-error.bin": b"\x00\x05\x00\x01file not found\x00",
    "08-oack.bin": b"\x00\x06" + z("blksize") + z("512"),
    "09-truncated-filename.bin": b"\x00\x01seed",
    "10-missing-mode.bin": b"\x00\x01seed.txt\x00",
    "11-short-opcode.bin": b"\x00",
}
for name, data in seeds.items(): (root / name).write_bytes(data)
with (root / "SHA256SUMS").open("w") as manifest:
    for name in sorted(seeds): manifest.write(f"{hashlib.sha256((root/name).read_bytes()).hexdigest()}  {name}\n")

#!/usr/bin/env python3
from pathlib import Path
import hashlib

root = Path(__file__).resolve().parents[1] / "seeds"
seeds = {
    "01-basic-negotiation.bin": bytes([255,253,3,255,251,1,255,253,24,255,250,24,1,255,240]),
    "02-linemode-naws.bin": bytes([255,253,34,255,250,34,1,3,255,240,255,253,31,255,250,31,0,80,0,24,255,240]),
    "03-terminal-type-is.bin": bytes([255,253,24,255,250,24,0]) + b"xterm" + bytes([255,240]),
    "04-new-environ.bin": bytes([255,253,39,255,250,39,0,0,85,83,69,82,1,102,117,122,122,101,114,255,240]),
    "05-charset.bin": bytes([255,253,42,255,250,42,1,0]) + b"UTF-8" + bytes([255,240]),
    "06-mccp2-start.bin": bytes([255,253,86,255,250,86,255,240]),
    "07-doubled-iac-and-text.bin": bytes([255,255]) + b"hello\r\n",
    "08-truncated-subnegotiation.bin": bytes([255,250,31,0,80,0]),
    "09-truncated-option.bin": bytes([255,253]),
}
for name, data in seeds.items():
    (root / name).write_bytes(data)
with (root / "SHA256SUMS").open("w") as manifest:
    for name in sorted(seeds):
        digest = hashlib.sha256((root / name).read_bytes()).hexdigest()
        manifest.write(f"{digest}  {name}\n")

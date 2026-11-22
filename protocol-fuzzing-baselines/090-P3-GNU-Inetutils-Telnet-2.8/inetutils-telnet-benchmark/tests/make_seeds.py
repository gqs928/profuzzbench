#!/usr/bin/env python3
from pathlib import Path
import hashlib

root = Path(__file__).resolve().parents[1] / "seeds"
seeds = {
    "01-basic-negotiation.bin": bytes([255,253,3,255,251,1,255,253,24,255,250,24,1,255,240]),
    "02-linemode-naws.bin": bytes([255,253,34,255,250,34,1,3,255,240,255,253,31,255,250,31,0,80,0,24,255,240]),
    "03-terminal-type.bin": bytes([255,253,24,255,250,24,1,255,240]),
    "04-new-environ.bin": bytes([255,253,39,255,250,39,0,0,85,83,69,82,1,102,117,122,122,101,114,255,240]),
    "05-single-byte-controls.bin": bytes([255,246,255,244,255,243,255,241,13,0]),
    "06-login-text.bin": b"test-user\r\n",
    "07-truncated-naws.bin": bytes([255,250,31,0,80,0]),
    "08-truncated-option.bin": bytes([255,253]),
}
for name, data in seeds.items():
    (root / name).write_bytes(data)
with (root / "SHA256SUMS").open("w") as manifest:
    for name in sorted(seeds):
        digest = hashlib.sha256((root / name).read_bytes()).hexdigest()
        manifest.write(f"{digest}  {name}\n")

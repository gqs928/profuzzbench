#!/usr/bin/env python3
import hashlib
import json
from pathlib import Path

out = Path(__file__).resolve().parent / "seeds"
out.mkdir(exist_ok=True)
cases = {
    "neutral.bin": bytes(8),
    "ber-tags.bin": bytes([0, 1, 2, 4, 0x30, 0x80, 0xa0, 0xa2]),
    "lengths.bin": bytes([0x7f, 0x80, 0x81, 0x82, 0xff, 0, 0x7f, 0x80]),
    "integer-boundaries.bin": bytes([0, 1, 0x7f, 0x80, 0xff, 0xfe, 0, 1]),
}
manifest = []
for name, value in cases.items():
    (out / name).write_bytes(value)
    manifest.append({"file": name, "bytes": len(value), "sha256": hashlib.sha256(value).hexdigest()})
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
(out / "SHA256SUMS").write_text("".join(f"{item['sha256']}  {item['file']}\n" for item in manifest), encoding="ascii")

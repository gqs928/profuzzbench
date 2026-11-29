#!/usr/bin/env python3
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parent
out = root / "seeds"
out.mkdir(exist_ok=True)
cases = {
    "neutral.bin": bytes(8),
    "tag-boundaries.bin": bytes([0x00, 0x01, 0x02, 0x04, 0x30, 0x80, 0xA0, 0xA2]),
    "ber-lengths.bin": bytes([0x7F, 0x80, 0x81, 0x82, 0xFF, 0x00, 0x7F, 0x80]),
    "integer-boundaries.bin": bytes([0x00, 0x01, 0x7F, 0x80, 0xFF, 0xFE, 0x00, 0x01]),
}
manifest = []
for name, payload in cases.items():
    (out / name).write_bytes(payload)
    manifest.append({"file": name, "bytes": len(payload), "sha256": hashlib.sha256(payload).hexdigest()})
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
(out / "SHA256SUMS").write_text("".join(f"{item['sha256']}  {item['file']}\n" for item in manifest), encoding="ascii")

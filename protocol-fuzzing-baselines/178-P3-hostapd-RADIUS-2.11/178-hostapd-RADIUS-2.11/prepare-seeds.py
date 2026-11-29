#!/usr/bin/env python3
import hashlib
import json
import struct
from pathlib import Path

root = Path(__file__).resolve().parent
out = root / "seeds"
out.mkdir(exist_ok=True)
auth = b"\x00" * 16
cases = {
    "access-accept-empty.bin": bytes([2, 1]) + struct.pack("!H", 20) + auth,
    "access-reject-empty.bin": bytes([3, 1]) + struct.pack("!H", 20) + auth,
    "access-challenge-eap.bin": bytes([11, 1]) + struct.pack("!H", 28) + auth + bytes([79, 8, 2, 6, 0, 5, 1, 65]),
    "bad-attribute-length.bin": bytes([2, 1]) + struct.pack("!H", 22) + auth + bytes([79, 1]),
}
manifest = []
for name, payload in cases.items():
    (out / name).write_bytes(payload)
    manifest.append({"file": name, "bytes": len(payload), "sha256": hashlib.sha256(payload).hexdigest()})
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
(out / "SHA256SUMS").write_text("".join(f"{item['sha256']}  {item['file']}\n" for item in manifest), encoding="ascii")

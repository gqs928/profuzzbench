#!/usr/bin/env python3
import hashlib
import json
from pathlib import Path

root = Path(__file__).resolve().parent
out = root / "seeds"
out.mkdir(exist_ok=True)
cases = {
    "eap-identity-response.bin": bytes.fromhex("0201000901626173656c696e65"),
    "eap-nak-response.bin": bytes.fromhex("030200060462"),
    "eap-short-response.bin": bytes.fromhex("02030004"),
    "empty-attribute-value.bin": b"",
}
manifest = []
for name, payload in cases.items():
    (out / name).write_bytes(payload)
    manifest.append({"file": name, "bytes": len(payload),
                     "sha256": hashlib.sha256(payload).hexdigest()})
(out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
(out / "SHA256SUMS").write_text(
    "".join(f"{item['sha256']}  {item['file']}\n" for item in manifest), encoding="ascii")

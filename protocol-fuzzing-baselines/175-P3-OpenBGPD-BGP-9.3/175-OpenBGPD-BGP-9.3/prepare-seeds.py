#!/usr/bin/env python3
import hashlib
import json
from pathlib import Path

OUT = Path(__file__).resolve().parent / "seeds"
MARKER = b"\xff" * 16
OPEN_4BYTE_AS = bytes.fromhex("002501045ba0005a0a00000208020641040000fde9")
KEEPALIVE = bytes.fromhex("001304")
UPDATE_EMPTY = bytes.fromhex("00170700000000")
ROUTE_REFRESH = bytes.fromhex("00170500010001")
INVALID_VERSION = bytes.fromhex("001d0103fde9005a0a00000200")
TRUNCATED = bytes.fromhex("001701")


def frame(payload):
    return MARKER + payload


corpus = {
    "open-4byte-as.bin": frame(OPEN_4BYTE_AS),
    "open-keepalive.bin": frame(OPEN_4BYTE_AS) + frame(KEEPALIVE),
    "open-update.bin": frame(OPEN_4BYTE_AS) + frame(KEEPALIVE) + frame(UPDATE_EMPTY),
    "route-refresh.bin": frame(OPEN_4BYTE_AS) + frame(KEEPALIVE) + frame(ROUTE_REFRESH),
    "invalid-open-version.bin": frame(INVALID_VERSION),
    "truncated-message.bin": MARKER + TRUNCATED,
}
OUT.mkdir(parents=True, exist_ok=True)
manifest = []
for name, data in corpus.items():
    (OUT / name).write_bytes(data)
    manifest.append({"file": name, "bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()})
(OUT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
(OUT / "SHA256SUMS").write_text("".join(f"{x['sha256']}  {x['file']}\n" for x in manifest), encoding="ascii")

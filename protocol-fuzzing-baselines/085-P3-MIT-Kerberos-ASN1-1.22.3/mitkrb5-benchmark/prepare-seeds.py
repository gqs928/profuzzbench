#!/usr/bin/env python3
"""Copy MIT's version-pinned fuzz_asn seed corpus without byte changes."""
import hashlib
import json
import tarfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent
ARCHIVE = ROOT / "source/krb5-1.22.3.tar.gz"
EXPECTED = "fe90af8441ad9fa9b064b8e53077cefb782a96f8a68276b031dc54af1789ff0b"
PREFIX = "krb5-1.22.3/src/tests/fuzzing/fuzz_asn_seed_corpus/"
OUT = ROOT / "seeds"

data = ARCHIVE.read_bytes()
archive_hash = hashlib.sha256(data).hexdigest()
if archive_hash != EXPECTED:
    raise SystemExit(f"source hash mismatch: {archive_hash}")
OUT.mkdir(parents=True, exist_ok=True)
manifest = []
with tarfile.open(ARCHIVE, "r:gz") as tar:
    members = sorted(
        (m for m in tar.getmembers() if m.isfile() and m.name.startswith(PREFIX)),
        key=lambda m: m.name,
    )
    if not members:
        raise SystemExit("upstream seed corpus is empty")
    for member in members:
        name = member.name[len(PREFIX):]
        content = tar.extractfile(member).read()
        (OUT / name).write_bytes(content)
        manifest.append({
            "file": name,
            "source": f"{member.name} in krb5-1.22.3.tar.gz",
            "transformation": "byte-for-byte copy",
            "size": len(content),
            "sha256": hashlib.sha256(content).hexdigest(),
        })
source_hash = archive_hash
(ROOT / "seeds-manifest.json").write_text(json.dumps({
    "target": "MIT Kerberos V5 1.22.3 upstream fuzz_asn corpus",
    "upstream_archive_sha256": source_hash,
    "seed_count": len(manifest),
    "seeds": manifest,
}, indent=2) + "\n")
print(f"Copied {len(manifest)} official seeds without modifying bytes")

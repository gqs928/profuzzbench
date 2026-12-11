#!/usr/bin/env python3
"""Replay one preserved Impacket SMB TCP parser finding in a fresh process."""

import hashlib
import json
import os
import sys
from pathlib import Path

if len(sys.argv) != 3:
    raise SystemExit("usage: replay_direct_finding.py FINDINGS_DIR OUTPUT_JSON")

findings_dir = Path(sys.argv[1])
output_path = Path(sys.argv[2])
index = json.loads((findings_dir / "index.json").read_text(encoding="utf-8"))
target = next((item for item in index if item["exception"] == "Exception: OID tag not found 54"), None)
if target is None:
    raise SystemExit("requested OID-tag finding is absent")

sample_json = next(
    path
    for path in findings_dir.glob("*.bin.json")
    if json.loads(path.read_text(encoding="utf-8"))["sample_sha256"] == target["sample_sha256"]
)
sample_path = Path(str(sample_json)[:-5])
sample = sample_path.read_bytes()
actual_hash = hashlib.sha256(sample).hexdigest()
if actual_hash != target["sample_sha256"]:
    raise SystemExit("preserved finding sample hash mismatch")

from fuzz_smb_network import TestOneInput, _shutdown_and_report, _findings

TestOneInput(sample)
_shutdown_and_report()
matches = [entry for entry in _findings.values() if entry["exception"] == target["exception"]]
result = {
    "sample": sample_path.name,
    "sample_sha256": actual_hash,
    "expected_exception": target["exception"],
    "reproduced": bool(matches),
    "fresh_process_occurrences": matches[0]["occurrences"] if matches else 0,
}
output_path.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
print(json.dumps(result, sort_keys=True))
if not matches:
    raise SystemExit(1)

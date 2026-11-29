#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path


root = Path(__file__).resolve().parent
samples = sorted((root / "results" / "findings").glob("*.bin"))
if not samples:
    raise SystemExit("no parser-finding samples found")

for sample in samples:
    result = subprocess.run(
        ["node", str(root / "replay_one.js"), str(sample)],
        cwd=root,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
    )
    print(result.stdout.strip())
    if result.returncode != 0 or '"status":"reproduced"' not in result.stdout:
        raise SystemExit(f"replay failed: {sample.name}")

print(f"REPLAYED_PARSER_FINDINGS={len(samples)}")

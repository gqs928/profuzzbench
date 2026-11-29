#!/usr/bin/env python3
"""Replay every OpenNTPD input in a fresh process and aggregate classifications."""
from __future__ import annotations
import re
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parent
replay = root / "results/bin/openntpd-ntp-getmsg-replay"
inputs = [Path(arg) for arg in sys.argv[1:]]
if not inputs:
    raise SystemExit("usage: replay-corpus.py FILE...")
counts = {"ACCEPT": 0, "REJECT": 0, "OUTSIDE_DATAGRAM": 0}
errors = 0
for path in inputs:
    run = subprocess.run([str(replay), str(path)], text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    line = next((x for x in run.stdout.splitlines() if x.startswith(str(path) + "\t")), "")
    status = line.rsplit("\t", 1)[-1] if line else ""
    if run.returncode or status not in counts:
        errors += 1
        print(f"INFRA_ERROR\t{path}\treturncode={run.returncode}\t{run.stderr.strip()}")
    else:
        counts[status] += 1
        print(line)
print(f"SUMMARY files={len(inputs)} accepted={counts['ACCEPT']} rejected={counts['REJECT']} outside={counts['OUTSIDE_DATAGRAM']} infrastructure_errors={errors}")
raise SystemExit(1 if errors else 0)

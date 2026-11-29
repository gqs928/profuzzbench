#!/usr/bin/env python3
"""Replay each gRPC-Java parser input in its own JVM process."""
from __future__ import annotations
import os
import re
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parent
java = os.environ.get("JAVA", "java")
classpath = f"{root}/results/classes:{root}/lib/*"
inputs = [Path(arg) for arg in sys.argv[1:]]
if not inputs:
    raise SystemExit("usage: replay-corpus.py FILE...")
counts = {"ACCEPT": 0, "REJECT": 0}
errors = 0
for path in inputs:
    run = subprocess.run(
        [str(root / "run-limited.sh"), java, "-cp", classpath, "io.grpc.GrpcJavaMetadataReplay", str(path)],
        text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
    )
    line = next((x for x in run.stdout.splitlines() if x.startswith("SUMMARY ")), "")
    match = re.search(r"accepted=(\d+) rejected=(\d+) infrastructure_errors=(\d+)", line)
    if run.returncode or not match:
        errors += 1
        print(f"INFRA_ERROR\t{path}\treturncode={run.returncode}\t{run.stderr.strip()}")
        continue
    accepted, rejected, infra = map(int, match.groups())
    status = "ACCEPT" if accepted else "REJECT" if rejected else "UNCLASSIFIED"
    print(f"{path}\t{path.stat().st_size}\t{status}")
    counts["ACCEPT"] += accepted
    counts["REJECT"] += rejected
    errors += infra
print(f"SUMMARY files={len(inputs)} accepted={counts['ACCEPT']} rejected={counts['REJECT']} infrastructure_errors={errors}")
raise SystemExit(1 if errors else 0)

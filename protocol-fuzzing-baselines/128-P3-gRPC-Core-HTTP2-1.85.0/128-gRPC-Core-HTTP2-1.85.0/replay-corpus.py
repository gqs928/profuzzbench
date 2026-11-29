#!/usr/bin/env python3
"""Replay each HPackParser input (.pb or FUZZTESTv1) in a fresh process."""
from __future__ import annotations
import os
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parent
src = root / "source/grpc-1.85.0"
binary = root / "results/bin/hpack_parser_fuzzer"
inputs = [Path(x).resolve() for x in sys.argv[1:]]
if not inputs:
    raise SystemExit("usage: replay-corpus.py FILE...")
if not binary.is_file():
    raise SystemExit(f"missing replay binary: {binary}; run ./build.sh first")
errors = 0
for path in inputs:
    header = path.read_bytes()[:10]
    env = os.environ.copy()
    env.update({"TEST_SRCDIR": str(src), "TEST_WORKSPACE": ""})
    if header.startswith(b"FUZZTESTv1"):
        env["FUZZTEST_REPLAY"] = str(path)
        gtest_filter = "HpackParser.HpackParserFuzzer"
    else:
        env["GRPC_REPLAY_FILE"] = str(path)
        gtest_filter = "HpackParser.ReplayOneFile"
    proc = subprocess.run(
        [str(root / "run-limited.sh"), str(binary), f"--gtest_filter={gtest_filter}"],
        cwd=src, env=env,
        text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
    )
    passed = "[  PASSED  ] 1 test." in proc.stdout and proc.returncode == 0
    if passed:
        print(f"PASS\t{path}\t{path.stat().st_size}")
    else:
        errors += 1
        print(f"FAIL\t{path}\treturncode={proc.returncode}\n{proc.stdout[-3000:]}")
print(f"SUMMARY files={len(inputs)} passed={len(inputs)-errors} failed={errors}")
raise SystemExit(1 if errors else 0)

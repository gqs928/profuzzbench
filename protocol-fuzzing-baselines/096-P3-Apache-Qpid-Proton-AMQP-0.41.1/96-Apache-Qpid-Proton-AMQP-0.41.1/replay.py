#!/usr/bin/env python3
"""Replay a corpus through the upstream Qpid Proton libFuzzer target once per input."""
from __future__ import annotations
import argparse
import json
import subprocess
import time
from pathlib import Path
SANITIZER_MARKERS = ("ERROR: AddressSanitizer", "ERROR: LeakSanitizer", "runtime error:", "SUMMARY: AddressSanitizer")

def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("target", type=Path)
    parser.add_argument("corpus", type=Path)
    parser.add_argument("--timeout", type=float, default=5.0)
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    files = sorted(
        p for p in args.corpus.iterdir()
        if p.is_file() and not p.name.startswith(".") and p.name not in {"README.md", "SHA256SUMS"}
    )
    failures = []
    sanitizer_count = 0
    timed_out = 0
    began = time.monotonic()
    for path in files:
        try:
            proc = subprocess.run([str(args.target), "-runs=1", "-verbosity=0", str(path)], capture_output=True, text=True, timeout=args.timeout, check=False)
            output = proc.stdout + proc.stderr
            matched = [marker for marker in SANITIZER_MARKERS if marker in output]
            sanitizer_count += bool(matched)
            if proc.returncode != 0 or matched:
                failures.append({"file": path.name, "returncode": proc.returncode, "sanitizers": matched, "tail": output[-1800:]})
        except subprocess.TimeoutExpired:
            timed_out += 1
            failures.append({"file": path.name, "timeout_seconds": args.timeout})
    summary = {"target": str(args.target), "corpus": str(args.corpus), "input_count": len(files), "failure_count": len(failures), "sanitizer_count": sanitizer_count, "timeout_count": timed_out, "elapsed_seconds": round(time.monotonic() - began, 3), "failures": failures}
    rendered = json.dumps(summary, indent=2, sort_keys=True)
    if args.json:
        args.json.write_text(rendered + "\n", encoding="utf-8")
    print(rendered)
    return 1 if failures else 0

if __name__ == "__main__":
    raise SystemExit(main())

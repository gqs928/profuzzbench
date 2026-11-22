#!/usr/bin/env python3
"""Replay every regular corpus file once in an isolated libFuzzer process."""
from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import tempfile
import time
from pathlib import Path

SANITIZER = re.compile(rb"AddressSanitizer|UndefinedBehaviorSanitizer|runtime error:")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", type=Path, required=True)
    parser.add_argument("--corpus", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--timeout", type=float, default=5.0)
    args = parser.parse_args()
    files = sorted(path for path in args.corpus.iterdir() if path.is_file())
    if not files:
        parser.error(f"no corpus files in {args.corpus}")
    args.out.parent.mkdir(parents=True, exist_ok=True)
    rows = ["seed\tbytes\tstatus\texit_code\tduration_seconds\tlog\n"]
    counts: dict[str, int] = {}
    for path in files:
        started = time.monotonic()
        log_path = args.out.parent / f"{args.out.stem}-logs" / f"{path.name}.log"
        log_path.parent.mkdir(parents=True, exist_ok=True)
        try:
            with tempfile.TemporaryDirectory(prefix="iec104-replay-") as temp_dir:
                one_seed_dir = Path(temp_dir)
                shutil.copyfile(path, one_seed_dir / "seed.asdu")
                result = subprocess.run(
                    [str(args.binary), "-runs=1", str(one_seed_dir)],
                    capture_output=True, timeout=args.timeout, check=False,
                    env={**os.environ, "ASAN_OPTIONS": "detect_leaks=1:abort_on_error=1",
                         "UBSAN_OPTIONS": "halt_on_error=1:print_stacktrace=1"})
            output = result.stdout + result.stderr
            log_path.write_bytes(output)
            if SANITIZER.search(output):
                status = "sanitizer"
            elif result.returncode == 0:
                status = "ok"
            else:
                status = "exit"
            exit_code = str(result.returncode)
        except subprocess.TimeoutExpired as exc:
            output = (exc.stdout or b"") + (exc.stderr or b"")
            log_path.write_bytes(output)
            status, exit_code = "timeout", "timeout"
        elapsed = time.monotonic() - started
        counts[status] = counts.get(status, 0) + 1
        rows.append(f"{path.name}\t{path.stat().st_size}\t{status}\t{exit_code}\t{elapsed:.6f}\t{log_path.name}\n")
    args.out.write_text("".join(rows), encoding="utf-8")
    for key in sorted(counts):
        print(f"{key}={counts[key]}")
    print(f"total={len(files)}")
    print(f"summary={args.out}")
    return 0 if counts == {"ok": len(files)} else 1


if __name__ == "__main__":
    raise SystemExit(main())

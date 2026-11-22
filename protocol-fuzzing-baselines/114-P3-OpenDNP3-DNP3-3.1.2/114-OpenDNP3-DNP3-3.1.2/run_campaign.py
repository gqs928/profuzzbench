#!/usr/bin/env python3
"""Run a bounded libFuzzer campaign and save monotonic and wall-clock evidence."""
from __future__ import annotations

import argparse
import datetime as dt
import os
import subprocess
import time
from pathlib import Path


def utc_now() -> str:
    return dt.datetime.now(dt.timezone.utc).isoformat()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", type=Path, required=True)
    parser.add_argument("--corpus", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--duration", type=int, required=True)
    parser.add_argument("--max-len", type=int, default=2048)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    artifacts = args.out / "artifacts"
    artifacts.mkdir(exist_ok=True)
    command = [
        str(args.binary), f"-max_total_time={args.duration}", "-timeout=5",
        "-rss_limit_mb=2048", "-max_len=" + str(args.max_len),
        "-print_final_stats=1", f"-artifact_prefix={artifacts}/", str(args.corpus),
    ]
    (args.out / "fuzz-command.txt").write_text(" ".join(command) + "\n", encoding="utf-8")
    start_utc = utc_now()
    start_mono = time.monotonic_ns()
    (args.out / "campaign-start-utc.txt").write_text(start_utc + "\n", encoding="utf-8")
    (args.out / "campaign-start-monotonic-ns.txt").write_text(str(start_mono) + "\n", encoding="utf-8")
    with (args.out / "libfuzzer.log").open("wb") as log:
        process = subprocess.run(command, stdout=log, stderr=subprocess.STDOUT,
                                 env={**os.environ,
                                      "ASAN_OPTIONS": "detect_leaks=1:abort_on_error=1",
                                      "UBSAN_OPTIONS": "halt_on_error=1:print_stacktrace=1"},
                                 check=False)
    end_mono = time.monotonic_ns()
    end_utc = utc_now()
    elapsed = (end_mono - start_mono) / 1_000_000_000
    for name, value in {
        "campaign-end-utc.txt": end_utc,
        "campaign-end-monotonic-ns.txt": str(end_mono),
        "campaign-duration-seconds.txt": f"{elapsed:.6f}",
        "fuzzer-exit-code.txt": str(process.returncode),
    }.items():
        (args.out / name).write_text(value + "\n", encoding="utf-8")
    print(f"requested_duration_seconds={args.duration}")
    print(f"measured_wall_seconds={elapsed:.6f}")
    print(f"fuzzer_exit_code={process.returncode}")
    print(f"log={args.out / 'libfuzzer.log'}")
    return process.returncode


if __name__ == "__main__":
    raise SystemExit(main())

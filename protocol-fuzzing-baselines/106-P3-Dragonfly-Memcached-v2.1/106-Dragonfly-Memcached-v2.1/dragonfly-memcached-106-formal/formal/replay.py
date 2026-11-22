#!/usr/bin/env python3
"""Replay one Memcached testcase through the Dragonfly AFL adapter."""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import time
from pathlib import Path


FATAL = re.compile(rb"AddressSanitizer|UndefinedBehaviorSanitizer|runtime error:|CHECK failed|FATAL:")
MAX_INPUT = 64 * 1024


def replay_one(target: str, sample: Path, out: Path, index: int, port: int) -> dict[str, object]:
    data = sample.read_bytes()
    log_path = out / f"{index:05d}-{sample.name.replace(':', '-')}.log"
    if len(data) > MAX_INPUT:
        return {"sample": sample.name, "bytes": len(data), "status": "over_target_input_limit"}
    env = os.environ.copy()
    env.pop("AFL_PERSISTENT_RECORD", None)
    env["ASAN_OPTIONS"] = env.get("ASAN_OPTIONS", "abort_on_error=1:symbolize=0:detect_leaks=0")
    command = [
        target,
        "--bind=127.0.0.1",
        "--port=6379",
        f"--memcached_port={port}",
        f"--afl_target_port={port}",
        "--admin_port=0",
        "--proactor_threads=1",
        "--version_check=false",
        "--dbfilename=",
        "--afl_loop_limit=1",
        "--logtostderr",
    ]
    started = time.monotonic()
    try:
        with log_path.open("wb") as log:
            result = subprocess.run(command, input=data, stdout=log, stderr=subprocess.STDOUT,
                                    env=env, timeout=30, check=False)
        log_bytes = log_path.read_bytes()
        fatal = bool(FATAL.search(log_bytes))
        consumed = b"AFL++: Loop finished after 1 iterations" in log_bytes
        if fatal:
            status = "reproducible_asan_crash"
        elif result.returncode != 0:
            status = "target_exit_nonzero"
        elif not consumed:
            status = "adapter_did_not_consume_input"
        else:
            status = "pass"
        return {
            "sample": sample.name,
            "bytes": len(data),
            "exit_code": result.returncode,
            "fatal_diagnostic": fatal,
            "one_testcase_consumed": consumed,
            "elapsed_seconds": round(time.monotonic() - started, 3),
            "status": status,
            "log": log_path.name,
        }
    except subprocess.TimeoutExpired:
        return {
            "sample": sample.name,
            "bytes": len(data),
            "status": "timeout",
            "elapsed_seconds": round(time.monotonic() - started, 3),
            "log": log_path.name,
        }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--target", required=True)
    parser.add_argument("--corpus", required=True)
    parser.add_argument("--output", required=True)
    parser.add_argument("--mode", choices=("queue", "crashes"), default="queue")
    parser.add_argument("--max-cases", type=int, default=10000)
    parser.add_argument("--port", type=int, default=11211)
    args = parser.parse_args()
    if not 1 <= args.max_cases <= 10000:
        parser.error("--max-cases must be in [1, 10000]")
    corpus, output = Path(args.corpus), Path(args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    if output.exists():
        raise SystemExit(f"output file already exists: {output}")
    all_samples = sorted(
        (path for path in corpus.iterdir() if path.is_file() and
         (path.name.startswith("id:") or path.suffix == ".raw")),
        key=lambda path: path.name,
    )
    samples = all_samples[:args.max_cases]
    output_dir = output.with_suffix("")
    output_dir.mkdir(parents=True, exist_ok=True)
    rows = [replay_one(args.target, sample, output_dir, i, args.port)
            for i, sample in enumerate(samples, 1)]
    crashes = [row for row in rows if row["status"] == "reproducible_asan_crash"]
    failures = [row for row in rows if row["status"] not in ("pass", "reproducible_asan_crash")]
    summary = {
        "target": "Dragonfly v2.1",
        "protocol": "Memcached ASCII over TCP",
        "mode": args.mode,
        "replay_semantics": "one testcase per fresh Dragonfly process; --afl_loop_limit=1",
        "samples_found": len(samples),
        "samples_replayed": len(rows),
        "truncated": len(all_samples) > len(samples),
        "samples_omitted": len(all_samples) - len(samples),
        "failures": len(failures),
        "reproducible_asan_crashes": len(crashes),
        "rows": rows,
    }
    output.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"replayed={len(rows)} failures={len(failures)} report={output}")
    return 1 if failures or len(all_samples) > len(samples) else 0


if __name__ == "__main__":
    raise SystemExit(main())

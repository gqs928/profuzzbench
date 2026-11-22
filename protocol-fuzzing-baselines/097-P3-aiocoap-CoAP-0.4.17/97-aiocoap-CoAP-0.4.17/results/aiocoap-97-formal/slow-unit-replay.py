#!/usr/bin/env python3
"""Repeat libFuzzer slow-unit artifacts and measure isolated parser latency."""
from __future__ import annotations

import argparse
import importlib.util
import json
import signal
import time
from pathlib import Path


def _alarm(_signum: int, _frame: object) -> None:
    raise TimeoutError("replay exceeded per-input timeout")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--repeats", type=int, default=5)
    parser.add_argument("--timeout", type=float, default=5.0)
    parser.add_argument("--output", type=Path, default=Path("/diagnostic/slow-unit-replay.json"))
    args = parser.parse_args()
    spec = importlib.util.spec_from_file_location(
        "aiocoap_slow_unit_target", "/opt/aiocoap-benchmark/fuzz_target.py"
    )
    if spec is None or spec.loader is None:
        raise RuntimeError("cannot load fuzz target")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    signal.signal(signal.SIGALRM, _alarm)
    results = []
    for path in sorted(Path("/diagnostic/artifacts").glob("slow-unit-*")):
        data = path.read_bytes()
        timings = []
        failures = []
        for repeat in range(args.repeats):
            started = time.perf_counter()
            try:
                signal.setitimer(signal.ITIMER_REAL, args.timeout)
                module.TestOneInput(data)
            except Exception as exc:
                failures.append(f"{type(exc).__name__}: {exc}")
            finally:
                signal.setitimer(signal.ITIMER_REAL, 0)
            timings.append(round(time.perf_counter() - started, 6))
        results.append({
            "file": path.name,
            "size_bytes": len(data),
            "repeats": args.repeats,
            "times_seconds": timings,
            "max_seconds": max(timings, default=0.0),
            "failures": failures,
        })
    args.output.write_text(json.dumps({"results": results}, indent=2) + "\n", encoding="utf-8")
    print(args.output.read_text(encoding="utf-8"), end="")
    return 1 if any(item["failures"] for item in results) else 0


if __name__ == "__main__":
    raise SystemExit(main())

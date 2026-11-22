#!/usr/bin/env python3
"""Replay every saved telnetlib3 corpus input through one isolated session."""
import argparse
import hashlib
import json
import signal
import time
from pathlib import Path

from fuzz_target import TestOneInput


class InputTimeout(Exception):
    pass


def alarm_handler(_signum, _frame):
    raise InputTimeout("per-input replay time limit exceeded")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("corpus", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--timeout", type=float, default=10.0)
    args = parser.parse_args()
    paths = sorted(p for p in args.corpus.iterdir()
                   if p.is_file() and p.name not in {"README.txt", "README.md", "SHA256SUMS", "manifest.txt"})
    rows = []
    for path in paths:
        payload = path.read_bytes()
        row = {"name": path.name, "bytes": len(payload),
               "sha256": hashlib.sha256(payload).hexdigest()}
        started = time.monotonic()
        signal.signal(signal.SIGALRM, alarm_handler)
        signal.setitimer(signal.ITIMER_REAL, args.timeout)
        try:
            TestOneInput(payload)
            row["status"] = "passed"
        except Exception as exc:
            row.update({"status": "failed", "error": f"{type(exc).__name__}: {exc}"})
        finally:
            signal.setitimer(signal.ITIMER_REAL, 0)
        row["duration_seconds"] = round(time.monotonic() - started, 6)
        rows.append(row)
        if row["status"] != "passed":
            break
    result = {"target": "telnetlib3 5.0.2 TelnetServer.TestOneInput",
              "corpus": str(args.corpus), "input_count": len(paths),
              "replayed_count": len(rows),
              "passed_count": sum(row["status"] == "passed" for row in rows),
              "failed_count": sum(row["status"] != "passed" for row in rows),
              "all_replayed": len(rows) == len(paths) and all(row["status"] == "passed" for row in rows),
              "per_input_timeout_seconds": args.timeout, "cases": rows}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: v for k, v in result.items() if k != "cases"}, indent=2))
    if not result["all_replayed"]:
        raise SystemExit(1)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Replay a corpus in one interpreter to avoid per-input Atheris startup cost."""
from __future__ import annotations

import argparse
import importlib.util
import json
import signal
import sys
import time
import traceback
from pathlib import Path


def _timeout(_signum: int, _frame: object) -> None:
    raise TimeoutError("input replay exceeded the per-input timeout")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("target", type=Path)
    parser.add_argument("corpus", type=Path)
    parser.add_argument("--timeout", type=float, default=5.0)
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()

    spec = importlib.util.spec_from_file_location("aiocoap_replay_target", args.target)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"cannot import fuzz target: {args.target}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    test_one_input = getattr(module, "TestOneInput")

    files = sorted(
        p for p in args.corpus.iterdir()
        if p.is_file() and not p.name.startswith(".") and p.name not in {"README.md", "SHA256SUMS"}
    )
    failures = []
    started = time.monotonic()
    signal.signal(signal.SIGALRM, _timeout)
    for path in files:
        try:
            signal.setitimer(signal.ITIMER_REAL, args.timeout)
            test_one_input(path.read_bytes())
        except Exception as exc:
            failures.append({
                "file": path.name,
                "exception": f"{type(exc).__name__}: {exc}",
                "traceback": "".join(traceback.format_exception(exc))[-3000:],
            })
        finally:
            signal.setitimer(signal.ITIMER_REAL, 0)

    summary = {
        "target": str(args.target),
        "corpus": str(args.corpus),
        "input_count": len(files),
        "failure_count": len(failures),
        "elapsed_seconds": round(time.monotonic() - started, 3),
        "replay_mode": "single-interpreter-per-input-call-with-SIGALRM-timeout",
        "failures": failures,
    }
    rendered = json.dumps(summary, indent=2, sort_keys=True)
    if args.json:
        args.json.write_text(rendered + "\n", encoding="utf-8")
    print(rendered)
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())

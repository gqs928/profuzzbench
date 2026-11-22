#!/usr/bin/env python3
"""Run AFLNet for a measured mutation interval after its initial dry-run."""
from __future__ import annotations

import json
import os
import signal
import subprocess
import sys
import time
from pathlib import Path


def main() -> int:
    if len(sys.argv) < 6 or sys.argv[4] != "--":
        print("usage: run_aflnet_timed.py SECONDS LOG CONTROL_JSON -- COMMAND [ARG ...]", file=sys.stderr)
        return 2
    duration = int(sys.argv[1])
    log_path = Path(sys.argv[2])
    control_path = Path(sys.argv[3])
    command = sys.argv[5:]
    if duration < 1 or not command:
        print("duration and command are required", file=sys.stderr)
        return 2
    log_path.parent.mkdir(parents=True, exist_ok=True)
    control_path.parent.mkdir(parents=True, exist_ok=True)
    launch_ns = time.monotonic_ns()
    mutation_start_ns: int | None = None
    stop_requested_ns: int | None = None
    last_signal_ns: int | None = None
    stop_signal_count = 0
    stop_reason = "early_exit"
    forced = False
    with log_path.open("wb") as log:
        proc = subprocess.Popen(command, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
        requested_signal: int | None = None

        def forward_signal(signum: int, _frame: object) -> None:
            nonlocal requested_signal, stop_requested_ns, last_signal_ns, stop_signal_count
            requested_signal = signum
            if proc.poll() is None:
                try:
                    proc.send_signal(signal.SIGINT)
                    stop_requested_ns = time.monotonic_ns()
                    last_signal_ns = stop_requested_ns
                    stop_signal_count += 1
                except ProcessLookupError:
                    pass

        old_int = signal.signal(signal.SIGINT, forward_signal)
        old_term = signal.signal(signal.SIGTERM, forward_signal)
        try:
            while proc.poll() is None:
                now_ns = time.monotonic_ns()
                if requested_signal is not None:
                    stop_reason = "external_signal"
                    break
                if mutation_start_ns is None:
                    try:
                        size = log_path.stat().st_size
                        with log_path.open("rb") as reader:
                            reader.seek(max(0, size - 16_384))
                            tail = reader.read()
                        if b"AFLNET_MUTATION_START" in tail:
                            mutation_start_ns = now_ns
                    except FileNotFoundError:
                        pass
                elif now_ns - mutation_start_ns >= duration * 1_000_000_000:
                    stop_reason = "requested_mutation_duration"
                    forced = True
                    proc.send_signal(signal.SIGINT)
                    stop_requested_ns = now_ns
                    last_signal_ns = now_ns
                    stop_signal_count += 1
                    break
                if now_ns - launch_ns >= (duration + 600) * 1_000_000_000:
                    stop_reason = "startup_guard_exceeded"
                    forced = True
                    proc.send_signal(signal.SIGINT)
                    break
                time.sleep(0.25)
            # AFLNet calls the testcase cleanup through system(). POSIX
            # temporarily ignores SIGINT in that call, so a single stop
            # signal can be lost if it lands during the reset hook. Retry
            # SIGINT until AFLNet exits, while keeping the mutation cutoff
            # anchored to the first requested stop time.
            stop_deadline_ns = time.monotonic_ns() + 120_000_000_000
            while proc.poll() is None and time.monotonic_ns() < stop_deadline_ns:
                now_ns = time.monotonic_ns()
                if last_signal_ns is None or now_ns - last_signal_ns >= 250_000_000:
                    try:
                        proc.send_signal(signal.SIGINT)
                        last_signal_ns = now_ns
                        stop_signal_count += 1
                    except ProcessLookupError:
                        break
                try:
                    proc.wait(timeout=0.05)
                except subprocess.TimeoutExpired:
                    pass
            if proc.poll() is None:
                proc.kill()
                return_code = proc.wait()
                stop_reason = "termination_timeout"
            else:
                return_code = proc.returncode
        finally:
            signal.signal(signal.SIGINT, old_int)
            signal.signal(signal.SIGTERM, old_term)
    end_ns = time.monotonic_ns()
    stop_reference_ns = stop_requested_ns if stop_requested_ns is not None else end_ns
    active_ns = 0 if mutation_start_ns is None else max(0, stop_reference_ns - mutation_start_ns)
    record = {
        "requested_mutation_seconds": duration,
        "measured_mutation_seconds": round(active_ns / 1_000_000_000, 3),
        "shutdown_seconds": round((end_ns - stop_reference_ns) / 1_000_000_000, 3),
        "stop_signal_count": stop_signal_count,
        "overall_wall_seconds": round((end_ns - launch_ns) / 1_000_000_000, 3),
        "mutation_timer_anchor": "AFLNet patched state-aware loop: AFLNET_MUTATION_START",
        "stop_reason": stop_reason,
        "wrapper_sent_sigint": forced,
        "external_signal": requested_signal,
        "aflnet_exit_code": return_code,
        "command": command,
    }
    control_path.write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(record, ensure_ascii=False))
    if stop_reason == "requested_mutation_duration" and active_ns >= duration * 1_000_000_000 and return_code == 0:
        return 0
    return return_code if return_code != 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())

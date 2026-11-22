#!/usr/bin/env python3
"""Replay samples against fresh Modbus/TCP service processes and classify findings."""
from __future__ import annotations
import argparse
import json
import os
import socket
import subprocess
import time
from pathlib import Path


def process_alive(pidfile: Path) -> bool:
    try:
        pid = int(pidfile.read_text())
        state = Path(f"/proc/{pid}/stat").read_text().split()[2]
        return state != "Z"
    except (OSError, ValueError, IndexError):
        return False


def replay(path: Path, timeout: float, port: int, work: Path, logdir: Path) -> dict[str, object]:
    data = path.read_bytes()
    started = time.monotonic()
    before = set(logdir.glob("*.log")) if logdir.exists() else set()
    reset = subprocess.run(["/opt/modbus/reset-target.sh"], capture_output=True, text=True, timeout=30)
    if reset.returncode:
        return {"sample": path.name, "bytes": len(data), "status": "reset_failure",
                "reset_exit_code": reset.returncode, "reset_stderr": reset.stderr[-500:]}
    event = "no_response"
    response_bytes = 0
    error = None
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=2) as sock:
            sock.settimeout(min(timeout, 0.2))
            sock.sendall(data)
            while response_bytes < 1024 * 1024:
                block = sock.recv(65536)
                if not block:
                    event = "eof"
                    break
                response_bytes += len(block)
                event = "response"
    except socket.timeout:
        event = "response" if response_bytes else "no_response"
    except OSError as exc:
        event = "connect_or_io_error"
        error = f"{type(exc).__name__}: {exc}"
    alive = process_alive(work / "service.pid")
    new_logs = set(logdir.glob("*.log")) - before if logdir.exists() else set()
    diagnostics = []
    for log in sorted(new_logs):
        try:
            contents = log.read_bytes()
        except OSError:
            continue
        if b"AddressSanitizer" in contents or b"runtime error:" in contents or b"UndefinedBehaviorSanitizer" in contents:
            diagnostics.append(log.name)
    if diagnostics:
        status = "sanitizer_finding"
    elif not alive:
        status = "target_exited"
    else:
        status = "pass"
    row: dict[str, object] = {
        "sample": path.name, "bytes": len(data), "event": event,
        "response_bytes": response_bytes, "target_alive_after_send": alive,
        "status": status, "diagnostic_logs": diagnostics,
        "elapsed_seconds": round(time.monotonic() - started, 3),
    }
    if error:
        row["error"] = error
    return row


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("corpus", type=Path)
    ap.add_argument("output", type=Path)
    ap.add_argument("--timeout", type=float, default=2.0)
    ap.add_argument("--max-cases", type=int, default=10000)
    args = ap.parse_args()
    if not 0 < args.timeout <= 30 or not 1 <= args.max_cases <= 10000:
        ap.error("timeout must be in (0,30], max-cases in [1,10000]")
    kind = os.environ.get("TARGET_KIND", "libmodbus")
    port = 1502 if kind == "libmodbus" else 1503
    work = Path(os.environ.get("WORKDIR", "/tmp/modbus-bench/target-runtime"))
    logdir = Path(os.environ.get("TARGET_LOG_DIR", "/tmp/modbus-bench/target-logs"))
    all_samples = sorted(p for p in args.corpus.rglob("*") if p.is_file() and
                         (p.suffix == ".raw" or p.name.startswith("id:")))
    omitted = max(0, len(all_samples) - args.max_cases)
    samples = all_samples[:args.max_cases]
    rows = [replay(path, args.timeout, port, work, logdir) for path in samples]
    subprocess.run(["/opt/modbus/stop-services.sh"], check=False)
    infra_failures = sum(row["status"] == "reset_failure" for row in rows)
    report = {
        "implementation": "libmodbus 3.2.0" if kind == "libmodbus" else "modbus-tk 1.1.5",
        "protocol": "Modbus/TCP", "replay_semantics": "restart the target process before every sample",
        "timeout_seconds": args.timeout, "samples_found": len(all_samples),
        "samples_replayed": len(rows), "samples_omitted": omitted,
        "infra_failures": infra_failures,
        "finding_counts": {name: sum(row.get("status") == name for row in rows)
                           for name in ("sanitizer_finding", "target_exited")},
        "event_counts": {name: sum(row.get("event") == name for row in rows)
                         for name in ("response", "eof", "no_response", "connect_or_io_error")},
        "rows": rows,
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({key: value for key, value in report.items() if key != "rows"}, indent=2))
    return 1 if infra_failures or omitted else 0


if __name__ == "__main__":
    raise SystemExit(main())

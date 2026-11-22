#!/usr/bin/env python3
"""Replay samples against fresh OPC UA Binary over TCP service processes and classify findings."""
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


def split_uacp_regions(data: bytes) -> list[bytes]:
    """Use the same UACP frame segmentation as AFLNet's OPC UA adapter."""
    regions: list[bytes] = []
    offset = 0
    while offset < len(data):
        remaining = len(data) - offset
        if remaining < 8:
            regions.append(data[offset:])
            break
        size = int.from_bytes(data[offset + 4:offset + 8], "little")
        if size < 8 or size > remaining:
            regions.append(data[offset:])
            break
        regions.append(data[offset:offset + size])
        offset += size
    return regions


def replay(path: Path, timeout: float, port: int, work: Path, logdir: Path) -> dict[str, object]:
    data = path.read_bytes()
    started = time.monotonic()
    before = set(logdir.glob("*.log")) if logdir.exists() else set()
    reset = subprocess.run(["/opt/node-opcua-bench/reset-target.sh"], capture_output=True, text=True, timeout=30)
    if reset.returncode:
        return {"sample": path.name, "bytes": len(data), "status": "reset_failure",
                "reset_exit_code": reset.returncode, "reset_stderr": reset.stderr[-500:]}
    event = "no_response"
    response_bytes = 0
    response_data = bytearray()
    exchanges: list[dict[str, object]] = []
    error = None
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=2) as sock:
            sock.settimeout(min(timeout, 0.2))

            def receive_until_quiet() -> tuple[bytes, str]:
                received = bytearray()
                terminal = "quiet"
                while len(response_data) + len(received) < 1024 * 1024:
                    try:
                        block = sock.recv(65536)
                    except socket.timeout:
                        break
                    if not block:
                        terminal = "eof"
                        break
                    received.extend(block)
                return bytes(received), terminal

            # AFLNet probes once after connect, then sends each parsed UACP frame
            # as a separate message and waits for its response before continuing.
            initial_data, initial_terminal = receive_until_quiet()
            response_data.extend(initial_data)
            response_bytes += len(initial_data)
            if initial_terminal == "eof":
                event = "eof"
            for region in split_uacp_regions(data):
                if event == "eof":
                    break
                sock.sendall(region)
                received, terminal = receive_until_quiet()
                response_data.extend(received)
                response_bytes += len(received)
                exchanges.append({
                    "request_type": region[:3].decode("ascii", "replace"),
                    "request_bytes": len(region),
                    "response_bytes": len(received),
                    "response_types": [frame.get("type") for frame in parse_uacp_frames(received)],
                    "terminal": terminal,
                })
                if terminal == "eof":
                    event = "eof"
                elif received:
                    event = "response"
                elif response_bytes == 0:
                    event = "no_response"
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
    response_frames = parse_uacp_frames(bytes(response_data))
    row: dict[str, object] = {
        "sample": path.name, "bytes": len(data), "event": event,
        "response_bytes": response_bytes, "target_alive_after_send": alive,
        "response_frames": response_frames, "exchanges": exchanges,
        "status": status, "diagnostic_logs": diagnostics,
        "elapsed_seconds": round(time.monotonic() - started, 3),
    }
    if error:
        row["error"] = error
    return row


def parse_uacp_frames(data: bytes) -> list[dict[str, object]]:
    response_frames: list[dict[str, object]] = []
    offset = 0
    while len(data) - offset >= 8:
        frame_type = data[offset:offset + 3].decode("ascii", "replace")
        frame_size = int.from_bytes(data[offset + 4:offset + 8], "little")
        if frame_size < 8 or frame_size > len(data) - offset:
            response_frames.append({"type": frame_type, "declared_bytes": frame_size, "complete": False})
            break
        response_frames.append({"type": frame_type, "bytes": frame_size, "complete": True})
        offset += frame_size
    return response_frames


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("corpus", type=Path)
    ap.add_argument("output", type=Path)
    ap.add_argument("--timeout", type=float, default=2.0)
    ap.add_argument("--max-cases", type=int, default=10000)
    args = ap.parse_args()
    if not 0 < args.timeout <= 30 or not 1 <= args.max_cases <= 10000:
        ap.error("timeout must be in (0,30], max-cases in [1,10000]")
    port = 4841
    work = Path(os.environ.get("WORKDIR", "/tmp/node-opcua-bench/target-runtime"))
    logdir = Path(os.environ.get("TARGET_LOG_DIR", "/tmp/node-opcua-bench/target-logs"))
    all_samples = sorted(p for p in args.corpus.rglob("*") if p.is_file() and
                         (p.suffix == ".raw" or p.name.startswith("id:")))
    omitted = max(0, len(all_samples) - args.max_cases)
    samples = all_samples[:args.max_cases]
    rows = [replay(path, args.timeout, port, work, logdir) for path in samples]
    subprocess.run(["/opt/node-opcua-bench/stop-services.sh"], check=False)
    infra_failures = sum(row["status"] == "reset_failure" for row in rows)
    report = {
        "implementation": "node-opcua 2.187.3",
        "protocol": "OPC UA Binary over TCP", "replay_semantics": "restart the target process before every sample",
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

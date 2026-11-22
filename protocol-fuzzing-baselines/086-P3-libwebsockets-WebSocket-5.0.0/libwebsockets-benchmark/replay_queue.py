#!/usr/bin/env python3
"""Replay AFLNet raw queue entries against fresh LWS 5.0.0 server processes."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import pathlib
import signal
import socket
import subprocess
import tempfile
import time


def wait_listener(proc: subprocess.Popen[bytes], port: int, timeout: float) -> bool:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if proc.poll() is not None:
            return False
        try:
            with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                return True
        except OSError:
            time.sleep(0.05)
    return False


def stop(proc: subprocess.Popen[bytes]) -> int | None:
    if proc.poll() is None:
        try:
            os.killpg(proc.pid, signal.SIGTERM)
        except ProcessLookupError:
            pass
        try:
            proc.wait(timeout=2)
        except subprocess.TimeoutExpired:
            try:
                os.killpg(proc.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            proc.wait(timeout=2)
    return proc.returncode


def replay(path: pathlib.Path, target: pathlib.Path, port: int,
           timeout: float) -> dict[str, object]:
    payload = path.read_bytes()
    row: dict[str, object] = {
        "file": path.name,
        "size": len(payload),
        "sha256": hashlib.sha256(payload).hexdigest(),
        "input_format": "raw AFLNet queue bytes",
    }
    with tempfile.TemporaryFile() as log:
        proc = subprocess.Popen(
            [str(target), "-p", str(port), "-n", "-I", "-i", "lo"],
            stdout=log,
            stderr=log,
            start_new_session=True,
        )
        try:
            if not wait_listener(proc, port, timeout):
                row.update({"listener_ready": False, "exit_before_input": proc.poll()})
                return row
            row["listener_ready"] = True
            response = bytearray()
            transport_error = None
            sent = False
            try:
                with socket.create_connection(("127.0.0.1", port), timeout=timeout) as sock:
                    sock.settimeout(min(timeout, 0.25))
                    if payload:
                        sock.sendall(payload)
                        sent = True
                    deadline = time.monotonic() + min(timeout, 0.5)
                    while time.monotonic() < deadline and len(response) < 262144:
                        try:
                            chunk = sock.recv(min(65536, 262144 - len(response)))
                        except socket.timeout:
                            break
                        if not chunk:
                            break
                        response.extend(chunk)
            except OSError as exc:
                transport_error = f"{type(exc).__name__}: {exc}"
            time.sleep(0.05)
            row.update({
                "input_sent": sent,
                "response_bytes": len(response),
                "response_prefix_hex": bytes(response[:96]).hex(),
                "transport_error": transport_error,
                "target_alive_after_input": proc.poll() is None,
                "target_exit_code_before_cleanup": proc.poll(),
            })
        finally:
            row["target_exit_code_after_cleanup"] = stop(proc)
        log.seek(max(0, log.tell() - 4096))
        row["target_log_tail"] = log.read().decode("utf-8", errors="replace")
    return row


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("queue", type=pathlib.Path)
    parser.add_argument("--target", type=pathlib.Path, default=pathlib.Path("build/bin/libwebsockets-test-server"))
    parser.add_argument("--port", type=int, default=17861)
    parser.add_argument("--timeout", type=float, default=3.0)
    parser.add_argument("--limit", type=int)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    args = parser.parse_args()
    files = sorted(path for path in args.queue.iterdir()
                   if path.is_file() and not path.name.startswith("."))
    if args.limit is not None:
        files = files[:args.limit]
    records = [replay(path, args.target, args.port + index, args.timeout)
               for index, path in enumerate(files)]
    failures = [row["file"] for row in records
                if not row.get("listener_ready") or not row.get("input_sent")
                or not row.get("target_alive_after_input")]
    result = {
        "implementation": "libwebsockets 5.0.0 test-server",
        "scope": "fresh-process replay of raw AFLNet queue entries; malformed inputs may be rejected, but must not terminate the server",
        "queue_files": len(files),
        "listeners_ready": sum(bool(row.get("listener_ready")) for row in records),
        "inputs_sent": sum(bool(row.get("input_sent")) for row in records),
        "targets_alive_after_input": sum(bool(row.get("target_alive_after_input")) for row in records),
        "failures": failures,
        "acceptance_pass": not failures,
        "records": records,
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({key: value for key, value in result.items() if key != "records"}, indent=2))
    if failures:
        raise SystemExit(1)


if __name__ == "__main__":
    main()

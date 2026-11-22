#!/usr/bin/env python3
"""Verify real RESP2/RESP3 behavior against a fresh Dragonfly process."""
from __future__ import annotations

import argparse
import json
import os
import socket
import subprocess
import time
from pathlib import Path


def read_line(stream) -> bytes:
    line = stream.readline(1024 * 1024)
    if not line.endswith(b"\r\n"):
        raise RuntimeError(f"incomplete RESP line: {line[:120]!r}")
    return line


def read_reply(stream) -> bytes:
    header = read_line(stream)
    if header.startswith(b"$"):
        size = int(header[1:-2])
        if size == -1:
            return header
        payload = stream.read(size + 2)
        if len(payload) != size + 2 or not payload.endswith(b"\r\n"):
            raise RuntimeError("incomplete RESP bulk string")
        return header + payload
    return header


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--target", default="/opt/dragonfly/dragonfly-smoke")
    parser.add_argument("--port", type=int, default=6379)
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    log_path = args.report.with_suffix(".server.log") if args.report else Path("/tmp/dragonfly-protocol-smoke.log")
    env = os.environ.copy()
    env["ASAN_OPTIONS"] = env.get("ASAN_OPTIONS", "abort_on_error=1:symbolize=0:detect_leaks=0")
    command = [
        args.target,
        "--bind=127.0.0.1",
        f"--port={args.port}",
        "--proactor_threads=1",
        "--version_check=false",
        "--dbfilename=",
        "--logtostderr",
    ]
    started = time.monotonic()
    status = "failed"
    checks: list[dict[str, str]] = []
    process = None
    try:
        with log_path.open("wb") as log:
            process = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=log,
                                       stderr=subprocess.STDOUT, env=env)
            connection = None
            stream = None
            deadline = time.monotonic() + 30
            last_error: Exception | None = None
            while time.monotonic() < deadline:
                if process.poll() is not None:
                    raise RuntimeError(f"Dragonfly exited during startup: {process.returncode}")
                try:
                    connection = socket.create_connection(("127.0.0.1", args.port), timeout=1)
                    connection.settimeout(5)
                    stream = connection.makefile("rb")
                    connection.sendall(b"*1\r\n$4\r\nPING\r\n")
                    reply = read_reply(stream)
                    if reply != b"+PONG\r\n":
                        raise RuntimeError(f"PING returned {reply!r}")
                    checks.append({"check": "RESP2 PING", "reply": reply.decode("ascii").strip()})
                    break
                except (OSError, RuntimeError) as exc:
                    last_error = exc
                    if stream:
                        stream.close()
                        stream = None
                    if connection:
                        connection.close()
                        connection = None
                    time.sleep(0.1)
            else:
                raise RuntimeError(f"Dragonfly did not answer PING: {last_error}")

            assert connection is not None and stream is not None
            for request, expected, label in (
                (b"*3\r\n$3\r\nSET\r\n$9\r\nsmoke:key\r\n$5\r\nvalue\r\n", b"+OK\r\n", "RESP2 SET"),
                (b"*2\r\n$3\r\nGET\r\n$9\r\nsmoke:key\r\n", b"$5\r\nvalue\r\n", "RESP2 GET"),
            ):
                connection.sendall(request)
                reply = read_reply(stream)
                if reply != expected:
                    raise RuntimeError(f"{label} returned {reply!r}, expected {expected!r}")
                checks.append({"check": label, "reply": reply.decode("ascii").strip()})
            stream.close()
            connection.close()

            with socket.create_connection(("127.0.0.1", args.port), timeout=5) as conn:
                conn.settimeout(5)
                hello_stream = conn.makefile("rb")
                conn.sendall(b"*2\r\n$5\r\nHELLO\r\n$1\r\n3\r\n")
                first_line = read_line(hello_stream)
                if not first_line.startswith(b"%"):
                    raise RuntimeError(f"HELLO 3 did not return a RESP3 map: {first_line!r}")
                checks.append({"check": "RESP3 HELLO 3", "reply_prefix": first_line.decode("ascii").strip()})
                hello_stream.close()
        status = "pass"
        return 0
    finally:
        if process and process.poll() is None:
            process.terminate()
            try:
                process.wait(timeout=10)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait(timeout=5)
        report = {
            "implementation": "Dragonfly v2.1",
            "status": status,
            "checks": checks,
            "elapsed_seconds": round(time.monotonic() - started, 3),
            "server_log": str(log_path),
        }
        if args.report:
            args.report.parent.mkdir(parents=True, exist_ok=True)
            args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(report, indent=2))


if __name__ == "__main__":
    raise SystemExit(main())

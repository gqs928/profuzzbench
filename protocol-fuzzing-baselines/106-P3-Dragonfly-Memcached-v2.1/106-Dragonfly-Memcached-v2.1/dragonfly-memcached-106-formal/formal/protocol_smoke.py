#!/usr/bin/env python3
"""Verify VERSION and STATS on Dragonfly's real Memcached TCP listener."""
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
        raise RuntimeError(f"incomplete Memcached response line: {line[:120]!r}")
    return line


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--target", default="/opt/dragonfly/dragonfly-smoke")
    ap.add_argument("--port", type=int, default=11211)
    ap.add_argument("--report", type=Path)
    args = ap.parse_args()
    log = args.report.with_suffix(".server.log") if args.report else Path("/tmp/dragonfly-smoke.log")
    env = os.environ.copy()
    env["ASAN_OPTIONS"] = env.get("ASAN_OPTIONS", "abort_on_error=1:symbolize=0:detect_leaks=0")
    command = [args.target, "--bind=127.0.0.1", "--port=6379",
               f"--memcached_port={args.port}", "--proactor_threads=1",
               "--version_check=false", "--dbfilename=", "--afl_loop_limit=1",
               "--logtostderr"]
    began = time.monotonic()
    checks: list[dict[str, object]] = []
    proc = None
    report: dict[str, object] = {
        "implementation": "Dragonfly v2.1",
        "protocol": "Memcached ASCII over TCP",
        "status": "failed",
    }
    try:
        with log.open("wb") as output:
            # Keep stdin open and empty while exercising the listener. In its
            # standalone fallback, the upstream adapter waits briefly for input.
            proc = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=output,
                                    stderr=subprocess.STDOUT, env=env)
            deadline = time.monotonic() + 5
            last_error = None
            while time.monotonic() < deadline:
                if proc.poll() is not None:
                    raise RuntimeError(f"Dragonfly exited during startup: {proc.returncode}")
                try:
                    with socket.create_connection(("127.0.0.1", args.port), timeout=1) as sock:
                        sock.settimeout(2)
                        stream = sock.makefile("rb")
                        sock.sendall(b"version\r\n")
                        version = read_line(stream)
                        if not version.startswith(b"VERSION "):
                            raise RuntimeError(f"VERSION returned {version!r}")
                        checks.append({"check": "VERSION", "reply": version.decode().strip()})
                        sock.sendall(b"stats\r\n")
                        stat_count = 0
                        for _ in range(10000):
                            line = read_line(stream)
                            if line == b"END\r\n":
                                break
                            if not line.startswith(b"STAT "):
                                raise RuntimeError(f"unexpected STATS line: {line[:120]!r}")
                            stat_count += 1
                        else:
                            raise RuntimeError("STATS response did not terminate")
                        checks.append({"check": "STATS", "lines": stat_count})
                        stream.close()
                    break
                except (OSError, RuntimeError) as exc:
                    last_error = exc
                    time.sleep(0.05)
            else:
                raise RuntimeError(f"Memcached listener smoke failed: {last_error}")
        report["status"] = "pass"
        rc = 0
    except Exception as exc:
        report["error"] = f"{type(exc).__name__}: {exc}"
        rc = 1
    finally:
        if proc and proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait(timeout=5)
        report["checks"] = checks
        report["elapsed_seconds"] = round(time.monotonic() - began, 3)
        report["server_log"] = str(log)
        if args.report:
            args.report.parent.mkdir(parents=True, exist_ok=True)
            args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(report, indent=2))
    return rc


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Verify the Memcached ASCII path through Twemproxy to a real backend."""
from __future__ import annotations

import argparse
import json
import socket
import subprocess
import time
from pathlib import Path


def line(stream) -> bytes:
    value = stream.readline(1024 * 1024)
    if not value.endswith(b"\r\n"):
        raise RuntimeError(f"incomplete response line: {value[:120]!r}")
    return value


def start() -> None:
    subprocess.run(["/opt/benchmark/start-services.sh"], check=True)


def stop() -> None:
    subprocess.run(["/opt/benchmark/stop-services.sh"], check=False)


def run() -> dict[str, object]:
    checks = []
    with socket.create_connection(("127.0.0.1", 11211), timeout=5) as sock:
        sock.settimeout(5)
        stream = sock.makefile("rb")
        sock.sendall(b"version\r\n")
        version = line(stream)
        if not version.startswith(b"VERSION "):
            raise RuntimeError(f"VERSION returned {version!r}")
        checks.append({"check": "VERSION", "reply": version.decode().strip()})

        sock.sendall(b"set smoke:key 0 0 5\r\nvalue\r\n")
        stored = line(stream)
        if stored != b"STORED\r\n":
            raise RuntimeError(f"SET returned {stored!r}")
        checks.append({"check": "SET", "reply": stored.decode().strip()})

        sock.sendall(b"get smoke:key\r\n")
        value = line(stream)
        if value != b"VALUE smoke:key 0 5\r\n":
            raise RuntimeError(f"GET header returned {value!r}")
        body = stream.read(7)
        if body != b"value\r\n":
            raise RuntimeError(f"GET body returned {body!r}")
        if line(stream) != b"END\r\n":
            raise RuntimeError("GET terminator missing")
        checks.append({"check": "GET", "reply": "VALUE smoke:key ... value"})

        sock.sendall(b"set smoke:counter 0 0 1\r\n9\r\nincr smoke:counter 2\r\n")
        if line(stream) != b"STORED\r\n":
            raise RuntimeError("counter SET failed")
        counter = line(stream)
        if counter != b"11\r\n":
            raise RuntimeError(f"INCR returned {counter!r}")
        checks.append({"check": "INCR", "reply": counter.decode().strip()})

        sock.sendall(b"delete smoke:key\r\n")
        deleted = line(stream)
        if deleted != b"DELETED\r\n":
            raise RuntimeError(f"DELETE returned {deleted!r}")
        checks.append({"check": "DELETE", "reply": deleted.decode().strip()})

        sock.sendall(b"stats\r\n")
        stats_lines = []
        for _ in range(10000):
            current = line(stream)
            if current == b"END\r\n":
                break
            stats_lines.append(current)
        else:
            raise RuntimeError("STATS response did not terminate")
        checks.append({"check": "STATS", "lines": len(stats_lines)})
        stream.close()
    return {"status": "pass", "checks": checks}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", type=Path)
    args = ap.parse_args()
    begin = time.monotonic()
    report: dict[str, object] = {
        "implementation": "Twemproxy 0.5.0",
        "protocol": "Memcached ASCII over TCP",
        "status": "failed",
    }
    try:
        stop()
        start()
        report.update(run())
    except Exception as exc:
        report["error"] = f"{type(exc).__name__}: {exc}"
        rc = 1
    else:
        rc = 0
    finally:
        stop()
        report["elapsed_seconds"] = round(time.monotonic() - begin, 3)
        if args.report:
            args.report.parent.mkdir(parents=True, exist_ok=True)
            args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(report, indent=2))
    return rc


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Smoke-check a running Couchbase Data Service through binary KV requests."""
from __future__ import annotations

import json
import socket
import sys
import time
from pathlib import Path

import couchbase_client as cb


def require(opcode: int, status: int, expected_opcode: int, *, label: str) -> None:
    if opcode != expected_opcode or status != 0:
        raise RuntimeError(f"{label}: got opcode=0x{opcode:02x}, status=0x{status:04x}")


def run_once(index: int) -> dict[str, object]:
    key = f"codex-smoke-{index}".encode()
    value = b"binary-kv-smoke"
    transcript: list[dict[str, int | str]] = []
    with cb.connect() as sock:
        opcode, status, _ = cb.exchange(sock, cb.packet(0x01, key=key,
            extras=b"\0\0\0\0\0\0\0\0", value=value, opaque=10 + index))
        require(opcode, status, 0x01, label="SET")
        transcript.append({"command": "SET", "status": status})
        opcode, status, body = cb.exchange(sock, cb.packet(0x00, key=key, opaque=20 + index))
        require(opcode, status, 0x00, label="GET")
        if not body.endswith(value):
            raise RuntimeError(f"GET returned unexpected body: {body!r}")
        transcript.append({"command": "GET", "status": status, "value": value.decode()})
        opcode, status, _ = cb.exchange(sock, cb.packet(0x04, key=key, opaque=30 + index))
        require(opcode, status, 0x04, label="DELETE")
        transcript.append({"command": "DELETE", "status": status})
        opcode, status, _ = cb.exchange(sock, cb.packet(0x00, key=key, opaque=40 + index))
        if opcode != 0x00 or status != 0x0001:
            raise RuntimeError(f"GET after DELETE should return KEY_ENOENT, got 0x{status:04x}")
        transcript.append({"command": "GET after DELETE", "status": status})

    cb.flush_bucket()
    time.sleep(0.1)
    with cb.connect() as sock:
        opcode, status, _ = cb.exchange(sock, cb.packet(0x00, key=key, opaque=50 + index))
        if opcode != 0x00 or status != 0x0001:
            raise RuntimeError(f"GET after bucket flush should return KEY_ENOENT, got 0x{status:04x}")
        transcript.append({"command": "GET after bucket flush", "status": status})
    return {"run": index, "bucket": cb.BUCKET.decode(errors="replace"), "transcript": transcript}


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: protocol_smoke.py OUTPUT_DIR", file=sys.stderr)
        return 2
    output = Path(sys.argv[1])
    output.mkdir(parents=True, exist_ok=True)
    results = [run_once(index) for index in range(1, 4)]
    (output / "protocol-smoke.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
    (output / "protocol-smoke.txt").write_text(
        "PASS: 3 independent TCP clients; SASL PLAIN, SELECT_BUCKET, SET, GET, DELETE, "
        "KEY_ENOENT and authenticated REST bucket flush\n", encoding="utf-8")
    print("PASS: 3 independent Couchbase binary-protocol smoke runs")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

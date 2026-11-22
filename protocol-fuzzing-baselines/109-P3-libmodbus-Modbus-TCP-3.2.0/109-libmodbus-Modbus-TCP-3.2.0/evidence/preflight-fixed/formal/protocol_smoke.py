#!/usr/bin/env python3
"""Verify real Modbus/TCP transactions against the selected target."""
from __future__ import annotations
import argparse
import json
import os
import socket
import struct
import subprocess
import time
from pathlib import Path


def adu(tid: int, function: int, data: bytes, unit: int = 1) -> bytes:
    pdu = bytes([function]) + data
    return struct.pack(">HHHB", tid, 0, len(pdu) + 1, unit) + pdu


def recv_exact(sock: socket.socket, size: int) -> bytes:
    result = bytearray()
    while len(result) < size:
        chunk = sock.recv(size - len(result))
        if not chunk:
            raise RuntimeError(f"EOF after {len(result)} of {size} response bytes")
        result.extend(chunk)
    return bytes(result)


def request(port: int, packet: bytes) -> bytes:
    with socket.create_connection(("127.0.0.1", port), timeout=3) as sock:
        sock.settimeout(3)
        sock.sendall(packet)
        mbap = recv_exact(sock, 7)
        length = int.from_bytes(mbap[4:6], "big")
        return mbap + recv_exact(sock, length - 1)


def run(kind: str, port: int) -> dict[str, object]:
    checks: list[dict[str, object]] = []
    read = request(port, adu(1, 3, struct.pack(">HH", 0, 2)))
    if read != bytes.fromhex("00010000000701030400000001"):
        raise RuntimeError(f"FC03 response mismatch: {read.hex()}")
    checks.append({"check": "FC03 read holding registers", "response_hex": read.hex()})
    write_req = adu(2, 6, struct.pack(">HH", 10, 0x1234))
    write = request(port, write_req)
    if write != write_req:
        raise RuntimeError(f"FC06 response mismatch: {write.hex()}")
    checks.append({"check": "FC06 write single register", "response_hex": write.hex()})
    exception = request(port, adu(3, 0x41, b""))
    if exception != adu(3, 0xC1, b"\x01"):
        raise RuntimeError(f"illegal-function exception mismatch: {exception.hex()}")
    checks.append({"check": "illegal function exception", "response_hex": exception.hex()})
    return {"implementation": "libmodbus 3.2.0" if kind == "libmodbus" else "modbus-tk 1.1.5",
            "protocol": "Modbus/TCP", "status": "pass", "checks": checks}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", type=Path)
    args = ap.parse_args()
    kind = os.environ.get("TARGET_KIND", "libmodbus")
    port = 1502 if kind == "libmodbus" else 1503
    report: dict[str, object] = {"status": "failed", "target_kind": kind}
    started = time.monotonic()
    rc = 0
    try:
        subprocess.run(["/opt/modbus/reset-target.sh"], check=True, timeout=30)
        report.update(run(kind, port))
    except Exception as exc:
        report["error"] = f"{type(exc).__name__}: {exc}"
        rc = 1
    finally:
        subprocess.run(["/opt/modbus/stop-services.sh"], check=False)
        report["elapsed_seconds"] = round(time.monotonic() - started, 3)
        if args.report:
            args.report.parent.mkdir(parents=True, exist_ok=True)
            args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
        print(json.dumps(report, indent=2))
    return rc


if __name__ == "__main__":
    raise SystemExit(main())

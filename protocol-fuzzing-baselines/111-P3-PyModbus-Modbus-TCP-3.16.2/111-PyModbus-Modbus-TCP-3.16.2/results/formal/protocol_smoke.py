#!/usr/bin/env python3
"""Check deterministic Modbus/TCP server behavior using raw ADUs."""
from __future__ import annotations

import argparse
import json
import socket
import struct
import time
from pathlib import Path


def adu(tid: int, function: int, data: bytes, unit: int = 1) -> bytes:
    pdu = bytes([function]) + data
    return struct.pack(">HHHB", tid, 0, len(pdu) + 1, unit) + pdu


def receive_adu(sock: socket.socket) -> bytes:
    data = bytearray()
    while len(data) < 7:
        block = sock.recv(7 - len(data))
        if not block:
            raise RuntimeError(f"EOF in MBAP header after {len(data)} bytes")
        data.extend(block)
    length = int.from_bytes(data[4:6], "big")
    if not 2 <= length <= 254:
        raise RuntimeError(f"invalid response MBAP length {length}")
    while len(data) < 6 + length:
        block = sock.recv(6 + length - len(data))
        if not block:
            raise RuntimeError("EOF in response PDU")
        data.extend(block)
    return bytes(data)


def request(packet: bytes, port: int) -> bytes:
    with socket.create_connection(("127.0.0.1", port), timeout=3) as sock:
        sock.settimeout(3)
        sock.sendall(packet)
        return receive_adu(sock)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--report", type=Path)
    parser.add_argument("--port", type=int, default=1502)
    args = parser.parse_args()
    started = time.monotonic()
    checks = []
    try:
        read = request(adu(1, 3, struct.pack(">HH", 0, 2)), args.port)
        expected_read = bytes.fromhex("00010000000701030401020102")
        if read != expected_read:
            raise RuntimeError(f"FC03 response mismatch: {read.hex()}")
        checks.append({"check": "FC03 read fixed holding registers", "response_hex": read.hex()})

        write_req = adu(2, 6, struct.pack(">HH", 10, 0x1234))
        write = request(write_req, args.port)
        if write != write_req:
            raise RuntimeError(f"FC06 echo mismatch: {write.hex()}")
        checks.append({"check": "FC06 write single register", "response_hex": write.hex()})

        coil = request(adu(3, 1, struct.pack(">HH", 0, 8)), args.port)
        if coil != bytes.fromhex("00030000000401010100"):
            raise RuntimeError(f"FC01 response mismatch: {coil.hex()}")
        checks.append({"check": "FC01 read coils", "response_hex": coil.hex()})

        illegal = request(adu(4, 0x41, b""), args.port)
        if illegal != bytes.fromhex("00040000000301c101"):
            raise RuntimeError(f"unsupported-function exception mismatch: {illegal.hex()}")
        checks.append({"check": "unsupported function exception", "response_hex": illegal.hex()})
        report = {"implementation": "PyModbus 3.16.2", "protocol": "Modbus/TCP", "status": "pass", "checks": checks}
        rc = 0
    except Exception as exc:
        report = {"implementation": "PyModbus 3.16.2", "protocol": "Modbus/TCP", "status": "failed", "error": f"{type(exc).__name__}: {exc}", "checks": checks}
        rc = 1
    report["elapsed_seconds"] = round(time.monotonic() - started, 3)
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(report, indent=2))
    return rc


if __name__ == "__main__":
    raise SystemExit(main())

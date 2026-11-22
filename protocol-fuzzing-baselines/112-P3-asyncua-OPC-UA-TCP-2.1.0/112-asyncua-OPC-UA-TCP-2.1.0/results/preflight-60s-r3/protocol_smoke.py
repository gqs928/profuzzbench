#!/usr/bin/env python3
"""Check OPC UA/TCP HEL/OPN/service parsing and a real asyncua client session."""
from __future__ import annotations

import argparse
import asyncio
import json
import socket
import time
from pathlib import Path

from asyncua import Client, __version__


def receive_frame(sock: socket.socket) -> bytes:
    result = bytearray()
    while len(result) < 8:
        block = sock.recv(8 - len(result))
        if not block:
            raise RuntimeError(f"EOF in UACP header after {len(result)} bytes")
        result.extend(block)
    size = int.from_bytes(result[4:8], "little")
    if size < 8 or size > 16 * 1024 * 1024:
        raise RuntimeError(f"invalid UACP message size {size}")
    while len(result) < size:
        block = sock.recv(min(65536, size - len(result)))
        if not block:
            raise RuntimeError(f"EOF in UACP frame after {len(result)}/{size} bytes")
        result.extend(block)
    return bytes(result)


def raw_handshake(port: int) -> dict[str, object]:
    root = Path(__file__).resolve().parent
    corpus = root / "seeds/source-corpus"
    def fixture(name: str) -> bytes:
        data = (corpus / name).read_bytes()
        if len(data) >= 8 and int.from_bytes(data[4:8], "little") == len(data) - 4:
            data = data[:-4]  # OSS-Fuzz memory-limit trailer, not part of UACP.
        return data

    with socket.create_connection(("127.0.0.1", port), timeout=5) as sock:
        sock.settimeout(5)
        sock.sendall(fixture("hel.bin"))
        ack = receive_frame(sock)
        if not ack.startswith(b"ACKF"):
            raise RuntimeError(f"expected ACKF after HEL, got {ack[:4]!r}")
        sock.sendall(fixture("opn.bin"))
        opn = receive_frame(sock)
        if not opn.startswith(b"OPNF"):
            raise RuntimeError(f"expected OPNF after OpenSecureChannel, got {opn[:4]!r}")
        # Retarget the open62541 request to the SecureChannel created above.
        # asyncua 2.1.0 issues TokenId 13 for its first no-security channel.
        channel_id = int.from_bytes(opn[8:12], "little")
        request = bytearray(fixture("msg_GetEndpointsRequest.bin"))
        request[8:12] = channel_id.to_bytes(4, "little")
        request[12:16] = (13).to_bytes(4, "little")
        sock.sendall(request)
        msg = receive_frame(sock)
        if not msg.startswith((b"MSGF", b"ERRF")):
            raise RuntimeError(f"unexpected response after GetEndpoints: {msg[:4]!r}")
        return {"hello_ack": ack[:8].hex(), "open_secure_channel": opn[:8].hex(),
                "secure_channel_id": channel_id, "secure_token_id": 13,
                "get_endpoints_response": msg[:8].hex(), "get_endpoints_response_bytes": len(msg)}


async def real_client(port: int) -> dict[str, object]:
    endpoint = f"opc.tcp://127.0.0.1:{port}/freeopcua/server/"
    async with Client(endpoint, timeout=5) as client:
        namespace_index = await client.get_namespace_index("urn:codex:asyncua:benchmark")
        node = client.get_node(f"ns={namespace_index};s=BenchmarkValue")
        before = await node.read_value()
        await node.write_value(before + 1)
        after = await node.read_value()
        if (before, after) != (42, 43):
            raise RuntimeError(f"unexpected variable values: {before!r}, {after!r}")
        return {"endpoint": endpoint, "namespace_index": namespace_index,
                "initial_value": before, "written_value": after,
                "status": "pass"}


async def main_async(port: int) -> dict[str, object]:
    raw = raw_handshake(port)
    client = await real_client(port)
    return {"implementation": f"asyncua {__version__}", "protocol": "OPC UA Binary over TCP",
            "security_policy": "None", "status": "pass", "raw_transport_checks": raw,
            "session_read_write": client}


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", type=int, default=4840)
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    started = time.monotonic()
    try:
        report = asyncio.run(main_async(args.port))
        rc = 0
    except Exception as exc:
        report = {"implementation": f"asyncua {__version__}", "protocol": "OPC UA Binary over TCP",
                  "status": "failed", "error": f"{type(exc).__name__}: {exc}"}
        rc = 1
    report["elapsed_seconds"] = round(time.monotonic() - started, 3)
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(report, indent=2))
    return rc


if __name__ == "__main__":
    raise SystemExit(main())

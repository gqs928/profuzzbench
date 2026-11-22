#!/usr/bin/env python3
"""Small, dependency-free client for Couchbase's classic binary KV protocol."""
from __future__ import annotations

import base64
import os
import socket
import struct
import sys
import urllib.error
import urllib.parse
import urllib.request

HOST = os.environ.get("COUCHBASE_HOST", "127.0.0.1")
PORT = int(os.environ.get("COUCHBASE_PORT", "11210"))
REST_PORT = int(os.environ.get("COUCHBASE_REST_PORT", "8091"))
USER = os.environ.get("COUCHBASE_USER", "Administrator").encode()
PASSWORD = os.environ.get("COUCHBASE_PASSWORD", "password").encode()
BUCKET = os.environ.get("COUCHBASE_BUCKET", "default").encode()
TIMEOUT = float(os.environ.get("COUCHBASE_TIMEOUT", "5"))
RESET_TIMEOUT = float(os.environ.get("COUCHBASE_RESET_TIMEOUT", "60"))


def packet(opcode: int, *, key: bytes = b"", extras: bytes = b"",
           value: bytes = b"", opaque: int = 1, cas: int = 0) -> bytes:
    body = extras + key + value
    if len(key) > 0xFFFF or len(body) > 0xFFFFFFFF or len(extras) > 0xFF:
        raise ValueError("binary request field exceeds 24-byte header limits")
    return struct.pack(
        ">BBHBBHIIQ", 0x80, opcode, len(key), len(extras), 0, 0,
        len(body), opaque, cas,
    ) + body


def read_exact(sock: socket.socket, size: int) -> bytes:
    chunks = bytearray()
    while len(chunks) < size:
        data = sock.recv(size - len(chunks))
        if not data:
            raise EOFError(f"connection closed after {len(chunks)} of {size} bytes")
        chunks.extend(data)
    return bytes(chunks)


def exchange(sock: socket.socket, request: bytes) -> tuple[int, int, bytes]:
    sock.sendall(request)
    header = read_exact(sock, 24)
    if header[0] != 0x81:
        raise ValueError(f"unexpected response magic 0x{header[0]:02x}")
    opcode = header[1]
    status = struct.unpack_from(">H", header, 6)[0]
    body_size = struct.unpack_from(">I", header, 8)[0]
    if body_size > 64 * 1024 * 1024:
        raise ValueError(f"response body too large: {body_size}")
    return opcode, status, read_exact(sock, body_size)


def connect(authenticate: bool = True) -> socket.socket:
    sock = socket.create_connection((HOST, PORT), timeout=TIMEOUT)
    sock.settimeout(TIMEOUT)
    if authenticate:
        sasl = packet(0x21, key=b"PLAIN", value=b"\0" + USER + b"\0" + PASSWORD)
        opcode, status, _ = exchange(sock, sasl)
        if opcode != 0x21 or status != 0:
            sock.close()
            raise RuntimeError(f"SASL PLAIN failed: opcode=0x{opcode:02x}, status=0x{status:04x}")
        select = packet(0x89, key=BUCKET)
        opcode, status, _ = exchange(sock, select)
        if opcode != 0x89 or status != 0:
            sock.close()
            raise RuntimeError(f"bucket select failed: opcode=0x{opcode:02x}, status=0x{status:04x}")
    return sock


def flush_bucket() -> None:
    bucket = urllib.parse.quote(BUCKET.decode("utf-8"), safe="")
    url = f"http://{HOST}:{REST_PORT}/pools/default/buckets/{bucket}/controller/doFlush"
    token = base64.b64encode(USER + b":" + PASSWORD).decode("ascii")
    request = urllib.request.Request(
        url, data=b"", method="POST", headers={"Authorization": f"Basic {token}"}
    )
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    try:
        with opener.open(request, timeout=RESET_TIMEOUT) as response:
            if response.status not in (200, 202):
                raise RuntimeError(f"REST bucket flush returned HTTP {response.status}")
    except urllib.error.HTTPError as exc:
        body = exc.read(4096)
        raise RuntimeError(f"REST bucket flush returned HTTP {exc.code}: {body!r}") from exc


def main() -> int:
    if sys.argv[1:] != ["--flush"]:
        print("usage: couchbase_client.py --flush", file=sys.stderr)
        return 2
    flush_bucket()
    print("PASS: authenticated Couchbase REST bucket flush")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

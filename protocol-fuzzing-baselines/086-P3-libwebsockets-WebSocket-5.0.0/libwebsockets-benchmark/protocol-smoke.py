#!/usr/bin/env python3
"""Verify actual HTTP Upgrade and the upstream dumb-increment WebSocket handler."""
import base64
import hashlib
import json
import pathlib
import socket
import sys
import time

HOST = "127.0.0.1"
PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 7681
KEY = "dGhlIHNhbXBsZSBub25jZQ=="
GUID = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"


def masked(payload: bytes) -> bytes:
    mask = b"\x43\x21\x19\x57"
    return bytes((0x81, 0x80 | len(payload))) + mask + bytes(
        b ^ mask[i % 4] for i, b in enumerate(payload)
    )


def complete_frames(data: bytes):
    frames = []
    offset = 0
    while len(data) - offset >= 2:
        first, second = data[offset], data[offset + 1]
        length = second & 0x7F
        header_size = 2
        if length == 126:
            if len(data) - offset < 4:
                break
            length = int.from_bytes(data[offset + 2 : offset + 4], "big")
            header_size = 4
        elif length == 127:
            if len(data) - offset < 10:
                break
            length = int.from_bytes(data[offset + 2 : offset + 10], "big")
            header_size = 10
        mask = b""
        if second & 0x80:
            if len(data) - offset < header_size + 4:
                break
            mask = data[offset + header_size : offset + header_size + 4]
            header_size += 4
        end = offset + header_size + length
        if len(data) < end:
            break
        payload = data[offset + header_size : end]
        if mask:
            payload = bytes(value ^ mask[i % 4] for i, value in enumerate(payload))
        frames.append((first & 0x0F, payload))
        offset = end
    return frames


def main() -> None:
    with socket.create_connection((HOST, PORT), timeout=5) as sock:
        sock.settimeout(5)
        request = (
            f"GET / HTTP/1.1\r\nHost: {HOST}:{PORT}\r\n"
            "Upgrade: websocket\r\nConnection: Upgrade\r\n"
            f"Sec-WebSocket-Key: {KEY}\r\nSec-WebSocket-Version: 13\r\n"
            "Sec-WebSocket-Protocol: dumb-increment-protocol\r\n\r\n"
        ).encode()
        sock.sendall(request)
        data = bytearray()
        deadline = time.monotonic() + 5
        while b"\r\n\r\n" not in data and time.monotonic() < deadline:
            data.extend(sock.recv(4096))
        headers = bytes(data).split(b"\r\n\r\n", 1)[0]
        expected = base64.b64encode(hashlib.sha1((KEY + GUID).encode()).digest()).decode()
        normalized = headers.lower()
        assert headers.startswith(b"HTTP/1.1 101"), headers.decode("latin1", "replace")
        assert b"upgrade: websocket" in normalized, headers.decode("latin1", "replace")
        assert expected.encode() in headers, headers.decode("latin1", "replace")
        sock.sendall(masked(b"closeme\n"))
        response = bytearray(data.split(b"\r\n\r\n", 1)[1] if b"\r\n\r\n" in data else b"")
        deadline = time.monotonic() + 5
        frames = complete_frames(response)
        while not any(opcode == 8 for opcode, _ in frames) and time.monotonic() < deadline:
            chunk = sock.recv(4096)
            if not chunk:
                break
            response.extend(chunk)
            frames = complete_frames(response)
        close_frames = [payload for opcode, payload in frames if opcode == 8]
        assert close_frames, f"no WebSocket Close frame: {response.hex()}"
        assert close_frames[0].startswith(b"\x03\xe9"), (
            f"expected 1001 Going Away, got {close_frames[0].hex()}"
        )
    out = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else None
    result = {
        "host": HOST,
        "port": PORT,
        "upgrade_status": "101",
        "subprotocol": "dumb-increment-protocol",
        "sec_websocket_accept_verified": True,
        "close_frame_code": 1001,
        "response_opcodes": [opcode for opcode, _ in frames],
        "result": "PASS",
    }
    if out:
        out.write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result, sort_keys=True))


if __name__ == "__main__":
    main()

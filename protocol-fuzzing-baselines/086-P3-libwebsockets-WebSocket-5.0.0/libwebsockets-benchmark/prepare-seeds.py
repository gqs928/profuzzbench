#!/usr/bin/env python3
"""Create reproducible RFC 6455 client streams for the pinned LWS server."""
from __future__ import annotations

import base64
import hashlib
import json
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parent
SEEDS = ROOT / "seeds"
KEY = "dGhlIHNhbXBsZSBub25jZQ=="  # RFC 6455 section 1.3
HANDSHAKE = (
    b"GET / HTTP/1.1\r\n"
    b"Host: 127.0.0.1:7681\r\n"
    b"Upgrade: websocket\r\n"
    b"Connection: Upgrade\r\n"
    b"Sec-WebSocket-Key: " + KEY.encode() + b"\r\n"
    b"Sec-WebSocket-Version: 13\r\n"
    b"Sec-WebSocket-Protocol: dumb-increment-protocol\r\n"
    b"\r\n"
)


def masked_frame(opcode: int, payload: bytes, *, fin: bool = True) -> bytes:
    """Encode a deterministic client-to-server masked frame per RFC 6455."""
    mask = b"\x12\x34\x56\x78"
    first = (0x80 if fin else 0) | opcode
    n = len(payload)
    if n < 126:
        header = struct.pack("!BB", first, 0x80 | n)
    elif n < 65536:
        header = struct.pack("!BBH", first, 0x80 | 126, n)
    else:
        header = struct.pack("!BBQ", first, 0x80 | 127, n)
    return header + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(payload))


def main() -> None:
    SEEDS.mkdir(exist_ok=True)
    cases: dict[str, tuple[bytes, str]] = {
        "text-reset-closeme": (masked_frame(1, b"reset\n") + masked_frame(1, b"closeme\n"), "valid masked text frames; exercises handler reset and graceful close"),
        "binary-closeme": (masked_frame(2, b"\x00\x7f\x80\xff") + masked_frame(1, b"closeme\n"), "valid masked binary then text callback"),
        "fragmented-text-closeme": (masked_frame(1, b"hello ", fin=False) + masked_frame(0, b"world") + masked_frame(1, b"closeme\n"), "valid fragmented text message and a separate close command"),
        "ping-closeme": (masked_frame(9, b"ping") + masked_frame(1, b"closeme\n"), "valid masked Ping control frame"),
        "pong-closeme": (masked_frame(10, b"pong") + masked_frame(1, b"closeme\n"), "valid masked Pong control frame"),
        "close-normal": (masked_frame(8, struct.pack("!H", 1000)), "valid Close control frame with normal closure code"),
        "rsv1-set": (b"\xc1\x80\x12\x34\x56\x78" + masked_frame(1, b"closeme\n"), "invalid RSV1 without negotiating an extension"),
        "reserved-opcode": (b"\x83\x80\x12\x34\x56\x78" + masked_frame(1, b"closeme\n"), "reserved data opcode"),
        "fragmented-ping": (masked_frame(9, b"x", fin=False), "invalid fragmented control frame"),
        "unmasked-client-frame": (b"\x81\x01x" + masked_frame(1, b"closeme\n"), "invalid unmasked client frame"),
        "truncated-extended-length": (b"\x82\xfe\x00", "truncated 16-bit extended payload length"),
    }
    manifest = {
        "target": "libwebsockets 5.0.0 test-server, dumb-increment-protocol",
        "construction_basis": [
            "RFC 6455 section 1.3 HTTP Upgrade handshake and sample key",
            "RFC 6455 client masking, opcode, fragmentation, control-frame, and extended-length rules",
            "Upstream LWS test-server's dumb-increment-protocol handler: reset\\n and closeme\\n commands",
        ],
        "generator": "prepare-seeds.py; fixed RFC test mask 12:34:56:78 for reproducibility",
        "seeds": [],
    }
    for name, (frames, note) in cases.items():
        data = HANDSHAKE + frames
        path = SEEDS / f"{name}.ws"
        path.write_bytes(data)
        manifest["seeds"].append({
            "file": path.name,
            "size": len(data),
            "sha256": hashlib.sha256(data).hexdigest(),
            "note": note,
        })
    (ROOT / "seeds-manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"generated {len(cases)} reproducible handshake-plus-frame streams")


if __name__ == "__main__":
    main()

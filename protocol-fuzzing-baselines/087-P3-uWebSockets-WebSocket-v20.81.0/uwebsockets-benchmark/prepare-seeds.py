#!/usr/bin/env python3
"""Generate deterministic frame payloads in upstream WebSocket.cpp input format."""
import hashlib
import json
import pathlib
import struct

ROOT = pathlib.Path(__file__).resolve().parent
SEEDS = ROOT / "seeds"


def masked(opcode: int, payload: bytes, fin: bool = True) -> bytes:
    key = b"\x11\x22\x33\x44"
    n = len(payload)
    first = (0x80 if fin else 0) | opcode
    if n < 126:
        header = struct.pack("!BB", first, 0x80 | n)
    elif n < 65536:
        header = struct.pack("!BBH", first, 0x80 | 126, n)
    else:
        header = struct.pack("!BBQ", first, 0x80 | 127, n)
    return header + key + bytes(b ^ key[i % 4] for i, b in enumerate(payload))


def encode_make_chunked(parser_bytes: bytes) -> tuple[bytes, list[int]]:
    """Encode parser bytes in upstream helpers.h's length-marker format."""
    pattern = (1, 2, 7, 3, 19, 5, 31)
    encoded = bytearray()
    lengths: list[int] = []
    offset = 0
    index = 0
    while offset < len(parser_bytes):
        length = min(pattern[index % len(pattern)], len(parser_bytes) - offset)
        if not 1 <= length <= 255:
            raise ValueError(f"makeChunked length out of range: {length}")
        encoded.append(length)
        encoded.extend(parser_bytes[offset : offset + length])
        lengths.append(length)
        offset += length
        index += 1
    return bytes(encoded), lengths


def main() -> None:
    SEEDS.mkdir(exist_ok=True)
    cases = {
        "masked-text": masked(1, b"hello WebSocket"),
        "masked-binary": masked(2, bytes(range(32))),
        "fragmented-text": masked(1, b"frag", False) + masked(0, b"ment"),
        "ping": masked(9, b"ping"),
        "pong": masked(10, b"pong"),
        "close-1000": masked(8, struct.pack("!H", 1000)),
        "extended-126": masked(2, bytes((i * 31) & 255 for i in range(126))),
        "reserved-rsv1": b"\xc1\x80\x11\x22\x33\x44",
        "reserved-opcode": b"\x83\x80\x11\x22\x33\x44",
        "unmasked-frame": b"\x81\x02ok",
        "truncated-mask": b"\x81\x84\x11\x22",
        "truncated-payload": b"\x82\x83\x11\x22\x33\x44\x7a",
    }
    upstream_name = "upstream-regression-03de74339212500483cafd447bd8f4fa6d9212ed"
    expected_names = {f"generated-{name}.ws" for name in cases} | {upstream_name}
    for existing in SEEDS.iterdir():
        if existing.is_file() and existing.name not in expected_names:
            existing.unlink()
    manifest = {
        "target": "uWebSockets v20.81.0 upstream fuzzing/WebSocket.cpp parser harness",
        "input_format": "Each one-byte chunk-length marker is consumed by upstream helpers.h::makeChunked; following bytes, excluding markers, are the exact parser input. Zero marker means consume the remaining input.",
        "construction_basis": [
            "RFC 6455 frame header, masking, opcodes, fragmentation, and extended payload length",
            "Upstream regression from seed-corpus commit 69f5fd36c102f0a7d527049983c0e2b2a822c23d",
            "Generated parser payloads are encoded with makeChunked length markers; the target is an in-process parser, not an HTTP handshake",
        ],
        "generator": "prepare-seeds.py, deterministic mask key 11:22:33:44",
        "seeds": [],
    }
    for name, data in cases.items():
        encoded, chunk_lengths = encode_make_chunked(data)
        path = SEEDS / f"generated-{name}.ws"
        path.write_bytes(encoded)
        manifest["seeds"].append({
            "file": path.name,
            "size": len(encoded),
            "sha256": hashlib.sha256(encoded).hexdigest(),
            "parser_payload_size": len(data),
            "parser_payload_sha256": hashlib.sha256(data).hexdigest(),
            "makeChunked_lengths": chunk_lengths,
            "note": name,
        })
    upstream = SEEDS / upstream_name
    data = upstream.read_bytes()
    manifest["seeds"].append({
        "file": upstream.name,
        "size": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "source": "https://raw.githubusercontent.com/uNetworking/seed-corpus/69f5fd36c102f0a7d527049983c0e2b2a822c23d/WebSocket/regressions/03de74339212500483cafd447bd8f4fa6d9212ed",
        "note": "unmodified upstream regression corpus input; it already uses helpers.h::makeChunked length-marker format",
    })
    (ROOT / "seeds-manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"generated {len(cases)} RFC 6455 parser payloads using upstream makeChunked encoding; retained one pinned upstream regression")


if __name__ == "__main__":
    main()

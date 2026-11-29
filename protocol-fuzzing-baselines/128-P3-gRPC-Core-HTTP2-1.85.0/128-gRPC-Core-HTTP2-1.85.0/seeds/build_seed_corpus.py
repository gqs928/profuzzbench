#!/usr/bin/env python3
"""Encode deterministic HPACK parser cases as gRPC Core fuzz-test protobufs."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path


def varint(n: int) -> bytes:
    out = bytearray()
    while n > 0x7F:
        out.append((n & 0x7F) | 0x80)
        n >>= 7
    out.append(n)
    return bytes(out)


def uint_field(number: int, value: int) -> bytes:
    return varint(number << 3) + varint(value)


def bytes_field(number: int, value: bytes) -> bytes:
    return varint((number << 3) | 2) + varint(len(value)) + value


def frame(parse_segments: list[bytes], *, end_headers: bool = True,
          end_stream: bool = False, priority: bool = False,
          max_metadata: int = 1024, absolute_max: int = 1024) -> bytes:
    result = bytearray()
    if end_headers:
        result += uint_field(1, 1)
    if end_stream:
        result += uint_field(2, 1)
    if priority:
        result += uint_field(3, 1)
    if max_metadata != 1024:
        result += uint_field(5, max_metadata)
    for segment in parse_segments:
        result += bytes_field(6, segment)
    if absolute_max != 1024:
        result += uint_field(7, absolute_max)
    return bytes(result)


def message(frames: list[bytes]) -> bytes:
    return b"".join(bytes_field(2, f) for f in frames)


def main() -> int:
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent / "corpus"
    out.mkdir(parents=True, exist_ok=True)
    for path in out.iterdir():
        if path.is_file():
            path.unlink()

    cases: list[tuple[str, bytes, str]] = [
        ("empty-message.pb", message([]), "empty protobuf Msg; parser sees no frames"),
        ("static-method-get.pb", message([frame([b"\x82"])]), "HPACK static index 2: :method GET"),
        ("static-pseudo-headers.pb", message([frame([b"\x82\x86\x84"])]), "static indices for method, scheme, and path"),
        ("literal-without-indexing.pb", message([frame([b"\x00\x01a\x01b"])]), "literal name/value without indexing"),
        ("literal-incremental-indexing.pb", message([frame([b"\x40\x01x\x01y"])]), "literal with incremental indexing"),
        ("literal-never-indexed.pb", message([frame([b"\x10\x01x\x01y"])]), "literal never-indexed representation"),
        ("literal-without-indexing-indexed-name.pb", message([frame([b"\x0f\x10\x01v"])]), "literal representation using an indexed name and extended integer"),
        ("dynamic-table-size-zero.pb", message([frame([b"\x20"])]), "dynamic table size update at block start"),
        ("indexed-zero-invalid.pb", message([frame([b"\x80"])]), "invalid HPACK indexed representation with index zero"),
        ("truncated-name-length.pb", message([frame([b"\x00\x7f"])]), "truncated literal name-length continuation"),
        ("truncated-value.pb", message([frame([b"\x00\x01a\x05b"])]), "declared literal value longer than available bytes"),
        ("huffman-flag-short.pb", message([frame([b"\x00\x81\x00\x81\x00"])]), "Huffman flags with truncated encoded strings"),
        ("indexed-late-slot.pb", message([frame([b"\xff\xff\xff\xff\x7f"])]), "large indexed integer and dynamic-table boundary"),
        ("split-static-byte.pb", message([frame([b"\x82", b"\x86", b"\x84"])]), "one HPACK block supplied in several parser segments"),
        ("split-literal-across-segments.pb", message([frame([b"\x00\x01", b"a\x01", b"b"])]), "literal name and value split across input segments"),
        ("headers-with-end-stream.pb", message([frame([b"\x82\x86\x84"], end_stream=True)]), "header block with END_STREAM boundary"),
        ("priority-header-block.pb", message([frame([b"\x82\x86\x84"], priority=True)]), "priority metadata on first header block"),
        ("no-end-headers.pb", message([frame([b"\x82"], end_headers=False)]), "header block without end-of-headers boundary"),
        ("metadata-limit-small.pb", message([frame([b"\x00\x01a\x01b"], max_metadata=1, absolute_max=1)]), "small relative and absolute metadata limits"),
        ("metadata-limit-inverted.pb", message([frame([b"\x82"], max_metadata=4096, absolute_max=64)]), "configured relative limit above absolute limit; target normalizes order"),
        ("stop-buffering-at-first-segment.pb", message([frame([b"\x82", b"\x86"], end_headers=False)]), "multi-segment buffering and frame continuation"),
        ("end-stream-and-end-headers.pb", message([frame([b"\x82\x86\x84"], end_stream=True)]), "both parser boundary flags enabled"),
    ]

    manifest = []
    for name, data, basis in cases:
        (out / name).write_bytes(data)
        manifest.append({
            "filename": name,
            "size": len(data),
            "sha256": hashlib.sha256(data).hexdigest(),
            "classification": "protobuf seed accepted for parser exercise",
            "construction_basis": basis,
            "synthetic": True,
            "encoding": "grpc-core hpack_parser_fuzzer.proto Msg wire format",
            "source": "RFC 7541 HPACK representations and gRPC Core 1.85.0 HPackParser branches",
        })
    manifest_path = out.parent / "SEED-MANIFEST.json"
    manifest_path.write_text(json.dumps({
        "protocol": "gRPC over HTTP/2",
        "implementation": "gRPC Core C/C++",
        "version": "1.85.0",
        "target": "test/core/transport/chttp2/hpack_parser_fuzzer.cc::HpackParserFuzzer",
        "source_basis": ["RFC 7541", "upstream HPackParser fuzz test proto and parser boundary flags"],
        "input_policy": "synthetic HPACK blocks; no captured traffic or credentials",
        "fixtures": manifest,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} protobuf seeds in {out}; manifest={manifest_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

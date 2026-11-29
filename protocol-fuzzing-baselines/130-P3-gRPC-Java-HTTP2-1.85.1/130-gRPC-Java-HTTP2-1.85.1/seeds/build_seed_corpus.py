#!/usr/bin/env python3
"""Build synthetic gRPC-Java metadata/trailer inputs for the 1.85.1 parsers."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path


def main() -> int:
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent / "corpus"
    out.mkdir(parents=True, exist_ok=True)
    for path in out.iterdir():
        if path.is_file():
            path.unlink()

    cases: list[tuple[str, bytes, str]] = []

    def add(name: str, key: bytes, value: bytes, basis: str) -> None:
        cases.append((name, key + b"\x00" + value, basis))

    for unit in (b"n", b"u", b"m", b"S", b"M", b"H"):
        add(f"grpc-timeout-valid-{unit.decode()}.bin", b"grpc-timeout", b"12345678" + unit,
            "PROTOCOL-HTTP2 timeout grammar: up to eight decimal digits and one unit")
    for value, label, basis in [
        (b"", "timeout-empty", "empty timeout is rejected"),
        (b"1", "timeout-no-unit", "missing timeout unit"),
        (b"123456789H", "timeout-nine-digits", "nine digits exceed the 8-digit value limit"),
        (b"-1S", "timeout-negative", "negative value is not decimal digits"),
        (b"1q", "timeout-unknown-unit", "unknown timeout suffix"),
        (b"99999999H", "timeout-large-hours", "maximum-width hours exercises nanosecond saturation"),
        (b"00000000n", "timeout-zero", "zero timeout boundary"),
        (b"+1S", "timeout-leading-plus", "explicit plus sign boundary"),
    ]:
        add(f"{label}.bin", b"grpc-timeout", value, basis)

    for value, label, basis in [
        (b"0", "status-ok", "canonical gRPC status code OK"),
        (b"1", "status-cancelled", "canonical gRPC status code CANCELLED"),
        (b"16", "status-unauthenticated", "canonical highest gRPC status code"),
        (b"17", "status-out-of-range", "unknown numeric gRPC status code maps through UNKNOWN"),
        (b"", "status-empty", "empty status code bytes"),
        (b"abc", "status-nonnumeric", "non-numeric status code bytes"),
        (b"-1", "status-negative", "negative status code text"),
    ]:
        add(f"{label}.bin", b"grpc-status", value, basis)

    for value, label, basis in [
        (b"plain text", "message-ascii", "plain gRPC status message"),
        (b"a%20b", "message-percent-space", "percent-encoded space"),
        (b"%E4%B8%AD", "message-percent-utf8", "percent-encoded UTF-8 bytes"),
        (b"%", "message-short-escape", "truncated percent escape"),
        (b"%GG", "message-invalid-escape", "invalid hexadecimal escape"),
        (b"%0A%25", "message-control-and-percent", "escaped control and percent bytes"),
    ]:
        add(f"{label}.bin", b"grpc-message", value, basis)

    add("binary-metadata-empty.bin", b"x-data-bin", b"", "empty binary metadata value")
    add("binary-metadata-bytes.bin", b"x-data-bin", bytes((0, 1, 127, 128, 255)),
        "raw binary metadata bytes including NUL and high-bit values")
    add("ascii-metadata.bin", b"x-trace-id", b"trace-123", "ordinary ASCII metadata")
    add("content-type.bin", b"content-type", b"application/grpc", "common gRPC request header")
    add("empty-name.bin", b"", b"value", "empty metadata key name")
    add("upper-case-name.bin", b"X-Trace-ID", b"value", "case normalization/validation boundary")
    add("invalid-name-space.bin", b"x bad", b"value", "space is outside legal metadata key syntax")
    add("pseudo-header-name.bin", b":path", b"/pkg.Service/Method", "HTTP/2 pseudo-header boundary; API key scope")

    manifest = []
    for name, data, basis in cases:
        (out / name).write_bytes(data)
        manifest.append({
            "filename": name,
            "size": len(data),
            "sha256": hashlib.sha256(data).hexdigest(),
            "classification": "ACCEPT or expected IllegalArgumentException",
            "construction_basis": basis,
            "synthetic": True,
            "source": "gRPC-Java 1.85.1 Metadata, Status marshallers, and GrpcUtil.TimeoutMarshaller",
        })
    manifest_path = out.parent / "SEED-MANIFEST.json"
    manifest_path.write_text(json.dumps({
        "protocol": "gRPC over HTTP/2 metadata/trailers",
        "implementation": "gRPC-Java",
        "version": "1.85.1",
        "target": "io.grpc.GrpcJavaMetadataFuzzer::parseOne",
        "source_basis": ["gRPC PROTOCOL-HTTP2 metadata/status/timeout fields", "gRPC-Java 1.85.1 source"],
        "input_policy": "synthetic key-NUL-value byte sequences; no captured traffic or credentials",
        "fixtures": manifest,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} fixtures in {out}; manifest={manifest_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

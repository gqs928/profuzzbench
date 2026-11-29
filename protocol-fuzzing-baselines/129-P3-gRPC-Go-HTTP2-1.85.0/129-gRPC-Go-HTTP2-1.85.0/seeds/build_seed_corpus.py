#!/usr/bin/env python3
"""Create Go-native fuzz corpus entries for gRPC-Go 1.85.0 metadata paths."""
from __future__ import annotations

import hashlib
import json
import sys
from pathlib import Path


def go_quote(data: bytes) -> str:
    out = ['"']
    for b in data:
        if b == 0x22:
            out.append('\\"')
        elif b == 0x5C:
            out.append('\\\\')
        elif b == 0x0A:
            out.append('\\n')
        elif b == 0x0D:
            out.append('\\r')
        elif b == 0x09:
            out.append('\\t')
        elif 0x20 <= b <= 0x7E:
            out.append(chr(b))
        else:
            out.append(f"\\x{b:02x}")
    out.append('"')
    return "".join(out)


def main() -> int:
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parent / "corpus"
    out.mkdir(parents=True, exist_ok=True)
    for path in out.iterdir():
        if path.is_file():
            path.unlink()

    cases: list[tuple[str, bytes, str]] = []

    def add(name: str, key: bytes, value: bytes, basis: str) -> None:
        cases.append((name, key + b"\x00" + value, basis))

    cases.extend([
        ("empty-input", b"", "empty fuzzer input; exercises the harness default-key path"),
        ("timeout-no-nul", b"1S", "no separator; harness defaults to grpc-timeout and passes all bytes as its value"),
    ])

    for unit in (b"n", b"u", b"m", b"S", b"M", b"H"):
        add(f"timeout-valid-{unit.decode()}", b"grpc-timeout", b"12345678" + unit,
            "gRPC timeout grammar: 1-8 decimal digits followed by a recognized unit")
    for name, value, basis in [
        ("timeout-empty", b"", "empty timeout"),
        ("timeout-short", b"1", "timeout without unit"),
        ("timeout-long", b"123456789H", "more than eight digits"),
        ("timeout-negative", b"-1S", "negative timeout value"),
        ("timeout-overflow", b"99999999H", "maximum-width hour value"),
        ("timeout-unknown-unit", b"1q", "unrecognized time unit"),
        ("timeout-plus", b"+1S", "leading plus sign"),
        ("timeout-leading-zero", b"00000001n", "leading zeros"),
    ]:
        add(name, b"grpc-timeout", value, basis)

    for name, value, basis in [
        ("metadata-bin-padded", b"AQIDBA==", "padded base64 binary metadata"),
        ("metadata-bin-unpadded", b"AQIDBA", "unpadded base64 binary metadata"),
        ("metadata-bin-empty", b"", "empty binary metadata"),
        ("metadata-bin-invalid", b"@@@", "invalid base64 alphabet"),
        ("metadata-bin-bad-padding", b"A=AA", "invalid base64 padding"),
        ("metadata-bin-comma-values", b"AQ==,Ag==", "comma-joined binary metadata values"),
    ]:
        add(name, b"x-data-bin", value, basis)

    for name, value, basis in [
        ("message-plain", b"hello", "plain gRPC message text"),
        ("message-space", b"a%20b", "percent-encoded space"),
        ("message-percent", b"%25", "percent-encoded percent"),
        ("message-short-escape", b"%", "truncated percent escape"),
        ("message-invalid-hex", b"%GG", "non-hexadecimal escape"),
        ("message-utf8", b"%E4%B8%AD", "percent-encoded UTF-8"),
    ]:
        add(name, b"grpc-message", value, basis)

    for name, key, value, basis in [
        ("ascii-header", b"x-request-id", b"request-123", "ordinary ASCII metadata"),
        ("empty-header-value", b"x-request-id", b"", "zero-length metadata value"),
    ]:
        add(name, key, value, basis)

    manifest = []
    encoded_hashes = []
    for name, data, basis in cases:
        # Go's native fuzz corpus format preserves the original arbitrary bytes.
        encoded = "go test fuzz v1\n[]byte(" + go_quote(data) + ")\n"
        (out / name).write_text(encoded, encoding="ascii")
        encoded_hash = hashlib.sha256(encoded.encode("ascii")).hexdigest()
        encoded_hashes.append(f"{encoded_hash}  {out.name}/{name}")
        raw = data
        manifest.append({
            "filename": name,
            "size": len(raw),
            "sha256": hashlib.sha256(raw).hexdigest(),
            "go_corpus_file_sha256": encoded_hash,
            "construction_basis": basis,
            "synthetic": True,
            "go_fuzz_corpus_encoding": "go test fuzz v1; []byte literal",
            "source": "RFC 7540/9113 metadata conventions plus gRPC-Go 1.85.0 http_util.go parsers",
        })
    manifest_path = out.parent / "SEED-MANIFEST.json"
    manifest_path.write_text(json.dumps({
        "protocol": "gRPC over HTTP/2 metadata/trailers",
        "implementation": "gRPC-Go",
        "version": "1.85.0",
        "target": "internal/transport/http_util.go::decodeMetadataHeader, decodeTimeout, decodeGrpcMessage",
        "source_basis": ["RFC 7540", "gRPC PROTOCOL-HTTP2 metadata and timeout grammar", "gRPC-Go 1.85.0 parser source"],
        "input_policy": "synthetic key-NUL-value byte strings plus empty/no-separator harness-boundary probes; no captures, credentials, or server state",
        "fixtures": manifest,
    }, indent=2) + "\n", encoding="utf-8")
    (out.parent / "SHA256SUMS").write_text("\n".join(encoded_hashes) + "\n", encoding="ascii")
    print(f"generated {len(cases)} Go fuzz corpus fixtures in {out}; manifest={manifest_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

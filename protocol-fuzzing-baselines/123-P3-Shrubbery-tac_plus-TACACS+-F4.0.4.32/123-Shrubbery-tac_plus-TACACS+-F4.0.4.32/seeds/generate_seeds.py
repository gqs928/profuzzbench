#!/usr/bin/env python3
"""Build deterministic synthetic TACACS+ packet fixtures for F4.0.4.32."""

from __future__ import annotations

import hashlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CORPUS = ROOT / "corpus"
KEY = b"fuzz-secret"


def md5_stream(session_id: bytes, version: int, seq: int, size: int) -> bytes:
    blocks: list[bytes] = []
    previous = b""
    while sum(map(len, blocks)) < size:
        previous = hashlib.md5(
            session_id + KEY + bytes((version, seq)) + previous
        ).digest()
        blocks.append(previous)
    return b"".join(blocks)[:size]


def encrypt(session_id: bytes, version: int, seq: int, body: bytes) -> bytes:
    stream = md5_stream(session_id, version, seq, len(body))
    return bytes(a ^ b for a, b in zip(body, stream))


def frame(
    kind: int,
    body: bytes,
    *,
    version: int = 0xC0,
    seq: int = 1,
    flags: int = 0,
    session_id: int = 0x01020304,
    declared_length: int | None = None,
) -> bytes:
    sid = struct.pack("!I", session_id)
    length = len(body) if declared_length is None else declared_length
    header = bytes((version, kind, seq, flags)) + sid + struct.pack("!I", length)
    return header + encrypt(sid, version, seq, body)


def authen_start(user: bytes, port: bytes, remote: bytes, data: bytes = b"", *, typ: int = 1) -> bytes:
    fixed = bytes((1, 1, typ, 1, len(user), len(port), len(remote), len(data)))
    return fixed + user + port + remote + data


def author_request(user: bytes, port: bytes, remote: bytes, args: list[bytes]) -> bytes:
    fixed = bytes((1, 1, 1, 1, len(user), len(port), len(remote), len(args)))
    return fixed + bytes(len(x) for x in args) + user + port + remote + b"".join(args)


def accounting_request(user: bytes, port: bytes, remote: bytes, args: list[bytes], *, flags: int = 0x02) -> bytes:
    fixed = bytes((flags, 1, 1, 1, 1, len(user), len(port), len(remote), len(args)))
    return fixed + bytes(len(x) for x in args) + user + port + remote + b"".join(args)


def main() -> None:
    CORPUS.mkdir(parents=True, exist_ok=True)
    for path in CORPUS.iterdir():
        if path.is_file():
            path.unlink()

    seeds: list[tuple[str, str, bytes, str]] = [
        ("authen-login-ascii.tac", "FRAME_ACCEPTED", frame(1, authen_start(b"alice", b"tty1", b"192.0.2.9")), "RFC 8907 AUTHEN START shape; source struct authen_start; encrypted with deterministic shared secret"),
        ("authen-login-pap-v1.tac", "FRAME_ACCEPTED", frame(1, authen_start(b"bob", b"tty2", b"192.0.2.10", b"pw", typ=2), version=0xC1), "RFC 8907 PAP login/version-one header with source-layout AUTHEN START body"),
        ("authen-login-chap-v1.tac", "FRAME_ACCEPTED", frame(1, authen_start(b"carol", b"tty3", b"192.0.2.11", bytes(range(17)), typ=3), version=0xC1), "CHAP-like data field and minor version one; body shape follows released source"),
        ("author-shell-request.tac", "FRAME_ACCEPTED", frame(2, author_request(b"alice", b"tty1", b"192.0.2.9", [b"service=shell", b"cmd=show"])), "RFC 8907 AUTHOR request shape and source arg-length-vector layout"),
        ("author-empty-args.tac", "FRAME_ACCEPTED", frame(2, author_request(b"", b"", b"", [])), "Zero-length identity fields and zero arguments"),
        ("accounting-start.tac", "FRAME_ACCEPTED", frame(3, accounting_request(b"alice", b"tty1", b"192.0.2.9", [b"service=shell"])), "RFC 8907 accounting request shape; START flag and source arg-length layout"),
        ("accounting-watchdog.tac", "FRAME_ACCEPTED", frame(3, accounting_request(b"bob", b"tty2", b"192.0.2.10", [b"task_id=42"], flags=0x08)), "WATCHDOG accounting flag with one argument"),
        ("authen-empty-body.tac", "FRAME_ACCEPTED", frame(1, b""), "Header-only AUTHEN frame with exact zero body length"),
        ("author-empty-body.tac", "FRAME_ACCEPTED", frame(2, b""), "Header-only AUTHOR frame with exact zero body length"),
        ("accounting-empty-body.tac", "FRAME_ACCEPTED", frame(3, b""), "Header-only ACCT frame with exact zero body length"),
        ("unknown-type.tac", "FRAME_ACCEPTED", frame(0x7F, b"opaque payload"), "Generic header reader accepts unknown type; dispatch is outside this target seam"),
        ("minor-version-one-author.tac", "FRAME_ACCEPTED", frame(2, author_request(b"u", b"p", b"r", []), version=0xC1), "Header reader checks the major version; higher-layer type/version policy is out of scope"),
        ("flags-boundary.tac", "FRAME_ACCEPTED", frame(1, authen_start(b"u", b"p", b"r"), flags=0xFC), "All remaining header flag bits set; source read_packet stores peer flags"),
        ("encrypted-empty-data.tac", "FRAME_ACCEPTED", frame(1, authen_start(b"d", b"p", b"r", b"\x00\xff\x80")), "Encrypted body spans a partial final MD5 block"),
        ("large-payload.tac", "FRAME_ACCEPTED", frame(1, bytes((i * 17 + 3) & 0xFF for i in range(4096))), "Large declared payload within the source 65,536-byte packet cap"),
        ("wrong-sequence-two.tac", "SEQUENCE_REJECTED", frame(1, b"data", seq=2), "First packet in a new session must have sequence number one"),
        ("wrong-sequence-zero.tac", "SEQUENCE_REJECTED", frame(2, b"data", seq=0), "Sequence-number lower boundary"),
        ("bad-major-version.tac", "FRAME_REJECTED", frame(1, b"data", version=0x00), "Major-version field violates TAC_PLUS_MAJOR_VER_MASK check"),
        ("truncated-header.tac", "FRAME_REJECTED", b"\xc0\x01\x01\x00\x01\x02\x03", "Header shorter than TACACS+ 12-byte fixed header"),
        ("declared-body-truncated.tac", "FRAME_REJECTED", frame(1, b"abc", declared_length=8), "Declared body length exceeds available stream bytes"),
        ("oversized-declared-length.tac", "FRAME_REJECTED", bytes((0xC0, 1, 1, 0)) + bytes.fromhex("01020304") + struct.pack("!I", 65525), "Source cap rejects a declared data length greater than 65,524 bytes"),
    ]
    if len(seeds) != 21:
        raise SystemExit(f"unexpected seed count: {len(seeds)}")

    rows = ["filename\tcategory\tbytes\tsha256\tconstruction_basis"]
    for name, category, data, basis in seeds:
        (CORPUS / name).write_bytes(data)
        rows.append(f"{name}\t{category}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}\t{basis}")
    (ROOT / "SEED-MANIFEST.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")
    print(f"generated={len(seeds)}")


if __name__ == "__main__":
    main()

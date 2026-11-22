#!/usr/bin/env python3
"""Create deterministic TACACS+ packets for FreeRADIUS' decode test point."""

from __future__ import annotations

import hashlib
import json
import struct
import sys
from pathlib import Path

SECRET = b"testing123"  # fixed, non-production benchmark key


def tacacs_xor(body: bytes, session_id: int, version: int, seq: int) -> bytes:
    sid = struct.pack(">I", session_id)
    previous = b""
    out = bytearray()
    while len(out) < len(body):
        previous = hashlib.md5(sid + SECRET + bytes((version, seq)) + previous).digest()
        start = len(out)
        out.extend(body[start + i] ^ previous[i] for i in range(min(len(previous), len(body) - start)))
    return bytes(out)


def packet(kind: int, seq: int, body: bytes, *, sid: int, minor: int = 0,
           encrypted: bool = True, flags: int | None = None, declared: int | None = None) -> bytes:
    version = 0xC0 | minor
    if encrypted:
        body = tacacs_xor(body, sid, version, seq)
        flag_byte = 0 if flags is None else flags
    else:
        flag_byte = 1 if flags is None else flags
    length = len(body) if declared is None else declared
    return bytes((version, kind, seq, flag_byte)) + struct.pack(">II", sid, length) + body


def auth_start(user: bytes = b"alice", port: bytes = b"ttyS0", remote: bytes = b"192.0.2.7",
               data: bytes = b"s3cr3t", auth_type: int = 2, service: int = 1) -> bytes:
    body = bytes((1, 1, auth_type, service, len(user), len(port), len(remote), len(data)))
    return body + user + port + remote + data


def auth_continue(user_msg: bytes = b"otp", data: bytes = b"123456", flags: int = 0) -> bytes:
    return struct.pack(">HHB", len(user_msg), len(data), flags) + user_msg + data


def author_request(args: tuple[bytes, ...] = (b"service=shell", b"cmd=show")) -> bytes:
    user, port, remote = b"alice", b"ttyS0", b"192.0.2.7"
    head = bytes((6, 1, 2, 1, len(user), len(port), len(remote), len(args)))
    return head + bytes(map(len, args)) + user + port + remote + b"".join(args)


def acct_request(flag: int, args: tuple[bytes, ...] = (b"task_id=17", b"service=shell")) -> bytes:
    user, port, remote = b"alice", b"ttyS0", b"192.0.2.7"
    head = bytes((flag, 6, 1, 2, 1, len(user), len(port), len(remote), len(args)))
    return head + bytes(map(len, args)) + user + port + remote + b"".join(args)


def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: prepare_seeds.py CORPUS_DIR MANIFEST.json")
    corpus = Path(sys.argv[1])
    manifest_path = Path(sys.argv[2])
    corpus.mkdir(parents=True, exist_ok=True)
    for old in corpus.iterdir():
        if old.is_file():
            old.unlink()

    samples: list[tuple[str, str, bytes, str]] = []

    def add(name: str, group: str, data: bytes, basis: str) -> None:
        samples.append((name, group, data, basis))

    sid = 0x12200001
    add("auth-start-pap-encrypted", "valid-authentication-start",
        packet(1, 1, auth_start(), sid=sid),
        "RFC 8907 4.1 field layout; fixed benchmark key; TACACS+ MD5 body mask")
    add("auth-start-ascii-clear", "valid-authentication-start",
        packet(1, 1, auth_start(data=b"", auth_type=1), sid=sid + 1, encrypted=False),
        "RFC 8907 4.1; explicit unencrypted test flag; zero-length optional data")
    add("auth-start-chap-encrypted", "valid-authentication-start",
        packet(1, 1, auth_start(data=bytes(range(25)), auth_type=3), sid=sid + 2),
        "RFC 8907 4.1; synthetic ID, 8-byte challenge, and 16-byte CHAP response")
    add("auth-continue-encrypted", "valid-authentication-continue",
        packet(1, 3, auth_continue(), sid=sid + 3),
        "RFC 8907 4.3 length fields, continue flags, and synthetic OTP exchange")
    add("auth-continue-abort-clear", "valid-authentication-continue",
        packet(1, 3, auth_continue(b"", b"", 1), sid=sid + 4, encrypted=False),
        "RFC 8907 4.3; zero-length aborted continuation")
    add("auth-reply-pass-clear", "valid-authentication-reply",
        packet(1, 2, bytes((1, 0)) + struct.pack(">HH", 2, 0) + b"OK", sid=sid + 5, encrypted=False),
        "RFC 8907 4.2 response layout with a short server message")
    add("author-request-encrypted", "valid-authorization-request",
        packet(2, 1, author_request(), sid=sid + 6),
        "RFC 8907 5.1 argument-count/length arrays and synthetic service/cmd arguments")
    add("author-request-empty-args-clear", "valid-authorization-request",
        packet(2, 1, author_request(()), sid=sid + 7, encrypted=False),
        "RFC 8907 5.1; no argument values")
    add("acct-start-encrypted", "valid-accounting-request",
        packet(3, 1, acct_request(2), sid=sid + 8),
        "RFC 8907 6.1 accounting start with synthetic task and service arguments")
    add("acct-watchdog-clear", "valid-accounting-request",
        packet(3, 1, acct_request(8, (b"task_id=17",)), sid=sid + 9, encrypted=False),
        "RFC 8907 6.1 watchdog update with one argument")
    add("acct-stop-encrypted", "valid-accounting-request",
        packet(3, 1, acct_request(4, ()), sid=sid + 10),
        "RFC 8907 6.1 accounting stop without arguments")
    add("acct-reply-success-clear", "valid-accounting-reply",
        packet(3, 2, struct.pack(">HHB", 2, 0, 1) + b"OK", sid=sid + 11, encrypted=False),
        "RFC 8907 6.2 response layout with a short server message")

    add("short-header-0", "malformed-header", b"", "header truncation boundary")
    add("short-header-5", "malformed-header", b"\xc0\x01\x01\x00\x00", "header truncation boundary")
    add("short-header-11", "malformed-header", b"\xc0\x01\x01\x00\x00\x00\x00\x01\x00\x00\x00", "header truncation boundary")
    add("invalid-version", "malformed-header", b"\xc2\x01\x01\x01\x00\x00\x00\x01\x00\x00\x00\x00", "RFC 8907 supported version boundary")
    add("invalid-type", "malformed-header", b"\xc0\xff\x01\x01\x00\x00\x00\x01\x00\x00\x00\x00", "RFC 8907 packet type boundary")
    add("oversize-declared-length", "malformed-header", b"\xc0\x01\x01\x01\x00\x00\x00\x01\x01\x00\x00\x00", "implementation rejects nonzero upper 16 bits of body length")
    add("declared-length-too-large", "malformed-header",
        packet(1, 1, b"\0" * 8, sid=sid + 20, encrypted=False, declared=128),
        "header body length exceeds the supplied packet")
    add("declared-length-too-small", "malformed-header",
        packet(1, 1, b"\0" * 9, sid=sid + 21, encrypted=False, declared=8),
        "extra bytes beyond the declared body length")
    add("auth-start-user-overflow", "malformed-body-lengths",
        packet(1, 1, bytes((1, 1, 2, 1, 255, 0, 0, 0)) + b"x", sid=sid + 22),
        "RFC 8907 4.1 user_len exceeds remaining body")
    add("auth-start-underflow", "malformed-body-lengths",
        packet(1, 1, bytes((1, 1, 2, 1, 0, 0, 0, 0)) + b"x", sid=sid + 23),
        "RFC 8907 4.1 undeclared trailing body byte")
    add("auth-continue-user-overflow", "malformed-body-lengths",
        packet(1, 3, struct.pack(">HHB", 255, 0, 0), sid=sid + 24),
        "RFC 8907 4.3 user_msg_len exceeds body")
    add("author-argument-count-overflow", "malformed-body-lengths",
        packet(2, 1, bytes((6, 1, 2, 1, 0, 0, 0, 4)), sid=sid + 25),
        "RFC 8907 5.1 arg_cnt exceeds available arg_len array")
    add("author-argument-length-overflow", "malformed-body-lengths",
        packet(2, 1, bytes((6, 1, 2, 1, 0, 0, 0, 1, 255)), sid=sid + 26),
        "RFC 8907 5.1 arg_len exceeds remaining data")
    add("acct-argument-count-overflow", "malformed-body-lengths",
        packet(3, 1, bytes((2, 6, 1, 2, 1, 0, 0, 0, 3)), sid=sid + 27),
        "RFC 8907 6.1 arg_cnt exceeds available arg_len array")

    records = []
    for name, group, data, basis in samples:
        path = corpus / f"{name}.bin"
        path.write_bytes(data)
        records.append({"name": path.name, "classification": group, "length": len(data),
                        "sha256": hashlib.sha256(data).hexdigest(), "construction_basis": basis})
    manifest_path.parent.mkdir(parents=True, exist_ok=True)
    manifest_path.write_text(json.dumps({"protocol": "TACACS+",
        "target": "FreeRADIUS TACACS+ decoder test point",
        "test_secret": "testing123 (synthetic benchmark-only value)", "records": records},
        ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"generated={len(records)} seeds")


if __name__ == "__main__":
    main()

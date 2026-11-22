#!/usr/bin/env python3
"""Generate synthetic TACACS+ packet-body validator fixtures from RFC/source layouts."""

from __future__ import annotations

import hashlib
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CORPUS = ROOT / "corpus"
MALFORMED = ROOT / "malformed-boundaries"
SESSION_ID = 0xF1234567
VERSION_DEFAULT = 0xC0
FLAG_UNENCRYPTED = 0x01


def frame(packet_type: int, sequence: int, body: bytes, name: str, basis: str, *, directory: Path = CORPUS) -> tuple[str, str, int, str, str]:
    if len(body) > 65535:
        raise ValueError(f"TACACS+ body exceeds 65,535 bytes: {name}")
    header = struct.pack("!BBBBII", VERSION_DEFAULT, packet_type, sequence, FLAG_UNENCRYPTED,
                         SESSION_ID, len(body))
    packet = header + body
    target = directory / name
    target.write_bytes(packet)
    return (str(target.relative_to(ROOT)), name, len(packet), hashlib.sha256(packet).hexdigest(), basis)


def authen_start(user: bytes = b"alice", port: bytes = b"tty0", remote: bytes = b"192.0.2.1",
                 data: bytes = b"", *, user_len: int | None = None) -> bytes:
    lens = (len(user) if user_len is None else user_len, len(port), len(remote), len(data))
    return struct.pack("!BBBBBBBB", 1, 1, 1, 1, *lens) + user + port + remote + data


def authen_cont(message: bytes = b"", data: bytes = b"", *, message_len: int | None = None) -> bytes:
    declared = len(message) if message_len is None else message_len
    return struct.pack("!HHB", declared, len(data), 0) + message + data


def author(user: bytes = b"alice", port: bytes = b"tty0", remote: bytes = b"192.0.2.1",
           args: tuple[bytes, ...] = (), *, user_len: int | None = None, arg_count: int | None = None,
           lengths: tuple[int, ...] | None = None) -> bytes:
    count = len(args) if arg_count is None else arg_count
    lens = tuple(map(len, args)) if lengths is None else lengths
    fixed = struct.pack("!BBBBBBBB", 6, 1, 1, 1,
                        len(user) if user_len is None else user_len, len(port), len(remote), count)
    return fixed + bytes(lens) + user + port + remote + b"".join(args)


def accounting(flags: int = 2, user: bytes = b"alice", port: bytes = b"tty0", remote: bytes = b"192.0.2.1",
               args: tuple[bytes, ...] = (), *, user_len: int | None = None, arg_count: int | None = None,
               lengths: tuple[int, ...] | None = None) -> bytes:
    count = len(args) if arg_count is None else arg_count
    lens = tuple(map(len, args)) if lengths is None else lengths
    fixed = struct.pack("!BBBBBBBBB", flags, 6, 1, 1, 1,
                        len(user) if user_len is None else user_len, len(port), len(remote), count)
    return fixed + bytes(lens) + user + port + remote + b"".join(args)


def main() -> None:
    CORPUS.mkdir(parents=True, exist_ok=True)
    MALFORMED.mkdir(parents=True, exist_ok=True)
    for directory in (CORPUS, MALFORMED):
        for path in directory.iterdir():
            if path.is_file():
                path.unlink()

    rows: list[tuple[str, str, int, str, str]] = []
    corpus_cases = [
        ("authen-start-ascii.tac", 1, 1, authen_start(), "BODY_ACCEPTED", "RFC 8907 AUTHEN START and source authen_start length fields"),
        ("authen-start-pap.tac", 1, 1, authen_start(data=b"pap-payload"), "BODY_ACCEPTED", "PAP-style payload; source struct authen_start"),
        ("authen-start-chap.tac", 1, 1, authen_start(data=b"challenge-response"), "BODY_ACCEPTED", "CHAP-style payload; source struct authen_start"),
        ("authen-start-four-max-fields.tac", 1, 1, authen_start(b"u" * 255, b"p" * 255, b"r" * 255, b"d" * 255), "BODY_ACCEPTED", "Four one-byte length fields at 255-byte boundaries"),
        ("authen-start-user-length-too-large.tac", 1, 1, authen_start(b"", b"", b"", b"", user_len=1), "BODY_REJECTED", "Fixed fields present; declared user length exceeds body"),
        ("authen-start-user-length-too-small.tac", 1, 1, authen_start(user=b"alice", port=b"", remote=b"", data=b"", user_len=1), "BODY_REJECTED", "Fixed fields present; declared user length does not cover body"),
        ("authen-continue-empty.tac", 1, 2, authen_cont(), "BODY_ACCEPTED", "RFC 8907 AUTHEN CONT fixed fields with empty message/data"),
        ("authen-continue-message-data.tac", 1, 2, authen_cont(b"continue?", b"challenge"), "BODY_ACCEPTED", "Source authen_cont message/data length vectors"),
        ("authen-continue-message-length-too-large.tac", 1, 2, authen_cont(b"x", b"", message_len=2), "BODY_REJECTED", "Fixed fields present; declared continuation message length exceeds body"),
        ("author-shell-two-args.tac", 2, 1, author(args=(b"service=shell", b"cmd=show version")), "BODY_ACCEPTED", "RFC 8907 AUTHOR request with source argument-length vector"),
        ("author-no-args.tac", 2, 1, author(user=b"", port=b"", remote=b"", args=()), "BODY_ACCEPTED", "Zero-length identity fields and zero arguments"),
        ("author-zero-length-args.tac", 2, 1, author(user=b"", port=b"", remote=b"", args=(b"", b"", b"")), "BODY_ACCEPTED", "Three present zero-length argument entries"),
        ("author-user-length-too-large.tac", 2, 1, author(user=b"", port=b"", remote=b"", args=(), user_len=5), "BODY_REJECTED", "Fixed fields present; declared user length exceeds body"),
        ("author-truncated-arg-vector.tac", 2, 1, struct.pack("!BBBBBBBB", 6, 1, 1, 1, 0, 0, 0, 2) + b"\x00", "BODY_REJECTED", "Argument count exceeds the available length vector"),
        ("author-arg-content-length-too-large.tac", 2, 1, author(user=b"", port=b"", remote=b"", args=(b"x",), lengths=(8,)), "BODY_REJECTED", "Complete length vector but argument content length exceeds body"),
        ("acct-start-shell-two-args.tac", 3, 1, accounting(args=(b"service=shell", b"cmd=show version")), "BODY_ACCEPTED", "RFC 8907 ACCT START with source argument-length vector"),
        ("acct-stop.tac", 3, 1, accounting(flags=4, args=(b"task_id=1",)), "BODY_ACCEPTED", "ACCT STOP flag and one well-formed argument"),
        ("acct-watchdog.tac", 3, 1, accounting(flags=8, args=(b"task_id=1", b"elapsed_time=30")), "BODY_ACCEPTED", "ACCT WATCHDOG flag and two arguments"),
        ("acct-no-args.tac", 3, 1, accounting(user=b"", port=b"", remote=b"", args=()), "BODY_ACCEPTED", "Zero-length identity fields and zero arguments"),
        ("acct-user-length-too-large.tac", 3, 1, accounting(user=b"", port=b"", remote=b"", args=(), user_len=5), "BODY_REJECTED", "Fixed fields present; declared user length exceeds body"),
        ("acct-truncated-arg-vector.tac", 3, 1, struct.pack("!BBBBBBBBB", 2, 6, 1, 1, 1, 0, 0, 0, 2) + b"\x00", "BODY_REJECTED", "Argument count exceeds the available length vector"),
        ("acct-arg-content-length-too-large.tac", 3, 1, accounting(user=b"", port=b"", remote=b"", args=(b"x",), lengths=(8,)), "BODY_REJECTED", "Complete length vector but argument content length exceeds body"),
    ]
    for name, packet_type, sequence, body, expected, basis in corpus_cases:
        rows.append(frame(packet_type, sequence, body, name, basis))

    # These tiny payloads expose the real tac_read() precondition gap when its
    # body-length validators are called before verifying each fixed body size.
    # Keep them separate from the clean replay corpus so a discovered sanitizer
    # artifact does not make the final corpus replay fail by construction.
    malformed = [
        ("authen-empty-body.tac", 1, 1, b"", "AUTHEN_START validator dereferences an 8-byte fixed structure with zero payload"),
        ("authen-one-byte-body.tac", 1, 1, b"\x01", "AUTHEN_START validator receives less than its 8-byte fixed structure"),
        ("author-empty-body.tac", 2, 1, b"", "AUTHOR validator dereferences an 8-byte fixed structure with zero payload"),
        ("acct-empty-body.tac", 3, 1, b"", "ACCT validator dereferences a 9-byte fixed structure with zero payload"),
    ]
    for name, packet_type, sequence, body, basis in malformed:
        rows.append(frame(packet_type, sequence, body, name, basis, directory=MALFORMED))

    manifest = ROOT / "SEED-MANIFEST.tsv"
    with manifest.open("w", encoding="utf-8", newline="") as f:
        f.write("directory\tfilename\texpected\tbytes\tsha256\tconstruction_basis\n")
        for row, case in zip(rows[:len(corpus_cases)], corpus_cases):
            f.write(f"corpus\t{row[1]}\t{case[4]}\t{row[2]}\t{row[3]}\t{row[4]}\n")
        for row, case in zip(rows[len(corpus_cases):], malformed):
            f.write(f"malformed-boundaries\t{row[1]}\tSANITIZER_TRIAGE\t{row[2]}\t{row[3]}\t{row[4]}\n")

    print(f"generated {len(corpus_cases)} replay-corpus seeds and {len(malformed)} separate malformed-boundary probes")


if __name__ == "__main__":
    main()

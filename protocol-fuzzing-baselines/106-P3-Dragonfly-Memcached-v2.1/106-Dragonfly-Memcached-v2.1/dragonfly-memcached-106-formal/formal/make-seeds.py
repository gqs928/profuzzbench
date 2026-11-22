#!/usr/bin/env python3
"""Generate and validate a small deterministic Dragonfly Memcached corpus."""
from __future__ import annotations

import hashlib
from pathlib import Path


ROOT = Path(__file__).resolve().parent
SEEDS = ROOT / "seeds"
STORAGE = {b"set", b"add", b"replace", b"append", b"prepend", b"cas"}


def store(command: str, key: str, value: bytes, flags: int = 0, exptime: int = 0) -> bytes:
    return f"{command} {key} {flags} {exptime} {len(value)}\r\n".encode() + value + b"\r\n"


def validate(data: bytes, *, allow_truncated: bool = False) -> None:
    offset = 0
    while offset < len(data):
        end = data.find(b"\r\n", offset)
        if end < 0:
            if allow_truncated:
                return
            raise ValueError("request line has no CRLF")
        line = data[offset:end]
        words = line.split()
        if not words:
            raise ValueError("empty command line")
        verb = words[0].lower()
        offset = end + 2
        if verb in STORAGE:
            size_index = 4
            if len(words) <= size_index:
                raise ValueError(f"{verb.decode()} storage header has no byte count")
            size = int(words[size_index])
            body_end = offset + size
            if body_end + 2 > len(data) or data[body_end:body_end + 2] != b"\r\n":
                if allow_truncated:
                    return
                raise ValueError(f"{verb.decode()} body length does not match its header")
            offset = body_end + 2


def main() -> int:
    SEEDS.mkdir(parents=True, exist_ok=True)
    corpus = {
        "01-version.raw": b"version\r\n",
        "02-get-missing.raw": b"get missing:key\r\n",
        "03-set-get.raw": store("set", "alpha", b"value") + b"get alpha\r\n",
        "04-add-replace.raw": (
            store("add", "replace:key", b"first")
            + store("add", "replace:key", b"ignored")
            + store("replace", "replace:key", b"second")
            + b"get replace:key\r\n"
        ),
        "05-append-prepend.raw": (
            store("set", "join:key", b"middle")
            + store("append", "join:key", b"-end")
            + store("prepend", "join:key", b"start-")
            + b"get join:key\r\n"
        ),
        "06-incr-decr.raw": (
            store("set", "counter", b"10")
            + b"incr counter 5\r\ndecr counter 3\r\nget counter\r\n"
        ),
        "07-delete-gets.raw": (
            store("set", "delete:key", b"gone")
            + b"gets delete:key\r\ndelete delete:key\r\nget delete:key\r\n"
        ),
        "08-touch-gat.raw": (
            store("set", "ttl:key", b"ttl")
            + b"touch ttl:key 60\r\ngat 60 ttl:key\r\n"
        ),
        "09-stats-version.raw": b"stats\r\nversion\r\n",
        "10-invalid-commands.raw": b"unknown command\r\nget\r\nset bad 0 0 nope\r\nvalue\r\n",
        "11-truncated-value.raw": b"set truncated 0 0 8\r\nabc",
    }
    for name, data in corpus.items():
        if name != "10-invalid-commands.raw":
            validate(data, allow_truncated=name == "11-truncated-value.raw")
        (SEEDS / name).write_bytes(data)
    lines = [f"{hashlib.sha256((SEEDS / name).read_bytes()).hexdigest()}  {name}" for name in sorted(corpus)]
    (SEEDS / "SHA256SUMS").write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"wrote {len(corpus)} validated Dragonfly Memcached ASCII seeds")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

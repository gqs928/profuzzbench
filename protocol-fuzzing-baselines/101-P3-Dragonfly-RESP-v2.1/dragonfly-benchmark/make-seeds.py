#!/usr/bin/env python3
"""Generate deterministic RESP2/RESP3 test inputs for Dragonfly."""
from __future__ import annotations

import hashlib
from pathlib import Path


ROOT = Path(__file__).resolve().parent
OUT = ROOT / "seeds"


def command(*args: bytes) -> bytes:
    return b"*" + str(len(args)).encode() + b"\r\n" + b"".join(
        b"$" + str(len(arg)).encode() + b"\r\n" + arg + b"\r\n"
        for arg in args
    )


def main() -> None:
    samples = {
        "01-ping-resp2.raw": command(b"PING"),
        "02-inline-ping.raw": b"PING\r\n",
        "03-echo.raw": command(b"ECHO", b"baseline"),
        "04-hello-resp2-ping.raw": command(b"HELLO", b"2") + command(b"PING"),
        "05-hello-resp3-ping.raw": command(b"HELLO", b"3") + command(b"PING"),
        "06-set-get.raw": command(b"SET", b"seed:key", b"value") + command(b"GET", b"seed:key"),
        "07-incr.raw": command(b"SET", b"seed:counter", b"41") + command(b"INCR", b"seed:counter"),
        "08-hash.raw": command(b"HSET", b"seed:hash", b"field", b"value") + command(b"HGETALL", b"seed:hash"),
        "09-list.raw": command(b"LPUSH", b"seed:list", b"one", b"two") + command(b"LRANGE", b"seed:list", b"0", b"-1"),
        "10-set.raw": command(b"SADD", b"seed:set", b"one", b"two") + command(b"SMEMBERS", b"seed:set"),
        "11-zset.raw": command(b"ZADD", b"seed:zset", b"1", b"one", b"2", b"two") + command(b"ZRANGE", b"seed:zset", b"0", b"-1", b"WITHSCORES"),
        "12-transaction.raw": command(b"MULTI") + command(b"SET", b"seed:tx", b"x") + command(b"INCR", b"seed:tx-counter") + command(b"EXEC"),
        "13-client-name.raw": command(b"CLIENT", b"SETNAME", b"fuzz-seed") + command(b"CLIENT", b"GETNAME"),
        "14-select-db.raw": command(b"SELECT", b"0") + command(b"DBSIZE"),
        "15-short-bulk.raw": b"*2\r\n$3\r\nGET\r\n$8\r\nx\r\n",
        "16-truncated-array.raw": b"*3\r\n$4\r\nMGET\r\n$3\r\na\r\n",
        "17-invalid-prefix.raw": b"\xff\x00\x01\r\n",
    }
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob("*.raw"):
        old.unlink()
    for name, data in samples.items():
        (OUT / name).write_bytes(data)
    lines = [f"{hashlib.sha256(data).hexdigest()}  {name}" for name, data in sorted(samples.items())]
    (OUT / "SHA256SUMS").write_text("\n".join(lines) + "\n", encoding="ascii")
    (OUT / "README.md").write_text(
        "# Dragonfly RESP seeds\n\n"
        "Generated deterministically by `../make-seeds.py`; each file is one testcase fed to the upstream AFL++ adapter. "
        "The corpus covers valid RESP2/RESP3 and command sequences plus malformed/truncated framing. "
        "These are generated inputs, not packet captures. Verify with `sha256sum -c SHA256SUMS`.\n",
        encoding="utf-8",
    )
    print(f"generated {len(samples)} seeds under {OUT}")


if __name__ == "__main__":
    main()

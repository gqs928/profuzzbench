#!/usr/bin/env python3
"""Create deterministic generated Redis RESP2/RESP3 inputs."""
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
        "01-ping.raw": command(b"PING"),
        "02-hello-resp2.raw": command(b"HELLO", b"2") + command(b"PING"),
        "03-hello-resp3.raw": command(b"HELLO", b"3") + command(b"PING"),
        "04-echo.raw": command(b"ECHO", b"baseline"),
        "05-set-get.raw": command(b"SET", b"seed:key", b"value") + command(b"GET", b"seed:key"),
        "06-incr.raw": command(b"SET", b"seed:n", b"1") + command(b"INCR", b"seed:n"),
        "07-hash.raw": command(b"HSET", b"seed:h", b"f", b"v") + command(b"HGETALL", b"seed:h"),
        "08-list.raw": command(b"LPUSH", b"seed:l", b"a", b"b") + command(b"LRANGE", b"seed:l", b"0", b"-1"),
        "09-set.raw": command(b"SADD", b"seed:s", b"a", b"b") + command(b"SMEMBERS", b"seed:s"),
        "10-zset.raw": command(b"ZADD", b"seed:z", b"1", b"a", b"2", b"b") + command(b"ZRANGE", b"seed:z", b"0", b"-1", b"WITHSCORES"),
        "11-transaction.raw": command(b"MULTI") + command(b"SET", b"seed:tx", b"v") + command(b"INCR", b"seed:tx-n") + command(b"EXEC"),
        "12-client.raw": command(b"CLIENT", b"SETNAME", b"seed") + command(b"CLIENT", b"GETNAME"),
        "13-select-db.raw": command(b"SELECT", b"0") + command(b"DBSIZE"),
        "14-inline-ping.raw": b"PING\r\n",
        "15-short-bulk.raw": b"*2\r\n$3\r\nGET\r\n$8\r\nx\r\n",
        "16-truncated-array.raw": b"*3\r\n$4\r\nMGET\r\n$3\r\na\r\n",
        "17-invalid-prefix.raw": b"\xff\x00\x01\r\n",
    }
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob("*.raw"):
        old.unlink()
    for name, data in samples.items():
        (OUT / name).write_bytes(data)
    (OUT / "SHA256SUMS").write_text(
        "\n".join(f"{hashlib.sha256(data).hexdigest()}  {name}" for name, data in sorted(samples.items())) + "\n",
        encoding="ascii",
    )
    (OUT / "README.md").write_text(
        "# Redis RESP seeds\n\n"
        "Generated deterministically by `make-seeds.py`; one file is one AFLNet initial testcase. "
        "Well-formed inputs contain RESP commands; malformed/truncated frames are deliberate. "
        "These are generated inputs, not packet captures. Verify with `sha256sum -c SHA256SUMS`.\n",
        encoding="utf-8",
    )
    print(f"generated {len(samples)} Valkey-compatible RESP inputs under {OUT}")


if __name__ == "__main__":
    main()

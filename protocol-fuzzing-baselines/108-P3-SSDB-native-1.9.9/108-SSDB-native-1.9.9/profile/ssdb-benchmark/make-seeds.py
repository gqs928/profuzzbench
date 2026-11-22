#!/usr/bin/env python3
"""Build deterministic SSDB protocol request streams from block lengths."""
from __future__ import annotations
import hashlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SEEDS = ROOT / 'seeds'

def block(value: bytes) -> bytes:
    return str(len(value)).encode('ascii') + b'\n' + value + b'\n'

def packet(*fields: bytes) -> bytes:
    return b''.join(block(value) for value in fields) + b'\n'

def main() -> int:
    SEEDS.mkdir(parents=True, exist_ok=True)
    corpus = {
        '01-version.raw': packet(b'version'),
        '02-info.raw': packet(b'info'),
        '03-set.raw': packet(b'set', b'key', b'value'),
        '04-get.raw': packet(b'get', b'key'),
        '05-del.raw': packet(b'del', b'key'),
        '06-incr.raw': packet(b'incr', b'counter', b'1'),
        '07-hash.raw': packet(b'hset', b'h', b'f', b'v') + packet(b'hget', b'h', b'f'),
        '08-zset.raw': packet(b'zset', b'z', b'member', b'1') + packet(b'zget', b'z', b'member'),
        '09-queue.raw': packet(b'qpush', b'q', b'item') + packet(b'qpop', b'q'),
        '10-binary-newline-value.raw': packet(b'set', b'binary', b'a\nb'),
        '11-invalid-length.raw': b'3\nset\n1\nk\n999999999\nshort\n\n',
        '12-truncated-block.raw': b'3\nset\n1\nk\n8\nabc',
    }
    for name, data in corpus.items():
        (SEEDS / name).write_bytes(data)
    (SEEDS / 'SHA256SUMS').write_text(''.join(
        f"{hashlib.sha256((SEEDS / name).read_bytes()).hexdigest()}  {name}\n"
        for name in sorted(corpus)), encoding='ascii')
    print(f'wrote {len(corpus)} deterministic SSDB seeds')
    return 0

if __name__ == '__main__':
    raise SystemExit(main())

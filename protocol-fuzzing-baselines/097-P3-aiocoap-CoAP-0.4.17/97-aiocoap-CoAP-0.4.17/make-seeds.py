#!/usr/bin/env python3
"""Generate small standards-based CoAP datagram parser seeds."""
from __future__ import annotations

import hashlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent / "seeds"


def encode_option(delta: int, value: bytes) -> bytes:
    length = len(value)

    def nibble(n: int) -> tuple[int, bytes]:
        if n < 13:
            return n, b""
        if n < 269:
            return 13, bytes([n - 13])
        if n < 65805:
            return 14, (n - 269).to_bytes(2, "big")
        raise ValueError(f"CoAP option component too large: {n}")

    dn, de = nibble(delta)
    ln, le = nibble(length)
    return bytes([(dn << 4) | ln]) + de + le + value


def options(items: list[tuple[int, bytes]]) -> bytes:
    out = bytearray()
    previous = 0
    for number, value in sorted(items):
        if number < previous:
            raise ValueError("options must be ordered")
        out.extend(encode_option(number - previous, value))
        previous = number
    return bytes(out)


def msg(mtype: int, code: int, mid: int, token: bytes = b"", opts: list[tuple[int, bytes]] | None = None, payload: bytes = b"") -> bytes:
    if len(token) > 8:
        raise ValueError("CoAP datagram tokens are at most eight bytes")
    body = options(opts or [])
    if payload:
        body += b"\xff" + payload
    header = bytes([(1 << 6) | (mtype << 4) | len(token), code]) + mid.to_bytes(2, "big")
    return header + token + body


def main() -> None:
    ROOT.mkdir(parents=True, exist_ok=True)
    seeds = {
        "01-empty-get.raw": msg(0, 1, 0x1001),
        "02-uri-path.raw": msg(0, 1, 0x1002, b"T1", [(11, b"sensors"), (11, b"temperature")]),
        "03-host-port-query.raw": msg(0, 2, 0x1003, b"q", [(3, b"node-1"), (7, (5683).to_bytes(2, "big")), (11, b"actuator"), (15, b"mode=on")]),
        "04-observe.raw": msg(0, 1, 0x1004, b"O", [(6, b""), (11, b"time")]),
        "05-content-format-payload.raw": msg(2, 69, 0x2001, b"R", [(4, b"etag"), (12, b"2")], b'{"temperature":21}'),
        "06-blockwise-put.raw": msg(0, 3, 0x1005, b"BLK1", [(11, b"firmware"), (27, b"\x0e")], b"block-data-0001"),
        "07-extended-option-length.raw": msg(0, 1, 0x1006, opts=[(11, b"r"), (15, b"q" * 32), (17, b"\x32")]),
        "08-token-boundary-response.raw": msg(2, 68, 0x2002, b"12345678", [(4, b"12345678"), (8, b"status"), (12, b"\x28")], b"ready"),
    }
    for name, data in seeds.items():
        (ROOT / name).write_bytes(data)
    rows = []
    for path in sorted(ROOT.glob("*.raw")):
        rows.append(f"{hashlib.sha256(path.read_bytes()).hexdigest()}  {path.name}")
    (ROOT / "SHA256SUMS").write_text("\n".join(rows) + "\n", encoding="ascii")
    (ROOT / "README.md").write_text(
        """# aiocoap CoAP parser seeds\n\n"
        "Eight compact UDP/datagram messages built with a small RFC 7252 option encoder. The set covers empty request framing, tokens, repeated Uri-Path, Uri-Host/Uri-Port/Uri-Query, Observe, ETag, Content-Format and payload, Block1, extended option length and a token at the eight-byte datagram boundary. These are parser inputs, not captured traffic.\n\n"
        "Regenerate with `python3 make-seeds.py`; verify using `sha256sum -c SHA256SUMS`. CoAP-over-TCP/TLS framing is outside this target because the selected upstream entry point is `Message.decode`, which consumes a datagram message.\n""",
        encoding="utf-8",
    )


if __name__ == "__main__":
    main()

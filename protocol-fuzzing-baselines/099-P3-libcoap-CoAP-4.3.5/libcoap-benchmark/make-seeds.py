#!/usr/bin/env python3
"""Generate standards-based CoAP datagram seeds for libcoap."""
from __future__ import annotations

import hashlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent / "seeds"


def part(value: int) -> tuple[int, bytes]:
    if value < 13:
        return value, b""
    if value < 269:
        return 13, bytes([value - 13])
    if value < 65805:
        return 14, (value - 269).to_bytes(2, "big")
    raise ValueError(value)


def packet(kind: int, code: int, mid: int, token: bytes = b"", options: list[tuple[int, bytes]] | None = None, payload: bytes = b"") -> bytes:
    if len(token) > 8:
        raise ValueError("CoAP UDP tokens are at most eight bytes")
    body = bytearray()
    previous = 0
    for number, value in sorted(options or []):
        dn, de = part(number - previous)
        ln, le = part(len(value))
        body.append((dn << 4) | ln)
        body.extend(de)
        body.extend(le)
        body.extend(value)
        previous = number
    if payload:
        body.extend(b"\xff" + payload)
    return bytes([(1 << 6) | (kind << 4) | len(token), code]) + mid.to_bytes(2, "big") + token + bytes(body)


def main() -> None:
    ROOT.mkdir(parents=True, exist_ok=True)
    corpus = {
        "01-empty-get.raw": packet(0, 1, 0x4101),
        "02-token-uri-path.raw": packet(0, 1, 0x4102, b"cf", [(11, b"room"), (11, b"temperature")]),
        "03-post-host-query.raw": packet(0, 2, 0x4103, b"q", [(3, b"sensor-1"), (7, b"\x16\x33"), (11, b"state"), (15, b"brief=1")]),
        "04-observe.raw": packet(0, 1, 0x4104, b"o", [(6, b""), (11, b"clock")]),
        "05-block1.raw": packet(0, 3, 0x4105, b"b1", [(11, b"image"), (27, b"\x0e")], b"chunk-0001"),
        "06-response-content.raw": packet(2, 69, 0x4201, b"ok", [(4, b"tag"), (12, b"2")], b'{"ok":true}'),
        "07-extended-length.raw": packet(0, 1, 0x4106, options=[(11, b"a"), (15, b"x" * 32), (17, b"\x32")]),
        "08-eight-byte-token.raw": packet(2, 68, 0x4202, b"12345678", [(4, b"etag"), (8, b"result"), (12, b"\x28")], b"done"),
    }
    for name, data in corpus.items():
        (ROOT / name).write_bytes(data)
    checksums = [f"{hashlib.sha256(path.read_bytes()).hexdigest()}  {path.name}" for path in sorted(ROOT.glob("*.raw"))]
    (ROOT / "SHA256SUMS").write_text("\n".join(checksums) + "\n", encoding="ascii")
    (ROOT / "README.md").write_text(
        "# libcoap CoAP parser seeds\n\n"
        "Eight compact CoAP UDP messages built from RFC 7252 header and option rules, with Observe (RFC 7641) and Block1 (RFC 7959) options, shared with the Californium comparison profile. They cover empty requests, tokens, path/host/port/query options, payloads, extended option lengths, and an eight-byte token. These are generated parser inputs, not captured traffic.\n\n"
        "Regenerate with `python3 make-seeds.py`; verify with `sha256sum -c SHA256SUMS`. The target is libcoap's UDP PDU parser, so CoAP-over-TCP/TLS is outside this profile.\n",
        encoding="utf-8",
    )


if __name__ == "__main__":
    main()

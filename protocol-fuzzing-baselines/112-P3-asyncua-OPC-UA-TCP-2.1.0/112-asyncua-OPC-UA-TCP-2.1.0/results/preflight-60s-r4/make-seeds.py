#!/usr/bin/env python3
"""Build deterministic OPC UA/TCP streams from locked upstream corpus fixtures."""
from __future__ import annotations

import hashlib
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SOURCE = Path(os.environ.get("OPCUA_SOURCE_CORPUS", ROOT / "seeds/source-corpus"))
OUT = Path(os.environ.get("OPCUA_SEEDS_DIR", ROOT / "seeds/generated"))

# asyncua 2.1.0 initializes its channel counter to 5, issues channel 6 on the
# first OpenSecureChannel, and uses token ID 13 for an issued token. The
# upstream open62541 fixtures use channel/token 1 instead.
ASYNCUA_CHANNEL_ID = 6
ASYNCUA_TOKEN_ID = 13


def validate_frames(stream: bytes) -> None:
    offset = 0
    while offset < len(stream):
        if len(stream) - offset < 8:
            raise ValueError(f"short UACP header at {offset}")
        frame_size = int.from_bytes(stream[offset + 4 : offset + 8], "little")
        if frame_size < 8 or offset + frame_size > len(stream):
            raise ValueError(f"invalid UACP frame length {frame_size} at {offset}")
        offset += frame_size
    if offset != len(stream):
        raise ValueError("trailing bytes after last UACP frame")


def network_bytes(path: Path) -> bytes:
    """Strip only the 4-byte OSS-Fuzz memory-limit trailer, not protocol bytes."""
    data = path.read_bytes()
    if len(data) < 8:
        raise ValueError(f"short upstream fixture: {path.name}")
    declared = int.from_bytes(data[4:8], "little")
    if declared == len(data) - 4:
        data = data[:-4]
    validate_frames(data)
    return data


def asyncua_secure_message(data: bytes) -> bytes:
    """Retarget a MSG/CLO fixture to asyncua's deterministic first channel."""
    if len(data) < 16 or data[:4] not in (b"MSGF", b"CLOF"):
        raise ValueError("expected a complete MSG or CLO secure-channel frame")
    patched = bytearray(data)
    patched[8:12] = ASYNCUA_CHANNEL_ID.to_bytes(4, "little")
    patched[12:16] = ASYNCUA_TOKEN_ID.to_bytes(4, "little")
    return bytes(patched)


def main() -> int:
    OUT.mkdir(parents=True, exist_ok=True)
    hello = network_bytes(SOURCE / "hel.bin")
    opn = network_bytes(SOURCE / "opn.bin")
    close = asyncua_secure_message(network_bytes(SOURCE / "clo.bin"))
    if not hello.startswith(b"HELF") or not opn.startswith(b"OPNF"):
        raise ValueError("locked HEL/OPN fixtures do not have expected OPC UA/TCP headers")
    validate_frames(hello)
    validate_frames(opn)
    seeds: dict[str, tuple[bytes, str, str]] = {
        "01-hello.raw": (hello, "valid_live_seed", "hel.bin"),
        "02-hello-opn.raw": (hello + opn, "valid_live_seed", "hel.bin+opn.bin"),
        "03-close-channel.raw": (
            hello + opn + close,
            "stateful_fixture",
            f"hel.bin+opn.bin+clo.bin; asyncua ChannelId={ASYNCUA_CHANNEL_ID} TokenId={ASYNCUA_TOKEN_ID}",
        ),
    }
    for src in sorted(SOURCE.glob("msg_*Request.bin")):
        body = asyncua_secure_message(network_bytes(src))
        if not body.startswith(b"MSGF"):
            raise ValueError(f"{src.name} is not an OPC UA SecureMessage request")
        target = "04-" + src.name.removeprefix("msg_").removesuffix(".bin").lower().replace("request", "request") + ".raw"
        seeds[target] = (
            hello + opn + body,
            "stateful_fixture",
            f"hel.bin+opn.bin+{src.name}; asyncua ChannelId={ASYNCUA_CHANNEL_ID} TokenId={ASYNCUA_TOKEN_ID}",
        )

    malformed = {
        "99-hello-length-too-small.raw": (hello[:4] + (7).to_bytes(4, "little") + hello[8:], "parser_fixture", "HEL frame declared shorter than header"),
        "99-truncated-opn.raw": (hello + opn[:-3], "parser_fixture", "truncated OPN frame after valid HEL"),
        "99-unknown-message-type.raw": (hello + b"XYZF" + (8).to_bytes(4, "little"), "parser_fixture", "unknown UACP message type after valid HEL"),
    }
    seeds.update(malformed)

    manifest: list[str] = ["name\tclass\tbasis\tbytes\tsha256"]
    for name, (data, category, basis) in sorted(seeds.items()):
        (OUT / name).write_bytes(data)
        manifest.append(f"{name}\t{category}\t{basis}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}")
    (OUT / "SEED-INDEX.tsv").write_text("\n".join(manifest) + "\n", encoding="utf-8")
    names = sorted(name for name in seeds)
    (OUT / "SHA256SUMS").write_text("".join(
        f"{hashlib.sha256((OUT / name).read_bytes()).hexdigest()}  {name}\n" for name in names
    ), encoding="ascii")
    print(
        f"generated {len(seeds)} OPC UA/TCP streams: "
        f"{sum(c == 'valid_live_seed' for _, c, _ in seeds.values())} standalone/handshake seeds, "
        f"{sum(basis.startswith('hel.bin+opn.bin+msg_') for _, _, basis in seeds.values())} HEL+OPN+service requests, "
        "1 CloseSecureChannel fixture, "
        f"{len(malformed)} parser fixtures"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

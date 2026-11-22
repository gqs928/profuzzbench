#!/usr/bin/env python3
"""Generate reproducible WebSocket frames with the pinned websockets serializer."""
import hashlib
import json
import pathlib
import secrets
import struct
import argparse

from websockets.frames import CLOSE, CONT, PING, PONG, TEXT, BINARY, Frame

ROOT = pathlib.Path(__file__).resolve().parent
SEEDS = ROOT / "seeds"
MASK = b"\xa1\xb2\xc3\xd4"
secrets.token_bytes = lambda length: MASK[:length]


def serialize(frame: Frame) -> bytes:
    return frame.serialize(mask=True)


def verify(report=None) -> None:
    manifest = json.loads((ROOT / "seeds-manifest.json").read_text())
    entries = manifest.get("seeds", [])
    expected = {item["file"]: item for item in entries}
    actual = {p.name for p in SEEDS.iterdir() if p.is_file()}
    if actual != set(expected):
        raise SystemExit(
            f"seed set mismatch: manifest={len(expected)} files, directory={len(actual)} files; "
            f"unexpected={sorted(actual - set(expected))}, missing={sorted(set(expected) - actual)}"
        )
    rows = []
    for name in sorted(expected):
        data = (SEEDS / name).read_bytes()
        item = expected[name]
        digest = hashlib.sha256(data).hexdigest()
        if len(data) != item["size"] or digest != item["sha256"]:
            raise SystemExit(f"seed hash/size mismatch: {name}")
        rows.append((name, len(data), digest))
    if report:
        report.write_text("file\tsize\tsha256\n" + "".join(f"{n}\t{s}\t{h}\n" for n, s, h in rows))
    print(f"verified {len(rows)} exact manifest seeds")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--verify", action="store_true", help="verify exact seed set and hashes without regenerating")
    parser.add_argument("--report", type=pathlib.Path, help="write verified seed inventory TSV")
    args = parser.parse_args()
    if args.verify:
        verify(args.report)
        return
    SEEDS.mkdir(exist_ok=True)
    cases = {
        "empty-binary": serialize(Frame(BINARY, b"")),
        "text": serialize(Frame(TEXT, b"hello websockets")),
        "binary": serialize(Frame(BINARY, bytes(range(64)))),
        "fragmented-text": serialize(Frame(TEXT, b"part one", fin=False)) + serialize(Frame(CONT, b"part two")),
        "ping": serialize(Frame(PING, b"ping")),
        "pong": serialize(Frame(PONG, b"pong")),
        "close-normal": serialize(Frame(CLOSE, struct.pack("!H", 1000))),
        "extended-126": serialize(Frame(BINARY, bytes((i * 7) & 255 for i in range(126)))),
        "extended-65536": serialize(Frame(BINARY, b"z" * 65536)),
        "reserved-rsv1": b"\xc1\x80\xa1\xb2\xc3\xd4",
        "reserved-opcode": b"\x83\x80\xa1\xb2\xc3\xd4",
        "unmasked-client-frame": b"\x81\x01x",
        "truncated-extended": b"\x82\xfe\x00",
        "truncated-mask": b"\x81\x84\xa1\xb2",
    }
    manifest = {
        "target": "websockets 17.4 websockets.frames.Frame.parse(mask=True)",
        "construction_basis": [
            "valid frames are serialized by the exact pinned target Frame.serialize(mask=True)",
            "secrets.token_bytes is fixed to a1:b2:c3:d4 to make output byte-reproducible",
            "malformed cases target RFC 6455 reserved bits/opcodes, masking, and truncated lengths",
        ],
        "generator": "prepare-seeds.py under the profile's websockets==17.4 virtualenv",
        "seeds": [],
    }
    for name, data in cases.items():
        path = SEEDS / f"{name}.ws"
        path.write_bytes(data)
        manifest["seeds"].append({"file": path.name, "size": len(data), "sha256": hashlib.sha256(data).hexdigest(), "note": name})
    (ROOT / "seeds-manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"generated {len(cases)} deterministic frame streams via websockets 17.4 serializer")
    verify(args.report)


if __name__ == "__main__":
    main()

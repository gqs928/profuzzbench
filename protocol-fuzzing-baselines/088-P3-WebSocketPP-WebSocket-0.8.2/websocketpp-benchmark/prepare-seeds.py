#!/usr/bin/env python3
"""Generate reproducible HTTP Upgrade + RFC 6455 input streams."""
import hashlib
import json
import pathlib
import struct
import argparse

ROOT = pathlib.Path(__file__).resolve().parent
SEEDS = ROOT / "seeds"
KEY = "dGhlIHNhbXBsZSBub25jZQ=="


def handshake(method=b"GET", version=b"HTTP/1.1", fields=None):
    if fields is None:
        fields = [
            b"Host: example.com",
            b"Connection: Upgrade",
            b"Upgrade: websocket",
            b"Sec-WebSocket-Version: 13",
            b"Sec-WebSocket-Key: " + KEY.encode(),
        ]
    return method + b" / " + version + b"\r\n" + b"\r\n".join(fields) + b"\r\n\r\n"


def client_frame(opcode, payload=b"", fin=True):
    mask = b"\x12\x34\x56\x78"
    first = (0x80 if fin else 0) | opcode
    n = len(payload)
    if n < 126:
        head = bytes((first, 0x80 | n))
    elif n <= 65535:
        head = bytes((first, 0x80 | 126)) + struct.pack("!H", n)
    else:
        head = bytes((first, 0x80 | 127)) + struct.pack("!Q", n)
    return head + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(payload))


def verify(report=None):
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


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--verify", action="store_true", help="verify exact seed set and hashes without regenerating")
    parser.add_argument("--report", type=pathlib.Path, help="write verified seed inventory TSV")
    args = parser.parse_args()
    if args.verify:
        verify(args.report)
        return
    SEEDS.mkdir(exist_ok=True)
    valid = handshake()
    cases = {
        "valid-text": valid + client_frame(1, b"hello"),
        "valid-binary": valid + client_frame(2, bytes(range(16))),
        "valid-fragmented": valid + client_frame(1, b"hello ", False) + client_frame(0, b"world"),
        "valid-ping": valid + client_frame(9, b"ping"),
        "valid-close": valid + client_frame(8, struct.pack("!H", 1000)),
        "extended-length": valid + client_frame(2, b"A" * 126),
        "invalid-method": handshake(b"POST"),
        "invalid-http-version": handshake(version=b"HTTP/1.0"),
        "missing-key": handshake(fields=[b"Host: example.com", b"Connection: Upgrade", b"Upgrade: websocket", b"Sec-WebSocket-Version: 13"]),
        "reserved-opcode": valid + b"\x83\x80\x12\x34\x56\x78",
        "unmasked-client-frame": valid + b"\x81\x01x",
        "truncated-extended-length": valid + b"\x82\xfe\x00",
    }
    manifest = {
        "target": "WebSocket++ 0.8.2 hybi13 server processor and HTTP request parser",
        "construction_basis": [
            "upstream test/processors/hybi13.cpp handshake and incremental consume fixtures",
            "RFC 6455 sample Sec-WebSocket-Key, client masking, opcodes, fragmentation, and length boundaries",
            "each valid seed starts with a complete HTTP Upgrade request; raw frames follow the header delimiter",
        ],
        "generator": "prepare-seeds.py, deterministic mask key 12:34:56:78",
        "seeds": [],
    }
    for name, data in cases.items():
        path = SEEDS / f"{name}.ws"
        path.write_bytes(data)
        manifest["seeds"].append({"file": path.name, "size": len(data), "sha256": hashlib.sha256(data).hexdigest(), "note": name})
    (ROOT / "seeds-manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"generated {len(cases)} handshake-plus-frame seeds")
    verify(args.report)


if __name__ == "__main__": main()

#!/usr/bin/env python3
"""Generate small AMQP 1.0 wire transcripts for Qpid Proton's upstream driver fuzzer."""

from pathlib import Path
import struct
import hashlib

ROOT = Path(__file__).resolve().parent
SEEDS = ROOT / "seeds"
HEADER = b"AMQP\x00\x01\x00\x00"


def uint(value: int) -> bytes:
    if value == 0:
        return b"\x43"
    if 0 < value <= 255:
        return b"\x52" + bytes([value])
    return b"\x70" + struct.pack(">I", value)


def ushort(value: int) -> bytes:
    return b"\x60" + struct.pack(">H", value)


def text(value: str) -> bytes:
    raw = value.encode("utf-8")
    if len(raw) <= 255:
        return b"\xa1" + bytes([len(raw)]) + raw
    return b"\xb1" + struct.pack(">I", len(raw)) + raw


def binary(value: bytes) -> bytes:
    if len(value) <= 255:
        return b"\xa0" + bytes([len(value)]) + value
    return b"\xb0" + struct.pack(">I", len(value)) + value


def list8(fields: list[bytes]) -> bytes:
    body = b"".join(fields)
    if len(body) + 1 > 255 or len(fields) > 255:
        raise ValueError("list8 overflow")
    return b"\xc0" + bytes([len(body) + 1, len(fields)]) + body


def frame(descriptor: int, fields: list[bytes], payload: bytes = b"", channel: int = 0) -> bytes:
    body = b"\x00\x53" + bytes([descriptor]) + list8(fields) + payload
    frame_size = 8 + len(body)
    return struct.pack(">I", frame_size) + b"\x02\x00" + struct.pack(">H", channel) + body


def empty_frame(descriptor: int, channel: int = 0) -> bytes:
    body = b"\x00\x53" + bytes([descriptor]) + b"\x45"  # AMQP list0
    frame_size = 8 + len(body)
    return struct.pack(">I", frame_size) + b"\x02\x00" + struct.pack(">H", channel) + body


def open_frame(container_id: str = "seed", extra: bool = False) -> bytes:
    fields = [text(container_id)]
    if extra:
        # hostname, max-frame-size, channel-max, idle-time-out
        fields.extend([text("localhost"), uint(65536), ushort(1023), uint(30000)])
    return frame(0x10, fields)


def session_prefix(container_id: str = "seed") -> bytes:
    # Begin fields: remote-channel=null, next-outgoing-id=0, incoming-window=512,
    # outgoing-window=0. Attach mirrors the local receiver created by Proton's
    # upstream fuzz target, so the remote role is sender.
    begin = frame(0x11, [b"\x40", uint(0), uint(512), uint(0)])
    attach = frame(0x12, [text("my_receiver"), uint(0), b"\x42", b"\x40", b"\x40"])
    return open_frame(container_id) + begin + attach


def begin_frame() -> bytes:
    return frame(0x11, [b"\x40", uint(0), uint(512), uint(0)])


def flow_frame(credit: int = 1) -> bytes:
    fields = [b"\x40", uint(512), uint(0), uint(512), uint(0), uint(0), uint(credit)]
    return frame(0x13, fields)


def transfer_frame(message: bytes, delivery_id: int = 0) -> bytes:
    fields = [uint(0), uint(delivery_id), binary(bytes([delivery_id & 0xff])), uint(0), b"\x41"]
    return frame(0x14, fields, payload=message)


def data_section(value: bytes) -> bytes:
    return b"\x00\x53\x75" + binary(value)


def header_section(durable: bool = False) -> bytes:
    return b"\x00\x53\x70" + list8([b"\x41" if durable else b"\x42"])


def properties_section(message_id: str, to: str) -> bytes:
    fields = [text(message_id), b"\x40", text(to)]
    return b"\x00\x53\x73" + list8(fields)


def map8(key: str, value: str) -> bytes:
    encoded = text(key) + text(value)
    if len(encoded) + 1 > 255:
        raise ValueError("map8 overflow")
    return b"\xc1" + bytes([len(encoded) + 1, 2]) + encoded


def application_properties(key: str, value: str) -> bytes:
    return b"\x00\x53\x74" + map8(key, value)


def write(name: str, value: bytes) -> None:
    (SEEDS / name).write_bytes(value)


def main() -> None:
    SEEDS.mkdir(parents=True, exist_ok=True)
    write("01-amqp-header.raw", HEADER)
    write("02-open.raw", HEADER + open_frame("seed-open"))
    write("03-open-options.raw", HEADER + open_frame("seed-options", extra=True))
    write("04-session-begin.raw", HEADER + open_frame("seed-begin") + begin_frame())
    write("05-link-attach.raw", HEADER + session_prefix("seed-attach"))
    write("06-flow-credit.raw", HEADER + session_prefix("seed-flow") + flow_frame(32))

    # The upstream harness creates a local receiver with its own credit, so
    # the valid sender transcript does not need to inject a reverse Flow frame.
    base = HEADER + session_prefix("seed-transfer")
    write("07-transfer-data.raw", base + transfer_frame(data_section(b"hello AMQP")))

    message = (
        header_section()
        + properties_section("message-1", "queue/demo")
        + application_properties("source", "benchmark")
        + data_section(b"first body section")
        + data_section(b"second section with binary\x00tail")
    )
    write("08-transfer-sections-close.raw", base + transfer_frame(message) + empty_frame(0x18))
    entries = []
    for path in sorted(SEEDS.glob("*.raw")):
        entries.append(f"{hashlib.sha256(path.read_bytes()).hexdigest()}  {path.name}")
    (SEEDS / "SHA256SUMS").write_text("\n".join(entries) + "\n", encoding="ascii")


if __name__ == "__main__":
    main()

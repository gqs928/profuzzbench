#!/usr/bin/env python3
"""Generate RFC 6143 RFB client streams for upstream LibVNCServer fuzz_server."""
from pathlib import Path
import hashlib

OUT = Path(__file__).resolve().parents[1] / "seeds"
OUT.mkdir(parents=True, exist_ok=True)

def handshake(version=b"003.008"):
    # For RFB 3.7/3.8, the client stream is its version, its one-byte
    # security-type selection (None), then ClientInit. RFB 3.3 is assembled
    # separately because its U32 security type travels server-to-client.
    return b"RFB " + version + b"\n" + b"\x01\x01"

def u16(value):
    return value.to_bytes(2, "big")

def u32(value):
    return (value & 0xFFFFFFFF).to_bytes(4, "big")

def pixel_format():
    # SetPixelFormat: message header (4) + 16-byte PIXEL_FORMAT.
    fmt = bytes([32, 24, 0, 1]) + u16(255) * 3 + bytes([16, 8, 0]) + bytes(3)
    assert len(fmt) == 16
    return b"\x00\x00\x00\x00" + fmt

def set_encodings(encodings):
    return b"\x02\x00" + u16(len(encodings)) + b"".join(u32(x) for x in encodings)

def update_request(incremental=0, x=0, y=0, width=400, height=300):
    return b"\x03" + bytes([incremental]) + u16(x) + u16(y) + u16(width) + u16(height)

def key_event(down, key):
    return b"\x04" + bytes([down, 0, 0]) + u32(key)

def pointer_event(mask, x, y):
    return b"\x05" + bytes([mask]) + u16(x) + u16(y)

def cut_text(payload):
    return b"\x06\x00\x00\x00" + u32(len(payload)) + payload

base = handshake()
cases = {
    "01-rfb38-clientinit.bin": base,
    "02-rfb38-pixel-format.bin": base + pixel_format(),
    "03-rfb38-encodings-basic.bin": base + set_encodings([0, 1, 2, 4, 5]),
    "04-rfb38-encodings-extensions.bin": base + set_encodings([-223, -224, -239, -308]),
    "05-rfb38-framebuffer-request.bin": base + update_request(1, 4, 8, 320, 240),
    "06-rfb38-key-pointer.bin": base + key_event(1, 0x61) + pointer_event(1, 80, 90),
    "07-rfb38-cut-text.bin": base + cut_text(b"RFB seed: ASCII and UTF-8 \xe4\xb8\xad\xe6\x96\x87"),
    "08-rfb37-no-security-result.bin": handshake(b"003.007") + pixel_format(),
    # In RFB 3.3 the server sends the U32 security type. The client stream
    # therefore proceeds from its version reply directly to ClientInit.
    "09-rfb33-legacy-security.bin": b"RFB 003.003\n" + b"\x01" + update_request(),
    "10-truncated-version.bin": b"RFB 003.",
    "11-truncated-set-encodings.bin": base + b"\x02\x00\x00",
    "12-truncated-cut-text.bin": base + b"\x06\x00\x00\x00\x00\x00\x00\x10abc",
}
for name, data in cases.items():
    (OUT / name).write_bytes(data)
with (OUT / "SHA256SUMS").open("w", encoding="ascii") as manifest:
    for path in sorted(OUT.glob("*.bin")):
        manifest.write(f"{hashlib.sha256(path.read_bytes()).hexdigest()}  {path.name}\n")
print(f"wrote {len(cases)} RFB client-stream seeds")

#!/usr/bin/env python3
import os
import socket
import struct


header = b"\xfeSMB" + struct.pack(
    "<HHIHHIIQIIQ16s", 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, bytes(16)
)
body = struct.pack("<HHHHI16sIHH", 36, 1, 1, 0, 0x40, b"ksmbd-fuzz-00001", 0, 0, 0)
body += struct.pack("<H", 0x0210)
packet = header + body
frame = b"\0" + len(packet).to_bytes(3, "big") + packet


def receive_exact(sock, length):
    data = bytearray()
    while len(data) < length:
        chunk = sock.recv(length - len(data))
        if not chunk:
            raise RuntimeError("peer closed before completing SMB response")
        data.extend(chunk)
    return bytes(data)


host = os.environ.get("SMB_HOST", "127.0.0.1")
port = int(os.environ.get("SMB_PORT", "445"))
with socket.create_connection((host, port), timeout=5) as sock:
    sock.sendall(frame)
    netbios = receive_exact(sock, 4)
    response = receive_exact(sock, int.from_bytes(netbios[1:], "big"))

if response[:4] != b"\xfeSMB":
    raise RuntimeError(f"unexpected SMB signature: {response[:4]!r}")
status = int.from_bytes(response[8:12], "little")
command = int.from_bytes(response[12:14], "little")
if status != 0 or command != 0:
    raise RuntimeError(f"SMB negotiate failed: status=0x{status:08x}, command={command}")
print(f"SMB2 NEGOTIATE OK: response_bytes={len(response)} status=0x{status:08x}")

#!/usr/bin/env python3
import socket
import struct

target = "iqn.2026-11.local.codex:lio"
isid = bytes.fromhex("800000000001")


def send_login(sock, flags, text):
    payload = text.encode()
    header = bytearray(48)
    header[0] = 0x43
    header[1] = flags
    header[5:8] = len(payload).to_bytes(3, "big")
    header[8:14] = isid
    header[16:20] = struct.pack("!I", 1)
    header[24:28] = struct.pack("!I", 1)
    sock.sendall(header + payload + b"\0" * ((-len(payload)) % 4))


def recv_login(sock):
    response = bytearray()
    while len(response) < 48:
        chunk = sock.recv(48 - len(response))
        if not chunk:
            raise SystemExit("target closed before a complete iSCSI response header")
        response.extend(chunk)
    length = int.from_bytes(response[5:8], "big")
    body = bytearray()
    while len(body) < length:
        chunk = sock.recv(length - len(body))
        if not chunk:
            raise SystemExit("target closed before the response data segment")
        body.extend(chunk)
    if response[0] != 0x23:
        raise SystemExit(f"unexpected opcode 0x{response[0]:02x}")
    print(f"flags=0x{response[1]:02x} status={response[36]:02x}/{response[37]:02x} "
          f"data_len={length} data={body!r}")
    if response[36] != 0:
        raise SystemExit("target rejected the Login Request")
    return response, body

with socket.create_connection(("127.0.0.1", 3260), timeout=10) as sock:
    sock.settimeout(10)
    send_login(sock, 0x00,
               "InitiatorName=iqn.2026-11.local.codex:initiator\0"
               "SessionType=Normal\0TargetName=" + target + "\0")
    recv_login(sock)

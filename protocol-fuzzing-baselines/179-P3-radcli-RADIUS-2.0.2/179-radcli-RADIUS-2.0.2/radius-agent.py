#!/usr/bin/env python3
import hashlib
import socket

PORT = 18121
SECRET = b"baseline-secret"

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("127.0.0.1", PORT))

while True:
    request, peer = sock.recvfrom(4096)
    if len(request) < 20:
        continue
    length = int.from_bytes(request[2:4], "big")
    if length < 20 or length > len(request):
        continue
    request = request[:length]
    attrs = request[20:]
    fuzzed = b""
    pos = 0
    while pos + 2 <= len(attrs):
        attr_len = attrs[pos + 1]
        if attr_len < 2 or pos + attr_len > len(attrs):
            break
        if attrs[pos] == 79:
            fuzzed += attrs[pos + 2:pos + attr_len]
        pos += attr_len
    response_attrs = bytes([79, len(fuzzed) + 2]) + fuzzed if len(fuzzed) <= 253 else b""
    response_len = 20 + len(response_attrs)
    header = bytes([2, request[1]]) + response_len.to_bytes(2, "big")
    digest = hashlib.md5(header + request[4:20] + response_attrs + SECRET).digest()
    sock.sendto(header + digest + response_attrs, peer)

#!/usr/bin/env python3
import socket
import sys
import time

OPEN = bytes.fromhex("ffffffffffffffffffffffffffffffff002501045ba0005a0a00000208020641040000fde9")
KEEPALIVE = bytes.fromhex("ffffffffffffffffffffffffffffffff001304")


def recv_message(sock):
    data = bytearray()
    while len(data) < 19:
        part = sock.recv(19 - len(data))
        if not part:
            raise RuntimeError("EOF in BGP header")
        data.extend(part)
    length = int.from_bytes(data[16:18], "big")
    if length < 19 or length > 4096:
        raise RuntimeError(f"invalid BGP message length {length}")
    while len(data) < length:
        part = sock.recv(length - len(data))
        if not part:
            raise RuntimeError("EOF in BGP body")
        data.extend(part)
    return bytes(data)


def once():
    for attempt in range(5):
        try:
            with socket.create_connection(("127.0.0.1", 1179), timeout=3) as sock:
                sock.settimeout(3)
                greeting = recv_message(sock)
                if greeting[18] != 1:
                    raise RuntimeError(f"expected OPEN, got message type {greeting[18]}")
                sock.sendall(OPEN)
                reply = recv_message(sock)
                if reply[18] != 4:
                    raise RuntimeError(f"expected KEEPALIVE, got message type {reply[18]}")
                sock.sendall(KEEPALIVE)
                return len(greeting), len(reply)
        except (OSError, RuntimeError):
            if attempt == 4:
                raise
            time.sleep(0.2)


if __name__ == "__main__":
    rounds = int(sys.argv[1]) if len(sys.argv) > 1 else 1
    for i in range(rounds):
        greeting_size, reply_size = once()
        print(f"{i + 1}\t{greeting_size}\t{reply_size}")

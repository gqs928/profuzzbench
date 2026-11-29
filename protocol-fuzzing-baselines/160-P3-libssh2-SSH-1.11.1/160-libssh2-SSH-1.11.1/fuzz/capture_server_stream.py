#!/usr/bin/env python3
import socket
import sys


def main():
    host = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
    port = int(sys.argv[2]) if len(sys.argv) > 2 else 22222
    with socket.create_connection((host, port), timeout=3) as sock:
        sock.settimeout(0.2)
        sock.sendall(b"SSH-2.0-libssh2-fuzz-seed\r\n")
        chunks = []
        while True:
            try:
                block = sock.recv(65536)
            except TimeoutError:
                break
            if not block:
                break
            chunks.append(block)
    data = b"".join(chunks)
    if not data.startswith(b"SSH-2.0-") or len(data) < 40:
        raise SystemExit(f"server stream is too short or lacks SSH banner: {len(data)} bytes")
    sys.stdout.buffer.write(data)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
import socket
import ssl
import threading
import os
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SEEDS = ROOT / "seeds"


def recv_exact(conn, size):
    chunks = []
    remaining = size
    while remaining:
        chunk = conn.recv(remaining)
        if not chunk:
            raise RuntimeError("peer closed before a complete TLS record arrived")
        chunks.append(chunk)
        remaining -= len(chunk)
    return b"".join(chunks)


def capture(server_name):
    listener = socket.socket()
    listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.bind(("127.0.0.1", 0))
    listener.listen(1)
    captured = []
    errors = []

    def receive_one():
        try:
            conn, _ = listener.accept()
            with conn:
                conn.settimeout(5)
                header = recv_exact(conn, 5)
                record = recv_exact(conn, int.from_bytes(header[3:5], "big"))
                captured.append(header + record)
        except Exception as exc:
            errors.append(exc)
        finally:
            listener.close()

    worker = threading.Thread(target=receive_one)
    worker.start()
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
    context.check_hostname = False
    context.verify_mode = ssl.CERT_NONE
    context.minimum_version = ssl.TLSVersion.TLSv1_2
    context.maximum_version = getattr(ssl.TLSVersion, os.environ.get("TLS_MAX", "TLSv1_2"))
    try:
        client = context.wrap_socket(
            socket.socket(), server_hostname=server_name, do_handshake_on_connect=False
        )
        client.settimeout(5)
        try:
            client.connect(listener.getsockname())
            client.do_handshake()
        except (OSError, ssl.SSLError):
            pass
        finally:
            client.close()
    finally:
        worker.join(timeout=6)

    if worker.is_alive():
        listener.close()
        raise RuntimeError("TLS ClientHello capture timed out")
    if errors:
        raise errors[0]
    if not captured or captured[0][0] != 22 or captured[0][5] != 1:
        raise RuntimeError("captured data is not a TLS ClientHello record")
    return captured[0]


def main():
    SEEDS.mkdir(parents=True, exist_ok=True)
    for index, server_name in enumerate(
        ("alpha.example", "beta.example", "gamma.example"), start=1
    ):
        packet = capture(server_name)
        (SEEDS / f"clienthello-{index:02d}.tls").write_bytes(packet)
        print(f"clienthello-{index:02d}.tls {len(packet)} bytes SNI={server_name}")


if __name__ == "__main__":
    main()

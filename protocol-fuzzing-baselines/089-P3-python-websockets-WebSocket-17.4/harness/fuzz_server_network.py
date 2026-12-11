#!/usr/bin/env python3
"""Drive websockets 17.4's actual WebSocket server over loopback TCP."""
import asyncio
import logging
import socket
import sys
import threading

import atheris

with atheris.instrument_imports():
    from websockets.asyncio.server import serve

logging.getLogger("websockets.server").setLevel(logging.CRITICAL)
_ready = threading.Event()
_port = 0
_upgrades = 0
_messages = 0
_closes = 0


async def _handler(connection):
    global _upgrades, _messages, _closes
    _upgrades += 1
    try:
        async for _message in connection:
            _messages += 1
    finally:
        _closes += 1


def _serve_forever():
    global _port
    loop = asyncio.new_event_loop()
    asyncio.set_event_loop(loop)
    async def start_server():
        global _port
        server = await serve(
            _handler, "127.0.0.1", 0, compression=None, max_size=1 << 20,
            ping_interval=None, close_timeout=0.1
        )
        _port = server.sockets[0].getsockname()[1]
        _ready.set()
    loop.run_until_complete(start_server())
    def report_stats():
        print(
            f"DIRECT_PROTOCOL_STATS upgrades={_upgrades} messages={_messages} closes={_closes}",
            file=sys.stderr,
            flush=True,
        )
        loop.call_later(1, report_stats)
    loop.call_later(1, report_stats)
    loop.run_forever()


def _start_server():
    threading.Thread(target=_serve_forever, name="websockets-fuzz-server", daemon=True).start()
    if not _ready.wait(5) or not _port:
        raise RuntimeError("websockets server failed to bind loopback TCP")


def _send_all(sock, payload):
    view = memoryview(payload)
    while view:
        sent = sock.send(view)
        if sent <= 0:
            return False
        view = view[sent:]
    return True


def _recv_exact(sock, length):
    data = bytearray()
    while len(data) < length:
        chunk = sock.recv(length - len(data))
        if not chunk:
            return None
        data.extend(chunk)
    return bytes(data)


def _recv_server_frame(sock):
    header = _recv_exact(sock, 2)
    if header is None:
        return None
    opcode = header[0] & 0x0F
    length = header[1] & 0x7F
    if length == 126:
        extended = _recv_exact(sock, 2)
        if extended is None:
            return None
        length = int.from_bytes(extended, "big")
    elif length == 127:
        extended = _recv_exact(sock, 8)
        if extended is None:
            return None
        length = int.from_bytes(extended, "big")
    if length > 8192:
        return None
    if header[1] & 0x80:
        mask = _recv_exact(sock, 4)
        if mask is None:
            return None
    payload = _recv_exact(sock, length)
    return None if payload is None else (opcode, payload)


def _send_close(sock, payload=b"\x03\xe8"):
    mask = b"\x00\x00\x00\x00"
    masked = bytes(byte ^ mask[i & 3] for i, byte in enumerate(payload))
    return _send_all(sock, b"\x88" + bytes([0x80 | len(payload)]) + mask + masked)


@atheris.instrument_func
def TestOneInput(data: bytes) -> None:
    if not data or len(data) > 1 << 16:
        return
    try:
        with socket.create_connection(("127.0.0.1", _port), timeout=0.2) as sock:
            sock.settimeout(0.2)
            request = (
                b"GET / HTTP/1.1\r\nHost: localhost\r\nUpgrade: websocket\r\n"
                b"Connection: Upgrade\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
                b"Sec-WebSocket-Version: 13\r\n\r\n"
            )
            if not _send_all(sock, request):
                return
            response = bytearray()
            while b"\r\n\r\n" not in response and len(response) < 8192:
                chunk = sock.recv(1024)
                if not chunk:
                    return
                response.extend(chunk)
            if not response.startswith(b"HTTP/1.1 101"):
                return
            if not _send_all(sock, data):
                return
            # Complete a WebSocket close handshake so server responses aren't
            # written to a TCP peer that the harness has already reset.
            sock.settimeout(0.01)
            try:
                response_frame = _recv_server_frame(sock)
            except TimeoutError:
                response_frame = None
            if response_frame is not None and response_frame[0] == 0x8:
                _send_close(sock, response_frame[1][:125])
            else:
                _send_close(sock)
            sock.settimeout(0.05)
            try:
                _recv_server_frame(sock)
            except TimeoutError:
                pass
    except (ConnectionError, OSError, TimeoutError):
        return


def main():
    _start_server()
    atheris.Setup(sys.argv, TestOneInput)
    atheris.Fuzz()


if __name__ == "__main__":
    main()

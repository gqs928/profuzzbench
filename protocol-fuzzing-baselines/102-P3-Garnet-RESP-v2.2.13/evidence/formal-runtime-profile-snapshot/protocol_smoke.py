#!/usr/bin/env python3
"""Check Garnet's RESP service with fresh loopback-only processes."""
from __future__ import annotations

import json
import os
import signal
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HOST, PORT = "127.0.0.1", 6379
REPETITIONS = int(os.environ.get("GARNET_SMOKE_REPETITIONS", "3"))
STARTER = Path(os.environ.get("GARNET_STARTER", "/opt/garnet/profile/start-garnet.sh"))


class RESPReader:
    def __init__(self, sock: socket.socket):
        self.sock = sock
        self.buffer = bytearray()

    def exact(self, count: int) -> bytes:
        while len(self.buffer) < count:
            data = self.sock.recv(max(4096, count - len(self.buffer)))
            if not data:
                raise EOFError("server closed within a RESP frame")
            self.buffer.extend(data)
        result = bytes(self.buffer[:count])
        del self.buffer[:count]
        return result

    def line(self) -> bytes:
        while True:
            pos = self.buffer.find(b"\r\n")
            if pos >= 0:
                return self.exact(pos + 2)[:-2]
            data = self.sock.recv(4096)
            if not data:
                raise EOFError("server closed before a RESP line terminator")
            self.buffer.extend(data)

    def frame(self) -> bytes:
        marker = self.exact(1)
        if marker in (b"+", b"-", b":", b",", b"(", b"#", b"_"):
            return marker + self.line() + b"\r\n"
        if marker in (b"$", b"!", b"="):
            line = self.line()
            header = marker + line + b"\r\n"
            if line == b"?":
                raise ValueError("unexpected streamed blob response")
            size = int(line)
            return header if size < 0 else header + self.exact(size + 2)
        if marker in (b"*", b"%", b"~", b"|", b">"):
            line = self.line()
            header = marker + line + b"\r\n"
            if line == b"?":
                raise ValueError("unexpected streamed aggregate response")
            count = int(line)
            if count < 0:
                return header
            children = count * (2 if marker in (b"%", b"|") else 1)
            return header + b"".join(self.frame() for _ in range(children))
        raise ValueError(f"unknown RESP type {marker!r}")


def command(*parts: bytes) -> bytes:
    return b"*" + str(len(parts)).encode() + b"\r\n" + b"".join(
        b"$" + str(len(part)).encode() + b"\r\n" + part + b"\r\n" for part in parts
    )


def stop(proc: subprocess.Popen[bytes]) -> int:
    if proc.poll() is None:
        proc.send_signal(signal.SIGINT)
        try:
            return proc.wait(timeout=15)
        except subprocess.TimeoutExpired:
            proc.terminate()
            try:
                return proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
    return proc.wait(timeout=5)


def run_one(index: int, output: Path) -> dict[str, object]:
    log_path = output / f"garnet-{index:02d}.log"
    transcript: list[str] = []
    with tempfile.TemporaryDirectory(prefix="garnet-smoke-") as data_dir, log_path.open("wb") as log:
        env = dict(os.environ, GARNET_DATA_DIR=data_dir)
        proc = subprocess.Popen(["/bin/bash", str(STARTER)], stdout=log, stderr=subprocess.STDOUT, env=env)
        sock: socket.socket | None = None
        try:
            deadline = time.monotonic() + 45
            while time.monotonic() < deadline:
                if proc.poll() is not None:
                    raise RuntimeError(f"Garnet exited at startup with code {proc.returncode}")
                try:
                    sock = socket.create_connection((HOST, PORT), timeout=0.25)
                    sock.settimeout(5)
                    break
                except OSError:
                    time.sleep(0.05)
            if sock is None:
                raise TimeoutError("Garnet did not listen on 127.0.0.1:6379")
            reader = RESPReader(sock)

            def exchange(*parts: bytes) -> bytes:
                sock.sendall(command(*parts))
                reply = reader.frame()
                transcript.append(f"{parts[0].decode(errors='replace')}: {reply[:140]!r}")
                return reply

            if exchange(b"PING") != b"+PONG\r\n":
                raise RuntimeError("PING did not return +PONG")
            if exchange(b"SET", b"smoke:key", b"value") != b"+OK\r\n":
                raise RuntimeError("SET did not return +OK")
            if exchange(b"GET", b"smoke:key") != b"$5\r\nvalue\r\n":
                raise RuntimeError("GET did not return the stored value")
            if exchange(b"INCR", b"smoke:n") != b":1\r\n":
                raise RuntimeError("INCR did not return 1")
            if exchange(b"HSET", b"smoke:h", b"field", b"value") != b":1\r\n":
                raise RuntimeError("HSET did not return 1")
            if not exchange(b"HGETALL", b"smoke:h").startswith(b"*2\r\n"):
                raise RuntimeError("HGETALL did not return a RESP2 pair array")
            if exchange(b"MULTI") != b"+OK\r\n":
                raise RuntimeError("MULTI did not return +OK")
            if exchange(b"SET", b"smoke:tx", b"x") != b"+QUEUED\r\n":
                raise RuntimeError("transaction SET did not queue")
            if not exchange(b"EXEC").startswith(b"*1\r\n"):
                raise RuntimeError("EXEC did not return a one-item array")
            if not exchange(b"HELLO", b"3").startswith(b"%"):
                raise RuntimeError("HELLO 3 did not return a RESP3 map")
        finally:
            if sock is not None:
                sock.close()
            status = stop(proc)
            log.flush()
            data = log_path.read_bytes()
            if b"Unhandled exception" in data or b"OutOfMemoryException" in data:
                raise RuntimeError(f"Garnet process reported a fatal error; see {log_path}")
    return {"run": index, "target": "Garnet v2.2.13", "server_exit_code": status, "transcript": transcript}


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: protocol_smoke.py OUTPUT_DIR", file=sys.stderr)
        return 2
    if not 1 <= REPETITIONS <= 50:
        raise ValueError("GARNET_SMOKE_REPETITIONS must be between 1 and 50")
    output = Path(sys.argv[1])
    output.mkdir(parents=True, exist_ok=True)
    results = [run_one(index + 1, output) for index in range(REPETITIONS)]
    (output / "protocol-smoke.json").write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {REPETITIONS} fresh-process RESP2/RESP3 smoke runs")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

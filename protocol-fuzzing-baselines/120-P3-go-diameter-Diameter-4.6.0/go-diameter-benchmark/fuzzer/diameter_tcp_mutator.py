#!/usr/bin/env python3
"""Drive a live go-diameter server with CER sessions and mutated DWRs."""
import argparse
import random
import socket
import time
from pathlib import Path


def recv_frame(sock: socket.socket, timeout: float) -> bytes:
    sock.settimeout(timeout)
    try:
        header = bytearray()
        while len(header) < 20:
            part = sock.recv(20 - len(header))
            if not part:
                return b""
            header.extend(part)
        size = int.from_bytes(header[1:4], "big")
        if size < 20 or size > 65535:
            return bytes(header)
        body = bytearray()
        while len(body) < size - 20:
            part = sock.recv(size - 20 - len(body))
            if not part:
                break
            body.extend(part)
        return bytes(header + body)
    except (OSError, TimeoutError):
        return b""


def mutate(data: bytes, rng: random.Random) -> bytes:
    b = bytearray(data)
    for _ in range(1 + rng.randrange(3)):
        op = rng.randrange(4)
        if op == 0 and b:
            i = rng.randrange(len(b))
            b[i] ^= 1 << rng.randrange(8)
        elif op == 1 and len(b) < 1472:
            b.insert(rng.randrange(len(b) + 1), rng.randrange(256))
        elif op == 2 and len(b) > 20:
            del b[rng.randrange(20, len(b))]
        elif len(b) > 20:
            i = rng.randrange(20, len(b))
            b[i] = rng.randrange(256)
    return bytes(b)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("corpus", type=Path)
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, required=True)
    ap.add_argument("--duration", type=int, required=True)
    ap.add_argument("--seed", type=int, required=True)
    args = ap.parse_args()
    cer = (args.corpus / "upstream-test-cer.diam").read_bytes()
    dwr = (args.corpus / "dwr-with-origin-state.diam").read_bytes()
    rng = random.Random(args.seed)
    deadline = time.monotonic() + args.duration
    sessions = cea = requests = responses = baseline_dwa = dropped = errors = 0
    while time.monotonic() < deadline:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(1.0)
        try:
            sock.connect((args.host, args.port))
            sessions += 1
            sock.sendall(cer)
            frame = recv_frame(sock, 0.5)
            if len(frame) < 32 or int.from_bytes(frame[5:8], "big") != 257 or frame[4] & 0x80:
                dropped += 1
                sock.close()
                continue
            cea += 1
            base = requests % 10 == 0
            request = dwr if base else mutate(dwr, rng)
            requests += 1
            sock.sendall(request)
            response = recv_frame(sock, 0.15)
            if response and len(response) >= 20:
                responses += 1
                if base and int.from_bytes(response[5:8], "big") == 280 and not response[4] & 0x80:
                    baseline_dwa += 1
            else:
                dropped += 1
        except OSError:
            errors += 1
        finally:
            sock.close()
        time.sleep(0.01)
    print(f"duration_seconds={args.duration} seed={args.seed}", flush=True)
    print(f"tcp_sessions={sessions} cea_responses={cea} mutated_requests={requests} responses={responses} baseline_dwa={baseline_dwa} dropped={dropped} socket_errors={errors}", flush=True)
    return 0 if sessions and cea and requests and baseline_dwa else 1


if __name__ == "__main__":
    raise SystemExit(main())

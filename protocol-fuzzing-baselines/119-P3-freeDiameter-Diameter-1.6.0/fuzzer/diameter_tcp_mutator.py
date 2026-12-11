#!/usr/bin/env python3
"""Establish Diameter peer sessions, then mutate DWR frames over TCP."""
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
    cer = (args.corpus / "cer-base.diam").read_bytes()
    dwr = (args.corpus / "dwr-base.diam").read_bytes()
    # Keep Origin-State-Id in DWR consistent with the valid CER.
    marker = bytes.fromhex("000001164000000c00000001")
    pos = cer.find(marker)
    dwr_pos = dwr.find(bytes.fromhex("000001164000000c00000002"))
    if pos < 0 or dwr_pos < 0:
        raise SystemExit("required Origin-State-Id AVP missing from baseline frames")
    dwr = bytearray(dwr)
    dwr[dwr_pos + 8:dwr_pos + 12] = cer[pos + 8:pos + 12]
    dwr = bytes(dwr)
    rng = random.Random(args.seed)
    deadline = time.monotonic() + args.duration
    sessions = cea_success = requests = answers = dropped = errors = 0
    valid_dwa = 0
    graceful_dpa = 0
    while time.monotonic() < deadline:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(1.0)
        try:
            sock.connect((args.host, args.port))
            sessions += 1
            sock.sendall(cer)
            cea = recv_frame(sock, 0.5)
            if len(cea) < 32 or int.from_bytes(cea[5:8], "big") != 257 or int.from_bytes(cea[20:24], "big") != 268:
                dropped += 1
                sock.close()
                continue
            cea_success += 1
            frame = dwr if requests % 10 == 0 else mutate(dwr, rng)
            requests += 1
            try:
                sock.sendall(frame)
                response = recv_frame(sock, 0.15)
                if response:
                    answers += 1
                    if frame == dwr and int.from_bytes(response[5:8], "big") == 280:
                        valid_dwa += 1
                        dpr = (args.corpus / "dpr-base.diam").read_bytes()
                        dpr = bytearray(dpr)
                        dpr_pos = dpr.find(bytes.fromhex("000001164000000c00000000"))
                        if dpr_pos >= 0:
                            dpr[dpr_pos + 8:dpr_pos + 12] = cer[pos + 8:pos + 12]
                        sock.sendall(dpr)
                        dpa = recv_frame(sock, 0.15)
                        if len(dpa) >= 32 and int.from_bytes(dpa[5:8], "big") == 282:
                            graceful_dpa += 1
                else:
                    dropped += 1
            except OSError:
                errors += 1
        except (OSError, TimeoutError):
            errors += 1
        finally:
            try:
                sock.close()
            except OSError:
                pass
        time.sleep(0.05)
    print(f"duration_seconds={args.duration} seed={args.seed}", flush=True)
    print(f"tcp_sessions={sessions} cea_success={cea_success} mutated_requests={requests} responses={answers} valid_dwa={valid_dwa} graceful_dpa={graceful_dpa} dropped={dropped} socket_errors={errors}", flush=True)
    return 0 if sessions and cea_success and requests and valid_dwa else 1


if __name__ == "__main__":
    raise SystemExit(main())

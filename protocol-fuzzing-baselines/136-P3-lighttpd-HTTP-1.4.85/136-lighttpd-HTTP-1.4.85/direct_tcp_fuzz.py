#!/usr/bin/env python3
"""Mutation driver that sends HTTP/1 bytes to a real local lighttpd TCP listener."""
import argparse
import random
import socket
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "source/lighttpd-1.4.85"
SERVER = SRC / "build/src/lighttpd"
SEEDS = ROOT / "seeds"


def mutate(data, rng):
    b = bytearray(data[:65536])
    if not b:
        b = bytearray(b"GET / HTTP/1.1\r\nHost: localhost\r\n\r\n")
    for _ in range(rng.randint(1, 4)):
        op = rng.randrange(4)
        if op == 0 and len(b) < 65536:
            i = rng.randrange(len(b) + 1)
            b[i:i] = bytes([rng.randrange(256)])
        elif op == 1 and b:
            del b[rng.randrange(len(b)):][:rng.randint(1, 8)]
        elif op == 2 and b:
            b[rng.randrange(len(b))] = rng.randrange(256)
        else:
            token = rng.choice((b"\r\n", b"Host: localhost\r\n", b"Content-Length: 0\r\n", b"Transfer-Encoding: chunked\r\n"))
            i = rng.randrange(len(b) + 1)
            b[i:i] = token
    return bytes(b)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--duration", type=float, default=10)
    ap.add_argument("--seed", type=int, default=136)
    ap.add_argument("--port", type=int, default=18080)
    ap.add_argument("--max-inputs", type=int, default=0)
    ap.add_argument("--replay-seeds", action="store_true", help="send each original request seed once")
    ap.add_argument("--log", type=Path, required=True)
    args = ap.parse_args()
    runtime = ROOT / "results/direct-tcp-runtime"
    runtime.mkdir(parents=True, exist_ok=True)
    docroot = runtime / "www"
    docroot.mkdir(exist_ok=True)
    (docroot / "index.html").write_text("lighttpd direct TCP target\n")
    conf = runtime / "lighttpd.conf"
    conf.write_text(f'''server.document-root = "{docroot}"
server.bind = "127.0.0.1"
server.port = {args.port}
server.pid-file = "{runtime}/lighttpd.pid"
server.errorlog = "{runtime}/server-error.log"
server.modules = ( )
server.max-worker = 1
server.max-keep-alive-requests = 1
server.max-read-idle = 2
server.max-write-idle = 2
''')
    with args.log.open("w", buffering=1) as log:
        proc = subprocess.Popen([str(SERVER), "-D", "-f", str(conf)], cwd=runtime,
                                stdout=log, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + args.duration
            ready = False
            for _ in range(100):
                if proc.poll() is not None:
                    raise RuntimeError(f"lighttpd exited early with {proc.returncode}")
                try:
                    with socket.create_connection(("127.0.0.1", args.port), timeout=.2):
                        ready = True
                        break
                except OSError:
                    time.sleep(.05)
            if not ready:
                raise RuntimeError("lighttpd listener did not become ready")
            seeds = [p.read_bytes()[1:] for p in sorted(SEEDS.iterdir()) if p.is_file()]
            if not seeds:
                raise RuntimeError("seed corpus is empty")
            rng = random.Random(args.seed)
            sent = received = responses = errors = 0
            max_runs = args.max_inputs or (1 << 62)
            replay = iter(seeds) if args.replay_seeds else None
            while time.monotonic() < deadline and sent < max_runs:
                if replay is not None:
                    try:
                        payload = next(replay)
                    except StopIteration:
                        break
                else:
                    payload = mutate(rng.choice(seeds), rng)
                if not payload:
                    continue
                try:
                    with socket.create_connection(("127.0.0.1", args.port), timeout=.5) as s:
                        s.settimeout(.5)
                        s.sendall(payload)
                        sent += 1
                        chunks = []
                        while sum(map(len, chunks)) < 65536:
                            try:
                                chunk = s.recv(8192)
                            except socket.timeout:
                                break
                            if not chunk:
                                break
                            chunks.append(chunk)
                        reply = b"".join(chunks)
                        received += len(payload)
                        responses += int(reply.startswith(b"HTTP/"))
                except OSError as e:
                    errors += 1
                    log.write(f"CLIENT_IO_ERROR input={sent + 1} {e!r}\n")
                if sent % 100 == 0:
                    log.write(f"PROGRESS inputs={sent} request_bytes={received} http_responses={responses} io_errors={errors}\n")
            log.write(f"SUMMARY inputs={sent} request_bytes={received} http_responses={responses} io_errors={errors} elapsed={args.duration:.3f}\n")
            if sent == 0 or responses == 0:
                raise RuntimeError("no request/HTTP response activity observed")
        finally:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
    server_log = runtime / "server-error.log"
    print(f"server_log={server_log}")


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        raise SystemExit(1)

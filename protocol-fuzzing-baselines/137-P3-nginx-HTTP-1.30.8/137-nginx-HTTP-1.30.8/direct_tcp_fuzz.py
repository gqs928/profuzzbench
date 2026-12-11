#!/usr/bin/env python3
"""Mutate OSS-Fuzz HTTP request fields and send them to real nginx over TCP."""
import argparse
import random
import socket
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SERVER = ROOT / "source/nginx-server-1.30.8/objs/nginx"
SEED_DIR = ROOT / "seeds/http"
CORPUS_DIR = ROOT / "results/formal/corpus"


def varint(buf, pos):
    value = shift = 0
    while pos < len(buf):
        byte = buf[pos]
        pos += 1
        value |= (byte & 0x7f) << shift
        if byte < 0x80:
            return value, pos
        shift += 7
        if shift > 63:
            break
    raise ValueError("invalid protobuf varint")


def proto_request(buf):
    pos = 0
    while pos < len(buf):
        tag, pos = varint(buf, pos)
        field, wire = tag >> 3, tag & 7
        if wire == 2:
            length, pos = varint(buf, pos)
            end = pos + length
            if end > len(buf):
                raise ValueError("truncated protobuf field")
            value = buf[pos:end]
            pos = end
            if field == 1:
                return value
        elif wire == 0:
            _, pos = varint(buf, pos)
        elif wire == 1:
            pos += 8
        elif wire == 5:
            pos += 4
        else:
            raise ValueError("unsupported protobuf wire type")
        if pos > len(buf):
            raise ValueError("truncated protobuf data")
    raise ValueError("protobuf request field missing")


def corpus_requests():
    files = list(SEED_DIR.iterdir()) + list(CORPUS_DIR.iterdir())
    requests = []
    for path in files:
        if not path.is_file():
            continue
        try:
            request = proto_request(path.read_bytes())
            if request:
                requests.append(request[:65536])
        except (OSError, ValueError):
            continue
    requests.extend((b"GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n",
                     b"HEAD / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n",
                     b"OPTIONS * HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n"))
    return requests


def mutate(data, rng):
    b = bytearray(data[:65536])
    for _ in range(rng.randint(1, 4)):
        op = rng.randrange(4)
        if op == 0 and len(b) < 65536:
            i = rng.randrange(len(b) + 1)
            b[i:i] = bytes((rng.randrange(256),))
        elif op == 1 and b:
            i = rng.randrange(len(b))
            del b[i:i + rng.randint(1, 8)]
        elif op == 2 and b:
            b[rng.randrange(len(b))] = rng.randrange(256)
        else:
            token = rng.choice((b"\r\n", b"Host: localhost\r\n", b"Content-Length: 0\r\n",
                                b"Connection: close\r\n", b"Transfer-Encoding: chunked\r\n"))
            i = rng.randrange(len(b) + 1)
            b[i:i] = token
    if len(b) > 65536:
        del b[65536:]
    return bytes(b)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--duration", type=float, default=10)
    ap.add_argument("--seed", type=int, default=137)
    ap.add_argument("--port", type=int, default=18081)
    ap.add_argument("--max-inputs", type=int, default=0)
    ap.add_argument("--replay-seeds", action="store_true")
    ap.add_argument("--log", type=Path, required=True)
    args = ap.parse_args()
    runtime = ROOT / "results/direct-tcp-runtime"
    docroot = runtime / "www"
    docroot.mkdir(parents=True, exist_ok=True)
    (docroot / "index.html").write_text("nginx direct TCP target\n")
    conf = runtime / "nginx.conf"
    conf.write_text(f'''worker_processes 1;
daemon off;
master_process off;
error_log stderr notice;
pid {runtime}/nginx.pid;
events {{ worker_connections 128; }}
http {{
    access_log off;
    server {{
        listen 127.0.0.1:{args.port};
        server_name localhost;
        root {docroot};
        keepalive_timeout 1s;
        client_body_timeout 1s;
        send_timeout 1s;
    }}
}}
''')
    args.log.parent.mkdir(parents=True, exist_ok=True)
    with args.log.open("w", buffering=1) as log:
        proc = subprocess.Popen([str(SERVER), "-p", str(runtime) + "/", "-c", str(conf)],
                                cwd=runtime, stdout=log, stderr=subprocess.STDOUT)
        try:
            ready = False
            for _ in range(100):
                if proc.poll() is not None:
                    raise RuntimeError(f"nginx exited early with {proc.returncode}")
                try:
                    with socket.create_connection(("127.0.0.1", args.port), timeout=.2):
                        ready = True
                        break
                except OSError:
                    time.sleep(.05)
            if not ready:
                raise RuntimeError("nginx listener did not become ready")
            requests = corpus_requests()
            if not requests:
                raise RuntimeError("no decodable HTTP request seeds")
            rng = random.Random(args.seed)
            deadline = time.monotonic() + args.duration
            campaign_start = time.monotonic()
            limit = args.max_inputs or (1 << 62)
            replay = iter(requests[:len(list(SEED_DIR.iterdir()))]) if args.replay_seeds else None
            sent = response_bytes = http_responses = errors = 0
            statuses = {}
            while sent < limit and (replay is not None or time.monotonic() < deadline):
                if replay is None:
                    payload = mutate(rng.choice(requests), rng)
                else:
                    try:
                        payload = next(replay)
                    except StopIteration:
                        break
                if not payload:
                    continue
                try:
                    with socket.create_connection(("127.0.0.1", args.port), timeout=.5) as sock:
                        sock.settimeout(.25)
                        sock.sendall(payload)
                        sent += 1
                        chunks = []
                        nread = 0
                        while nread < 65536:
                            try:
                                chunk = sock.recv(min(8192, 65536 - nread))
                            except socket.timeout:
                                break
                            if not chunk:
                                break
                            chunks.append(chunk)
                            nread += len(chunk)
                        reply = b"".join(chunks)
                        response_bytes += len(reply)
                        if reply.startswith(b"HTTP/"):
                            http_responses += 1
                            parts = reply.split(b" ", 2)
                            if len(parts) > 1:
                                code = parts[1].decode("ascii", "replace")
                                statuses[code] = statuses.get(code, 0) + 1
                except OSError as exc:
                    errors += 1
                    log.write(f"CLIENT_IO_ERROR input={sent + 1} {exc!r}\n")
                if sent and sent % 500 == 0:
                    log.write(f"PROGRESS inputs={sent} response_bytes={response_bytes} http_responses={http_responses} io_errors={errors}\n")
            elapsed = time.monotonic() - campaign_start
            log.write(f"SUMMARY inputs={sent} response_bytes={response_bytes} http_responses={http_responses} statuses={statuses} io_errors={errors} elapsed={elapsed:.3f}\n")
            if sent == 0 or http_responses == 0:
                raise RuntimeError("no request/HTTP response activity observed")
            if proc.poll() is not None:
                raise RuntimeError(f"nginx exited during campaign with {proc.returncode}")
        finally:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        raise SystemExit(1)

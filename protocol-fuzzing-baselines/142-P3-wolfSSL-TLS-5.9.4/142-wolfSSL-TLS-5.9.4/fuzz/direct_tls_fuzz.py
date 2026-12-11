#!/usr/bin/env python3
"""Send captured TLS 1.2 ClientHello records to a real loopback server."""

import argparse
import collections
import json
import random
import socket
import time
from pathlib import Path


def recv_exact(sock, size):
    chunks = []
    remaining = size
    while remaining:
        chunk = sock.recv(remaining)
        if not chunk:
            break
        chunks.append(chunk)
        remaining -= len(chunk)
    return b"".join(chunks)


def mutate(seed, rng, iteration):
    data = bytearray(seed)
    if iteration % 4 == 0:
        return bytes(data)
    # Keep record and handshake length/type headers intact; mutate ClientHello
    # random, ciphers, extensions, and SNI bytes from the captured corpus.
    for _ in range(rng.randint(1, 4)):
        offset = rng.randrange(9, len(data))
        data[offset] ^= 1 << rng.randrange(8)
    return bytes(data)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=2443)
    parser.add_argument("--seconds", type=float, default=5)
    parser.add_argument("--seed", type=int, default=123)
    parser.add_argument("--corpus", default=str(Path(__file__).resolve().parents[1] / "seeds"))
    parser.add_argument("--log", required=True)
    parser.add_argument("--summary-only", action="store_true")
    args = parser.parse_args()
    corpus = sorted(Path(args.corpus).glob("*.tls"))
    seeds = [p.read_bytes() for p in corpus]
    if not seeds:
        raise SystemExit("no TLS ClientHello seed files found")

    rng = random.Random(args.seed)
    deadline = time.monotonic() + args.seconds
    counts = {"requests": 0, "responses": 0, "handshake_records": 0,
              "alerts": 0, "timeouts": 0, "connection_errors": 0,
              "response_bytes": 0}
    shapes = collections.Counter()
    error_streak = 0
    with open(args.log, "w", encoding="utf-8") as log:
        while time.monotonic() < deadline:
            packet = mutate(seeds[counts["requests"] % len(seeds)], rng,
                            counts["requests"] + 1)
            counts["requests"] += 1
            content_type = None
            record_size = 0
            try:
                with socket.create_connection((args.host, args.port), timeout=1) as sock:
                    error_streak = 0
                    sock.settimeout(0.5)
                    sock.sendall(packet)
                    header = recv_exact(sock, 5)
                    if len(header) == 5:
                        record_size = int.from_bytes(header[3:5], "big")
                        body = recv_exact(sock, record_size)
                        if len(body) == record_size:
                            content_type = header[0]
                            counts["responses"] += 1
                            counts["response_bytes"] += 5 + len(body)
                            if content_type == 22:
                                counts["handshake_records"] += 1
                            elif content_type == 21:
                                counts["alerts"] += 1
                            shapes[f"{content_type}:{record_size}"] += 1
                if not args.summary_only:
                    log.write(json.dumps({"request": counts["requests"],
                                          "response_type": content_type,
                                          "record_bytes": record_size}) + "\n")
                    log.flush()
            except socket.timeout:
                counts["timeouts"] += 1
            except OSError as exc:
                counts["connection_errors"] += 1
                error_streak += 1
                if args.summary_only:
                    log.write(json.dumps({"request": counts["requests"],
                                          "event": "connection_error",
                                          "error": str(exc)}) + "\n")
                    log.flush()
                if error_streak >= 10:
                    break

    summary = {**counts, "seconds": args.seconds, "seed": args.seed,
               "corpus_files": len(corpus), "response_shapes": dict(shapes)}
    print(json.dumps(summary, sort_keys=True))
    with open(args.log + ".summary.json", "w", encoding="utf-8") as out:
        json.dump(summary, out, indent=2, sort_keys=True)
    if counts["requests"] == 0 or counts["handshake_records"] == 0:
        raise SystemExit("LibreSSL service produced no TLS handshake response records")


if __name__ == "__main__":
    main()

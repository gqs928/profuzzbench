#!/usr/bin/env python3
"""Send corpus-derived SNMP mutations to a live Net-SNMP agent over UDP."""
import argparse
import random
import socket
import time
from pathlib import Path


def mutate(data: bytes, rng: random.Random) -> bytes:
    b = bytearray(data)
    if not b or rng.randrange(5) == 0:
        return data
    for _ in range(1 + rng.randrange(3)):
        op = rng.randrange(3)
        if op == 0 and b:
            i = rng.randrange(len(b))
            b[i] ^= 1 << rng.randrange(8)
        elif op == 1 and len(b) < 1472:
            b.insert(rng.randrange(len(b) + 1), rng.randrange(256))
        elif len(b) > 1:
            del b[rng.randrange(len(b))]
    return bytes(b)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("corpus", type=Path)
    ap.add_argument("--duration", type=int, required=True)
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--port", type=int, default=1161)
    ap.add_argument("--label", default="smoke")
    args = ap.parse_args()
    seed_paths = [p for p in sorted(args.corpus.iterdir()) if p.is_file()]
    seeds = [p.read_bytes() for p in seed_paths]
    if not seeds:
        raise SystemExit("empty seed corpus")
    rng = random.Random(args.seed)
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.settimeout(0.04)
    addr = ("127.0.0.1", args.port)
    deadline = time.monotonic() + args.duration
    sent = responses = timeouts = errors = 0
    valid_seed_responses = 0
    while time.monotonic() < deadline:
        base = seeds[rng.randrange(len(seeds))]
        packet = mutate(base, rng)
        # Retain deterministic live transactions throughout mutation traffic.
        is_baseline = sent % 20 == 0
        if is_baseline:
            packet = next(data for path, data in zip(seed_paths, seeds) if path.name == "v2c-get.ber")
        try:
            sock.sendto(packet, addr)
            sent += 1
            try:
                response, _ = sock.recvfrom(65535)
                responses += 1
                if is_baseline and response:
                    valid_seed_responses += 1
            except socket.timeout:
                timeouts += 1
        except OSError:
            errors += 1
    sock.close()
    print(f"label={args.label} duration_seconds={args.duration} seed={args.seed}")
    print(f"packets_sent={sent} responses={responses} baseline_responses={valid_seed_responses} timeouts={timeouts} socket_errors={errors}")
    return 0 if sent and valid_seed_responses else 1


if __name__ == "__main__":
    raise SystemExit(main())

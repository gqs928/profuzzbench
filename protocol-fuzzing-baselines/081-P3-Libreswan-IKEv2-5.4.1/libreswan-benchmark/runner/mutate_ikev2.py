#!/usr/bin/env python3
"""Deterministically mutate an IKEv2 SA_INIT seed body, preserving its header."""
import argparse
import hashlib
import json
from pathlib import Path
import random

MAX_PACKET = 10_000
IKE_HEADER_SIZE = 28


def mutate(seed: bytes, rng: random.Random) -> tuple[bytes, list[dict[str, int | str]]]:
    if len(seed) < IKE_HEADER_SIZE:
        raise ValueError("seed is shorter than the IKE header")
    header = bytearray(seed[:IKE_HEADER_SIZE])
    body = bytearray(seed[IKE_HEADER_SIZE:])
    operations: list[dict[str, int | str]] = []
    for _ in range(rng.randint(1, 8)):
        choices = ["set", "xor", "insert"]
        if body:
            choices.extend(("delete", "repeat", "swap"))
        op = rng.choice(choices)
        if op == "set" and body:
            at = rng.randrange(len(body))
            body[at] = rng.randrange(256)
            operations.append({"operation": op, "offset": at, "length": 1})
        elif op == "xor" and body:
            i = rng.randrange(len(body))
            body[i] ^= 1 << rng.randrange(8)
            operations.append({"operation": op, "offset": i, "length": 1})
        elif op == "insert" and len(body) < MAX_PACKET - IKE_HEADER_SIZE:
            size = rng.randint(1, min(16, MAX_PACKET - IKE_HEADER_SIZE - len(body)))
            at = rng.randrange(len(body) + 1)
            body[at:at] = rng.randbytes(size)
            operations.append({"operation": op, "offset": at, "length": size})
        elif op == "delete" and body:
            at = rng.randrange(len(body))
            size = rng.randint(1, min(16, len(body) - at))
            del body[at : at + size]
            operations.append({"operation": op, "offset": at, "length": size})
        elif op == "repeat" and body:
            at = rng.randrange(len(body))
            room = MAX_PACKET - IKE_HEADER_SIZE - len(body)
            if room > 0:
                size = min(rng.randint(1, 16), len(body), room)
                body[at : at + size] = body[at : at + size] * 2
                operations.append({"operation": op, "offset": at, "length": size})
        elif op == "swap" and len(body) > 1:
            a, b = rng.sample(range(len(body)), 2)
            body[a], body[b] = body[b], body[a]
            operations.append({"operation": op, "offset": a, "length": 1, "second_offset": b})
    header[24:28] = (IKE_HEADER_SIZE + len(body)).to_bytes(4, "big")
    return bytes(header + body), operations


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("seed_dir", type=Path)
    ap.add_argument("random_seed", type=int)
    ap.add_argument("iteration", type=int)
    ap.add_argument("output", type=Path)
    ap.add_argument("--metadata-output", type=Path, required=True)
    args = ap.parse_args()
    seeds = sorted(args.seed_dir.glob("*.bin"))
    if not seeds:
        raise SystemExit("no .bin seeds found")
    rng = random.Random(f"libreswan-ikev2-mutator-v1:{args.random_seed}:{args.iteration}")
    seed_path = rng.choice(seeds)
    seed = seed_path.read_bytes()
    packet, operations = mutate(seed, rng)
    args.output.write_bytes(packet)
    args.metadata_output.write_text(json.dumps({
        "mutator_version": 1,
        "campaign_seed": args.random_seed,
        "iteration": args.iteration,
        "source_seed": seed_path.name,
        "source_seed_sha256": hashlib.sha256(seed).hexdigest(),
        "packet_sha256": hashlib.sha256(packet).hexdigest(),
        "packet_bytes": len(packet),
        "ike_total_length": int.from_bytes(packet[24:28], "big"),
        "ike_next_payload": packet[16],
        "ike_version": packet[17],
        "ike_exchange_type": packet[18],
        "ike_flags": packet[19],
        "operations": operations,
    }, indent=2) + "\n")


if __name__ == "__main__":
    main()

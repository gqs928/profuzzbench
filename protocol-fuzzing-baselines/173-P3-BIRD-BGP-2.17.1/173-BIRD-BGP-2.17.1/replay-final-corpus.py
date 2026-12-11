#!/usr/bin/env python3
"""Replay AFLNet's final BGP samples against a fresh BIRD process per sample."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import socket
import subprocess
import sys
import time


def parse_bgp_types(data: bytes) -> list[int]:
    types: list[int] = []
    pos = 0
    while pos + 19 <= len(data):
        if data[pos : pos + 16] != b"\xff" * 16:
            break
        length = int.from_bytes(data[pos + 16 : pos + 18], "big")
        if length < 19 or pos + length > len(data):
            break
        types.append(data[pos + 18])
        pos += length
    return types


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--package-root", type=Path, required=True)
    ap.add_argument("--formal-dir", type=Path, required=True)
    ap.add_argument("--output", type=Path, required=True)
    args = ap.parse_args()

    root = args.package_root.resolve()
    formal = args.formal_dir.resolve()
    out = args.output.resolve()
    if out.exists() and any(out.iterdir()):
        ap.error(f"output directory must be absent or empty: {out}")
    out.mkdir(parents=True, exist_ok=True)

    candidates = []
    for dirname in ("replayable-queue", "replayable-new-ipsm-paths"):
        d = formal / "fuzz" / dirname
        if d.is_dir():
            candidates.extend(sorted(p for p in d.iterdir() if p.is_file()))
    by_hash: dict[str, Path] = {}
    for path in candidates:
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        by_hash.setdefault(digest, path)
    samples = sorted(by_hash.items(), key=lambda item: (item[1].name, item[0]))
    if not samples:
        print("no final replayable corpus samples found", file=sys.stderr)
        return 2

    results = []
    for index, (digest, sample) in enumerate(samples, 1):
        server_dir = out / f"server-{index:03d}"
        env = os.environ.copy()
        env["RUN_DIR"] = str(server_dir)
        started = time.time()
        start = subprocess.run(
            ["bash", str(root / "start-bird.sh")],
            cwd=root,
            env=env,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            timeout=10,
        )
        result = {
            "index": index,
            "sample": sample.name,
            "sha256": digest,
            "input_bytes": sample.stat().st_size,
            "fresh_server": True,
            "server_start_exit": start.returncode,
            "server_start_output": start.stdout.strip(),
            "client_connected": False,
            "bytes_sent": 0,
            "reply_bytes": 0,
            "reply_bgp_types": [],
            "exchange_error": None,
        }
        try:
            if start.returncode == 0:
                with socket.create_connection(("127.0.0.1", 179), timeout=2.0) as client:
                    result["client_connected"] = True
                    client.settimeout(0.5)
                    data = sample.read_bytes()
                    client.sendall(data)
                    result["bytes_sent"] = len(data)
                    replies = bytearray()
                    while len(replies) < 65536:
                        try:
                            chunk = client.recv(8192)
                        except socket.timeout:
                            break
                        if not chunk:
                            break
                        replies.extend(chunk)
                    result["reply_bytes"] = len(replies)
                    result["reply_bgp_types"] = parse_bgp_types(bytes(replies))
        except Exception as exc:  # retain per-sample delivery failures as evidence
            result["exchange_error"] = f"{type(exc).__name__}: {exc}"
        finally:
            stop = subprocess.run(
                ["bash", str(root / "stop-bird.sh")],
                cwd=root,
                env=env,
                text=True,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                timeout=10,
            )
            result["server_stop_exit"] = stop.returncode
            result["elapsed_seconds"] = round(time.time() - started, 3)
        results.append(result)

    report = {
        "target": "BIRD 2.17.1 BGP peer on loopback TCP/179",
        "replay_method": "one new BIRD process per unique final AFLNet sample; send sample bytes over TCP and record BGP replies",
        "formal_directory": str(formal),
        "unique_samples": len(samples),
        "successful_deliveries": sum(
            r["client_connected"] and r["bytes_sent"] == r["input_bytes"] for r in results
        ),
        "samples_with_replies": sum(r["reply_bytes"] > 0 for r in results),
        "results": results,
    }
    (out / "final-queue-replay.json").write_text(json.dumps(report, indent=2) + "\n")
    (out / "replay-command.txt").write_text(
        "python3 replay-final-corpus.py --package-root PACKAGE --formal-dir FORMAL --output REPLAY\n"
    )
    print(json.dumps({k: report[k] for k in ("unique_samples", "successful_deliveries", "samples_with_replies")}, indent=2))
    return 0 if report["successful_deliveries"] == report["unique_samples"] else 1


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Replay Couchbase binary-protocol samples with an authenticated bucket reset."""
from __future__ import annotations

import json
import os
import struct
import sys
import time
from pathlib import Path

import couchbase_client as cb

MAX_BYTES = 64 * 1024 * 1024
TIMEOUT = float(os.environ.get("COUCHBASE_REPLAY_TIMEOUT", "6"))


def raw_frames(data: bytes) -> list[bytes]:
    frames: list[bytes] = []
    pos = 0
    while pos < len(data):
        if len(data) - pos < 24 or data[pos] != 0x80:
            frames.append(data[pos:])
            break
        key_len = int.from_bytes(data[pos + 2:pos + 4], "big")
        extras_len = data[pos + 4]
        body_len = int.from_bytes(data[pos + 8:pos + 12], "big")
        if body_len > MAX_BYTES or key_len + extras_len > body_len:
            frames.append(data[pos:])
            break
        end = pos + 24 + body_len
        if end > len(data):
            frames.append(data[pos:])
            break
        frames.append(data[pos:end])
        pos = end
    return frames


def kl_frames(data: bytes) -> list[bytes]:
    frames: list[bytes] = []
    pos = 0
    while pos < len(data):
        if len(data) - pos < 4:
            raise ValueError("truncated little-endian replay frame length")
        size = struct.unpack_from("<I", data, pos)[0]
        pos += 4
        if size == 0 or size > MAX_BYTES or pos + size > len(data):
            raise ValueError(f"invalid replay frame length: {size}")
        frames.append(data[pos:pos + size])
        pos += size
    return frames


def read_response(sock, limit: int = MAX_BYTES) -> tuple[int, int, int, bytes]:
    header = cb.read_exact(sock, 24)
    if header[0] != 0x81:
        raise ValueError(f"unexpected response magic 0x{header[0]:02x}")
    opcode = header[1]
    key_len = int.from_bytes(header[2:4], "big")
    status = int.from_bytes(header[6:8], "big")
    body_size = int.from_bytes(header[8:12], "big")
    if body_size > limit:
        raise ValueError(f"response body too large: {body_size}")
    body = cb.read_exact(sock, body_size)
    return opcode, key_len, status, body


def recv_request_responses(sock, request_opcode: int) -> list[dict[str, int]]:
    result: list[dict[str, int]] = []
    for _ in range(10000):
        opcode, key_len, status, body = read_response(sock)
        result.append({"opcode": opcode, "status": status, "response_bytes": 24 + len(body)})
        # STAT has a variable number of key/value response packets and ends
        # with an empty response packet for the same opcode.
        if request_opcode != 0x10 or (key_len == 0 and len(body) == 0):
            return result
    raise ValueError("STAT returned more than 10,000 response packets")


def probe() -> bool:
    try:
        with cb.connect():
            return True
    except (OSError, EOFError, RuntimeError, ValueError, TimeoutError):
        return False


def replay_one(path: Path, mode: str, out: Path, index: int) -> dict[str, object]:
    data = path.read_bytes()
    row: dict[str, object] = {
        "sample": path.name, "mode": mode, "bytes": len(data), "requests": 0,
        "sent": 0, "responses": 0, "error_replies": 0, "events": [],
    }
    if len(data) > MAX_BYTES:
        row["events"] = [{"size_limit": MAX_BYTES}]
        row["target_alive_after_sample"] = probe()
        return row
    try:
        frames = raw_frames(data) if mode == "raw" else kl_frames(data)
        row["requests"] = len(frames)
        cb.flush_bucket()
        import socket
        with socket.create_connection((cb.HOST, cb.PORT), timeout=TIMEOUT) as sock:
            sock.settimeout(TIMEOUT)
            for request_index, frame in enumerate(frames, 1):
                try:
                    opcode = frame[1] if len(frame) > 1 else -1
                    sock.sendall(frame)
                    row["sent"] = int(row["sent"]) + 1
                    replies = recv_request_responses(sock, opcode)
                    row["responses"] = int(row["responses"]) + len(replies)
                    row["error_replies"] = int(row["error_replies"]) + sum(r["status"] != 0 for r in replies)
                except (OSError, EOFError, ValueError, TimeoutError) as exc:
                    row["events"].append({"request": request_index, "error": repr(exc)})  # type: ignore[union-attr]
                    break
    except (OSError, EOFError, RuntimeError, ValueError, TimeoutError) as exc:
        row["events"].append({"session_error": repr(exc)})  # type: ignore[union-attr]
    row["target_alive_after_sample"] = probe()
    row["log"] = f"{index:05d}-{mode}-{path.name[:100]}.json"
    (out / str(row["log"])).write_text(json.dumps(row, indent=2) + "\n", encoding="utf-8")
    return row


def main() -> int:
    if len(sys.argv) not in (3, 4):
        print("usage: replay_queue.py CAMPAIGN_DIR OUTDIR [MAX_PER_DIRECTORY]", file=sys.stderr)
        return 2
    campaign, out = Path(sys.argv[1]), Path(sys.argv[2])
    maximum = int(sys.argv[3]) if len(sys.argv) == 4 else 10000
    if not 1 <= maximum <= 10000:
        raise ValueError("MAX_PER_DIRECTORY must be between 1 and 10000")
    if TIMEOUT < 0.1 or TIMEOUT > 60:
        raise ValueError("COUCHBASE_REPLAY_TIMEOUT must be between 0.1 and 60 seconds")
    out.mkdir(parents=True, exist_ok=True)
    if any(out.iterdir()):
        raise RuntimeError(f"replay output directory is not empty: {out}")
    rows: list[dict[str, object]] = []
    discovered: dict[str, int] = {}
    omitted: dict[str, int] = {}
    for directory, mode in (("queue", "raw"), ("replayable-queue", "kl"), ("replayable-new-ipsm-paths", "kl")):
        source = campaign / directory
        samples = sorted(p for p in source.iterdir() if p.is_file() and (p.name.startswith("id:") or p.suffix == ".raw")) if source.is_dir() else []
        discovered[directory] = len(samples)
        omitted[directory] = max(0, len(samples) - maximum)
        for sample in samples[:maximum]:
            rows.append(replay_one(sample, mode, out, len(rows) + 1))
    summary = {
        "target": "Couchbase Server 8.0.3 Data Service, Memcached binary KV protocol",
        "feedback": "AFLNet black-box response-state feedback; no source coverage",
        "target_reset": "ephemeral bucket flushed over authenticated Couchbase REST management API before every sample; one persistent single-node Couchbase process; a fresh binary-protocol TCP client socket per sample",
        "timeout_seconds": TIMEOUT,
        "samples_discovered_by_directory": discovered,
        "samples_omitted_by_directory": omitted,
        "samples": len(rows),
        "sent": sum(int(row.get("sent", 0)) for row in rows),
        "responses": sum(int(row.get("responses", 0)) for row in rows),
        "error_replies": sum(int(row.get("error_replies", 0)) for row in rows),
        "samples_with_events": sum(bool(row.get("events")) for row in rows),
        "target_alive_after_samples": sum(row.get("target_alive_after_sample") is True for row in rows),
        "rows": rows,
    }
    (out / "replay-summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    total_omitted = sum(omitted.values())
    print(f"Replay: {len(rows)} samples; {summary['sent']} requests sent; {summary['responses']} replies; omitted={total_omitted}")
    return 1 if total_omitted or not rows else 0


if __name__ == "__main__":
    raise SystemExit(main())

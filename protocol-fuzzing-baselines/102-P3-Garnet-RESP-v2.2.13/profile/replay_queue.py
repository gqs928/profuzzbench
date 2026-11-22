#!/usr/bin/env python3
"""Replay AFLNet RESP queues against a fresh Garnet process per sample."""
from __future__ import annotations

import json
import os
import signal
import socket
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from protocol_smoke import HOST, PORT, RESPReader

STARTER = os.environ.get("GARNET_STARTER", "/opt/garnet/profile/start-garnet.sh")
MAX_BYTES = 4 * 1024 * 1024
REPLAY_TIMEOUT_SECONDS = float(os.environ.get("GARNET_REPLAY_TIMEOUT", "1.5"))


def line_end(data: bytes, pos: int) -> int | None:
    end = data.find(b"\r\n", pos)
    return None if end < 0 else end + 2


def parse_frame(data: bytes, pos: int, depth: int = 0) -> int | None:
    if depth > 64 or pos >= len(data):
        return None
    marker = data[pos:pos + 1]
    pos += 1
    if marker not in (b"$", b"!", b"=", b"*", b"%", b"~", b"|", b">", b"+", b"-", b":", b",", b"#", b"_", b"("):
        end = line_end(data, pos - 1)
        return end
    end = line_end(data, pos)
    if end is None:
        return None
    if marker in (b"+", b"-", b":", b",", b"#", b"_", b"("):
        return end
    value = data[pos:end - 2]
    if value == b"?":
        return None
    try:
        length = int(value)
    except ValueError:
        return None
    pos = end
    if marker in (b"$", b"!", b"="):
        return end if length < 0 else (pos + length + 2 if pos + length + 2 <= len(data) and data[pos + length:pos + length + 2] == b"\r\n" else None)
    if length < 0:
        return end
    children = length * (2 if marker in (b"%", b"|") else 1)
    if children > 100000:
        return None
    for _ in range(children):
        pos = parse_frame(data, pos, depth + 1)  # type: ignore[assignment]
        if pos is None:
            return None
    return pos


def raw_requests(data: bytes) -> list[bytes]:
    frames: list[bytes] = []
    pos = 0
    while pos < len(data):
        end = parse_frame(data, pos)
        if end is None or end <= pos:
            frames.append(data[pos:])
            break
        frames.append(data[pos:end])
        pos = end
    return frames


def kl_requests(data: bytes) -> list[bytes]:
    result: list[bytes] = []
    pos = 0
    while pos < len(data):
        if len(data) - pos < 4:
            raise ValueError("truncated little-endian request length")
        size = struct.unpack_from("<I", data, pos)[0]
        pos += 4
        if size == 0 or size > MAX_BYTES or pos + size > len(data):
            raise ValueError(f"invalid AFLNet replayable frame length: {size}")
        result.append(data[pos:pos + size])
        pos += size
    return result


def stop(proc: subprocess.Popen[bytes]) -> int:
    if proc.poll() is None:
        proc.send_signal(signal.SIGINT)
        try:
            return proc.wait(timeout=10)
        except subprocess.TimeoutExpired:
            proc.terminate()
            try:
                return proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
    return proc.wait(timeout=5)


def replay_one(path: Path, mode: str, out: Path, index: int) -> dict[str, object]:
    raw = path.read_bytes()
    if len(raw) > MAX_BYTES:
        return {"sample": path.name, "mode": mode, "bytes": len(raw), "event": "size_limit"}
    requests = raw_requests(raw) if mode == "raw" else kl_requests(raw)
    tag = f"{index:05d}-{mode}-{path.name[:100]}"
    log_path = out / f"{tag}.log"
    row: dict[str, object] = {"sample": path.name, "mode": mode, "bytes": len(raw), "requests": len(requests), "sent": 0, "responses": 0, "response_bytes": 0, "error_replies": 0, "events": []}
    with tempfile.TemporaryDirectory(prefix="garnet-replay-") as data_dir, log_path.open("wb") as log:
        env = dict(os.environ, GARNET_DATA_DIR=data_dir)
        proc = subprocess.Popen(["/bin/bash", STARTER], stdout=log, stderr=subprocess.STDOUT, env=env)
        try:
            deadline = time.monotonic() + 45
            sock: socket.socket | None = None
            while time.monotonic() < deadline:
                if proc.poll() is not None:
                    raise RuntimeError(f"Garnet exited on startup with {proc.returncode}")
                try:
                    sock = socket.create_connection((HOST, PORT), timeout=0.25)
                    break
                except OSError:
                    time.sleep(0.05)
            if sock is None:
                raise TimeoutError("Garnet listener did not become ready")
            sock.settimeout(REPLAY_TIMEOUT_SECONDS)
            reader = RESPReader(sock)
            for request_index, request in enumerate(requests, 1):
                try:
                    sock.sendall(request)
                    row["sent"] = int(row["sent"]) + 1
                except OSError as exc:
                    row["events"].append({"request": request_index, "send_error": repr(exc)})  # type: ignore[union-attr]
                    break
                try:
                    response = reader.frame()
                    row["responses"] = int(row["responses"]) + 1
                    row["response_bytes"] = int(row["response_bytes"]) + len(response)
                    if response.startswith(b"-"):
                        row["error_replies"] = int(row["error_replies"]) + 1
                except (OSError, EOFError, ValueError, TimeoutError) as exc:
                    row["events"].append({"request": request_index, "receive_error": repr(exc)})  # type: ignore[union-attr]
                    break
            sock.close()
            row["server_alive_after_sample"] = proc.poll() is None
        except (OSError, RuntimeError, TimeoutError) as exc:
            row["events"].append({"session_error": repr(exc)})  # type: ignore[union-attr]
        finally:
            row["server_exit_code_after_stop"] = stop(proc)
            row["log"] = log_path.name
    return row


def main() -> int:
    if len(sys.argv) not in (3, 4):
        print("usage: replay_queue.py CAMPAIGN_DIR OUTDIR [MAX_PER_DIRECTORY]", file=sys.stderr)
        return 2
    campaign, out = Path(sys.argv[1]), Path(sys.argv[2])
    maximum = int(sys.argv[3]) if len(sys.argv) == 4 else 3000
    if not 1 <= maximum <= 10000:
        raise ValueError("MAX_PER_DIRECTORY must be between 1 and 10000")
    out.mkdir(parents=True, exist_ok=True)
    if any(out.iterdir()):
        raise RuntimeError(f"replay output directory is not empty: {out}")
    rows: list[dict[str, object]] = []
    index = 0
    discovered: dict[str, int] = {}
    for directory, mode in (("queue", "raw"), ("replayable-queue", "kl"), ("replayable-new-ipsm-paths", "kl")):
        source = campaign / directory
        samples = sorted(
            p for p in source.iterdir()
            if p.is_file() and (p.name.startswith("id:") or p.suffix == ".raw")
        ) if source.is_dir() else []
        discovered[directory] = len(samples)
        for sample in samples[:maximum]:
            index += 1
            rows.append(replay_one(sample, mode, out, index))
    omitted = {name: count - min(count, maximum) for name, count in discovered.items() if count > maximum}
    summary = {
        "target": "Garnet v2.2.13",
        "feedback": "AFLNet black-box response-state feedback; no source coverage",
        "reset": "fresh Garnet process and private temporary data directory per input",
        "max_per_directory": maximum,
        "samples_discovered_by_directory": discovered,
        "samples_omitted_by_directory": omitted,
        "samples": len(rows),
        "sent": sum(int(row.get("sent", 0)) for row in rows),
        "responses": sum(int(row.get("responses", 0)) for row in rows),
        "error_replies": sum(int(row.get("error_replies", 0)) for row in rows),
        "samples_with_events": sum(bool(row.get("events")) for row in rows),
        "rows": rows,
    }
    (out / "replay-summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"PASS: {len(rows)} samples; {summary['sent']} requests sent; {summary['responses']} replies")
    return 1 if omitted or not rows else 0


if __name__ == "__main__":
    raise SystemExit(main())

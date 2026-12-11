#!/usr/bin/env python3
"""Replay AFLNet's length-prefixed crash sequences and record SSH availability."""
import json
import argparse
import pathlib
import socket
import subprocess
import time

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("aflnet_out", nargs="?", type=pathlib.Path,
                    default=pathlib.Path("/results/netconf-30m"))
ROOT = parser.parse_args().aflnet_out
CRASH_DIR = ROOT / "replayable-crashes"
PROBE = "/opt/benchmark/netconf-ready-check"
RECOVER = "/opt/benchmark/server-recover.sh"
RECOVERY_LOG_DIR = ROOT / "crash-triage-recovery"
MAX_MESSAGE_BYTES = 16 * 1024 * 1024
RESPONSE_IDLE_SECONDS = 0.25
RESPONSE_LIMIT_SECONDS = 2.0


def healthy():
    for attempt in range(3):
        result = subprocess.run(
            [PROBE, "--once"], stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL, check=False,
        )
        if result.returncode == 0:
            return True
        if attempt < 2:
            time.sleep(0.2)
    return False


def recover():
    RECOVERY_LOG_DIR.mkdir(parents=True, exist_ok=True)
    result = subprocess.run(
        [RECOVER, str(RECOVERY_LOG_DIR)], stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL, check=False,
    )
    return result.returncode == 0


def decode_messages(path):
    """Decode save_kl_messages_to_file(..., replay_enabled=1) output."""
    data = path.read_bytes()
    messages = []
    offset = 0
    while offset < len(data):
        if len(data) - offset < 4:
            raise ValueError(f"truncated message length at offset {offset}")
        size = int.from_bytes(data[offset:offset + 4], "little")
        offset += 4
        if not size or size > MAX_MESSAGE_BYTES:
            raise ValueError(f"invalid message length {size} at offset {offset - 4}")
        end = offset + size
        if end > len(data):
            raise ValueError(f"message length {size} exceeds file at offset {offset - 4}")
        messages.append(data[offset:end])
        offset = end
    if not messages:
        raise ValueError("empty replayable crash sequence")
    return messages


def drain_response(sock):
    received = 0
    deadline = time.monotonic() + RESPONSE_LIMIT_SECONDS
    while time.monotonic() < deadline:
        sock.settimeout(min(RESPONSE_IDLE_SECONDS, deadline - time.monotonic()))
        try:
            chunk = sock.recv(65536)
        except socket.timeout:
            break
        if not chunk:
            return received, "peer_closed"
        received += len(chunk)
    return received, "quiet"


def send_candidate(path):
    messages = decode_messages(path)
    result = {"message_count": len(messages), "messages_sent": 0,
              "response_bytes": 0, "send_error": None, "peer_closed": False}
    try:
        with socket.create_connection(("127.0.0.1", 1830), timeout=4) as sock:
            for index, message in enumerate(messages, 1):
                try:
                    sock.sendall(message)
                    result["messages_sent"] += 1
                    byte_count, outcome = drain_response(sock)
                    result["response_bytes"] += byte_count
                    if outcome == "peer_closed":
                        result["peer_closed"] = True
                        break
                except OSError as exc:
                    result["send_error"] = {
                        "message_index": index,
                        "error": type(exc).__name__,
                    }
                    break
        result["status"] = "sent" if result["messages_sent"] == len(messages) else "incomplete"
    except OSError as exc:
        result["status"] = "connect_error"
        result["send_error"] = {"message_index": 0, "error": type(exc).__name__}
    return result


def main():
    candidates = sorted(p for p in CRASH_DIR.glob("id:*") if p.is_file())
    report = {
        "candidate_count": len(candidates),
        "trials_per_candidate": 3,
        "total_trials": 0,
        "connect_failures": 0,
        "post_test_unavailable": 0,
        "recoveries": 0,
        "recovery_failures": 0,
        "candidates": [],
    }
    for path in candidates:
        item = {"candidate": path.name, "bytes": path.stat().st_size,
                "format": "AFLNet length-prefixed message sequence", "trials": []}
        for trial in range(1, 4):
            report["total_trials"] += 1
            if not healthy():
                report["recoveries"] += 1
                if not recover():
                    report["recovery_failures"] += 1
            outcome = send_candidate(path)
            if outcome["status"] != "sent":
                report["connect_failures"] += 1
            time.sleep(0.35)
            available = healthy()
            if not available:
                report["post_test_unavailable"] += 1
                report["recoveries"] += 1
                if not recover():
                    report["recovery_failures"] += 1
            item["trials"].append({
                "trial": trial,
                "replay": outcome,
                "ssh_available_after_test": available,
            })
        item["outage_reproduced"] = any(
            not trial["ssh_available_after_test"] for trial in item["trials"]
        )
        report["candidates"].append(item)
        (ROOT / "crash-triage.json").write_text(
            json.dumps(report, indent=2, sort_keys=True) + "\n", encoding="utf-8"
        )
    report["unconfirmed_candidates"] = sum(
        not item["outage_reproduced"] for item in report["candidates"]
    )
    report["reproduced_candidates"] = sum(
        item["outage_reproduced"] for item in report["candidates"]
    )
    (ROOT / "crash-triage.json").write_text(
        json.dumps(report, indent=2, sort_keys=True) + "\n", encoding="utf-8"
    )
    print(json.dumps({k: v for k, v in report.items() if k != "candidates"}, indent=2))


if __name__ == "__main__":
    main()

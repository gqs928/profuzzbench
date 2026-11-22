#!/usr/bin/env python3
"""Replay AFLNet hang candidates against fresh Valkey processes."""
from __future__ import annotations

import json
import os
import sys
from collections import Counter
from pathlib import Path

from replay_queue import replay_one


def main() -> int:
    if len(sys.argv) != 3:
        print("usage: triage_hangs.py CANDIDATE_DIR OUTDIR", file=sys.stderr)
        return 2
    source, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    if any(out.iterdir()):
        raise RuntimeError(f"hang triage directory is not empty: {out}")
    candidates = sorted(p for p in source.iterdir() if p.is_file() and not p.name.startswith("."))
    rows = []
    for index, path in enumerate(candidates, 1):
        row = replay_one(path, "kl", out, index)
        row["candidate_kind"] = "AFLNet replayable-hangs"
        errors = [str(event.get("receive_error", event.get("session_error", "")))
                  for event in row.get("events", [])]
        if not errors:
            classification = "response_received"
        elif any("timed out" in error.lower() for error in errors):
            classification = "no_response_within_replay_timeout"
        elif any("connection reset" in error.lower() or "eoferror" in error.lower() for error in errors):
            classification = "connection_closed_or_reset"
        else:
            classification = "other_replay_event"
        row["triage_classification"] = classification
        rows.append(row)
    summary = {
        "target": "Valkey 9.1.3",
        "feedback": "AFLNet black-box response-state; no source coverage",
        "replay_timeout_seconds": float(os.environ.get("VALKEY_REPLAY_TIMEOUT", "1.5")),
        "fresh_process_per_candidate": True,
        "candidate_count": len(candidates),
        "classifications": dict(Counter(row["triage_classification"] for row in rows)),
        "server_not_alive_after_sample": sum(row.get("server_alive_after_sample") is False for row in rows),
        "session_errors": sum("session_error" in row for row in rows),
        "rows": rows,
    }
    (out / "hang-triage-summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: v for k, v in summary.items() if k != "rows"}, ensure_ascii=False))
    return 1 if summary["session_errors"] else 0


if __name__ == "__main__":
    raise SystemExit(main())

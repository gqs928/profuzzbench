#!/usr/bin/env python3
"""Gate a pre-campaign replay on target-compatible stateful OPC UA seeds."""
from __future__ import annotations

import csv
import json
import sys
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 3:
        print("usage: validate_replay.py SEED-INDEX.tsv pre-seed.json", file=sys.stderr)
        return 2

    index_path, replay_path = map(Path, sys.argv[1:])
    with index_path.open(encoding="utf-8", newline="") as stream:
        classes = {row["name"]: row["class"] for row in csv.DictReader(stream, delimiter="\t")}
    report = json.loads(replay_path.read_text(encoding="utf-8"))
    failures: list[str] = []
    if report.get("samples_found") != len(classes):
        failures.append(f"expected {len(classes)} samples, found {report.get('samples_found')}")
    if report.get("samples_replayed") != len(classes):
        failures.append(f"only {report.get('samples_replayed')} samples were replayed")
    if report.get("samples_omitted", 0) != 0:
        failures.append(f"{report.get('samples_omitted')} samples were omitted")
    if report.get("infra_failures", 0) != 0:
        failures.append(f"{report.get('infra_failures')} replay infrastructure failures")

    seen: set[str] = set()
    for row in report.get("rows", []):
        name = Path(row.get("sample", "")).name
        seed_class = classes.get(name)
        if seed_class is None:
            failures.append(f"replay returned an unindexed sample: {name}")
            continue
        seen.add(name)
        if not row.get("target_alive_after_send", False):
            failures.append(f"target exited or could not be checked after {name}")
        event = row.get("event")
        if seed_class in {"valid_live_seed", "stateful_fixture"}:
            frame_types = [frame.get("type") for frame in row.get("response_frames", []) if frame.get("complete")]
            expected = {"01-hello.raw": ["ACK"], "02-hello-opn.raw": ["ACK", "OPN"],
                        "03-close-channel.raw": ["ACK", "OPN"]}.get(name, ["ACK", "OPN", "MSG"])
            if any(frame.get("type") == "ERR" for frame in row.get("response_frames", [])):
                failures.append(f"target-compatible seed {name} elicited an ERR response")
            if frame_types[:len(expected)] != expected:
                failures.append(f"target-compatible seed {name} returned frames {frame_types}, expected prefix {expected}")
            if event in {"connect_or_io_error", "no_response"}:
                failures.append(f"target-compatible seed {name} produced {event}")
        if seed_class == "parser_fixture" and event in {"connect_or_io_error", "target_exit"}:
            failures.append(f"parser fixture {name} caused {event}")
    missing = set(classes) - seen
    if missing:
        failures.append("missing replay rows: " + ", ".join(sorted(missing)))

    if failures:
        print("pre-seed replay gate: FAIL")
        for failure in failures:
            print(f"- {failure}")
        return 1

    counts = report.get("event_counts", {})
    print("pre-seed replay gate: PASS")
    print(f"samples={len(seen)} responses={counts.get('response', 0)} parser_fixture_events={sum(1 for row in report['rows'] if classes[Path(row['sample']).name] == 'parser_fixture')}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

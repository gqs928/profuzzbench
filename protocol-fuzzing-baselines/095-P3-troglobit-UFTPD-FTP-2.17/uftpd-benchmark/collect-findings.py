#!/usr/bin/env python3
"""Extract exact AFLNet queue inputs that reproduced sanitizer/signal exits."""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
from collections import defaultdict
from pathlib import Path

SUMMARY = re.compile(r"SUMMARY: AddressSanitizer: ([^\n]+)")
FRAME = re.compile(r"    #\d+ 0x[0-9a-f]+ in ([^\n]+)")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("replay_json", type=Path)
    parser.add_argument("queue_dir", type=Path)
    parser.add_argument("out_dir", type=Path)
    args = parser.parse_args()

    data = json.loads(args.replay_json.read_text(encoding="utf-8"))
    args.out_dir.mkdir(parents=True, exist_ok=True)
    findings = []
    groups: dict[tuple, list[str]] = defaultdict(list)
    lsan_index = 0
    signal_index = 0
    for case in data["cases"]:
        if not case.get("target_crash"):
            continue
        source_name = case["name"]
        source = args.queue_dir / source_name
        raw = source.read_bytes()
        log = case.get("target_log", "")
        summary_match = SUMMARY.search(log)
        frames = FRAME.findall(log)
        sanitizer = bool(case.get("sanitizer_finding"))
        if sanitizer:
            lsan_index += 1
            name = f"lsan-{lsan_index:02d}.aflnet"
        else:
            signal_index += 1
            name = f"signal-{signal_index:02d}.aflnet"
        shutil.copyfile(source, args.out_dir / name)
        summary = summary_match.group(1) if summary_match else None
        signature = (summary, tuple(frames[:5]), case.get("target_exit_code"))
        groups[signature].append(name)
        findings.append({
            "reproducer": name,
            "source_queue_file": source_name,
            "sha256": hashlib.sha256(raw).hexdigest(),
            "size": len(raw),
            "kind": "LeakSanitizer" if sanitizer else "abnormal process exit",
            "target_exit_code": case.get("target_exit_code"),
            "asan_summary": summary,
            "top_frames": frames[:8],
            "reply_codes": case.get("reply_codes"),
            "transport_error": case.get("transport_error"),
            "data_endpoint_setup_errors": case.get("data_endpoint_setup_errors", []),
        })

    group_records = []
    for (summary, frames, exit_code), names in groups.items():
        group_records.append({
            "count": len(names),
            "asan_summary": summary,
            "top_frames": list(frames),
            "target_exit_code": exit_code,
            "reproducers": names,
        })
    manifest = {
        "format": "AFLNet little-endian uint32 length-prefixed TCP message stream",
        "campaign_queue": str(args.queue_dir),
        "input_count": data.get("input_count"),
        "abnormal_exit_count": len(findings),
        "leak_sanitizer_count": lsan_index,
        "other_signal_exit_count": signal_index,
        "unique_signature_count": len(group_records),
        "groups": group_records,
        "findings": findings,
    }
    (args.out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(json.dumps({key: value for key, value in manifest.items() if key not in {"findings", "groups"}}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
import json
import re
import sys
from pathlib import Path

log_path, requested, exit_code, output_path = sys.argv[1:]
log = Path(log_path).read_text(errors="replace")

def last(pattern):
    matches = re.findall(pattern, log, re.MULTILINE)
    return matches[-1] if matches else None

done = last(r"Done (\d+) runs in ([0-9.]+) second\(s\)")
stats = {}
for name in ("number_of_executed_units", "average_exec_per_sec", "new_units_added", "slowest_unit_time_sec", "peak_rss_mb"):
    value = last(rf"stat::{name}:\s*([^\s]+)")
    if value is not None:
        stats[name] = value
coverage = last(r"DONE\s+cov:\s*(\d+)\s+ft:\s*(\d+)\s+corp:\s*(\d+)/([0-9.]+)([KMG]?)b")
direct = last(r"DIRECT_SIP_METRICS packets_sent=(\d+) parsed_requests=(\d+) responses_sent=(\d+) replies_received=(\d+)")
result = {
    "target": "PJSIP 2.17 loopback UDP transport and production SIP parser",
    "requested_seconds": int(requested),
    "exit_code": int(exit_code),
    "libfuzzer": {
        "runs": int(done[0]) if done else None,
        "engine_seconds": float(done[1]) if done else None,
        "final_cov": int(coverage[0]) if coverage else None,
        "final_ft": int(coverage[1]) if coverage else None,
        "corpus_files": int(coverage[2]) if coverage else None,
        "corpus_bytes": (int(float(coverage[3]) * {"": 1, "K": 1024, "M": 1024**2, "G": 1024**3}[coverage[4]]) if coverage else None),
        **stats,
    },
    "direct_sip": {
        "packets_sent": int(direct[0]) if direct else None,
        "parsed_requests": int(direct[1]) if direct else None,
        "responses_sent": int(direct[2]) if direct else None,
        "replies_received": int(direct[3]) if direct else None,
    },
    "diagnostics": {
        "asan_errors": len(re.findall(r"ERROR: AddressSanitizer", log)),
        "ubsan_errors": len(re.findall(r"runtime error:", log)),
        "libfuzzer_crash_or_timeout_artifacts": len(re.findall(r"Test unit written to", log)),
    },
}
Path(output_path).write_text(json.dumps(result, indent=2) + "\n")

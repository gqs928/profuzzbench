#!/usr/bin/env python3
import json
import re
import sys
from pathlib import Path

log_path, target_metrics_path, findings_path, requested, exit_code, output_path = sys.argv[1:]
log = Path(log_path).read_text(errors="replace")
target = json.loads(Path(target_metrics_path).read_text())
findings = json.loads(Path(findings_path).read_text()) if Path(findings_path).exists() else []

def last(pattern):
    values = re.findall(pattern, log, re.MULTILINE)
    return values[-1] if values else None

done = last(r"Done (\d+) runs in ([0-9.]+) second\(s\)")
cov = last(r"DONE\s+cov:\s*(\d+)\s+ft:\s*(\d+)\s+corp:\s*(\d+)/([0-9.]+)([KMG]?)b")
stats = {}
for key in ("number_of_executed_units", "average_exec_per_sec", "new_units_added", "peak_rss_mb"):
    value = last(rf"stat::{key}:\s*([^\s]+)")
    if value is not None:
        stats[key] = value
result = {
    "target": "Impacket 0.13.1 SMB2 TCP service and production request parser",
    "requested_seconds": int(requested),
    "exit_code": int(exit_code),
    "libfuzzer": {
        "executions": int(done[0]) if done else None,
        "engine_seconds": float(done[1]) if done else None,
        "cov": int(cov[0]) if cov else None,
        "ft": int(cov[1]) if cov else None,
        "corpus_files": int(cov[2]) if cov else None,
        **stats,
    },
    "direct_smb": target,
    "preserved_target_findings": findings,
    "finding_summary": {
        "unique_exception_signatures": len(findings),
        "total_occurrences": sum(item.get("occurrences", 0) for item in findings),
    },
    "diagnostics": {
        "uncaught_tracebacks": len(re.findall(r"^Traceback \(most recent call last\):", log, re.MULTILINE)),
        "libfuzzer_artifacts": len(re.findall(r"Test unit written to", log)),
        "sanitizer_callback_compatibility_warnings": len(re.findall(r'WARNING: Failed to find function "__sanitizer_', log)),
    },
}
Path(output_path).write_text(json.dumps(result, indent=2) + "\n")

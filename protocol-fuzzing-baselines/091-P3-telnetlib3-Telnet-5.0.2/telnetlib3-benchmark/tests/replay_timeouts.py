#!/usr/bin/env python3
"""Recheck libFuzzer timeout artifacts in ordinary in-process mode."""
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("artifacts", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--timeout", type=int, default=10,
                        help="same per-input timeout as the formal campaign")
    parser.add_argument("--process-timeout", type=int, default=20)
    args = parser.parse_args()
    paths = sorted(p for p in args.artifacts.glob("timeout-*") if p.is_file())
    rows = []
    for path in paths:
        payload = path.read_bytes()
        row = {"name": path.name, "bytes": len(payload),
               "sha256": hashlib.sha256(payload).hexdigest()}
        with tempfile.TemporaryDirectory(prefix="telnetlib3-timeout-replay-") as tmp:
            tmpdir = Path(tmp)
            corpus = tmpdir / "corpus"
            artifacts = tmpdir / "artifacts"
            corpus.mkdir()
            artifacts.mkdir()
            shutil.copyfile(path, corpus / "case.bin")
            command = [sys.executable, "/work/tests/fuzz_target.py",
                       f"-timeout={args.timeout}", "-runs=1", "-print_final_stats=1",
                       f"-artifact_prefix={artifacts}/", str(corpus)]
            started = time.monotonic()
            try:
                result = subprocess.run(command, stdout=subprocess.PIPE,
                                        stderr=subprocess.STDOUT, text=True,
                                        timeout=args.process_timeout, check=False,
                                        env=os.environ.copy())
                text = result.stdout
                row.update({"exit_code": result.returncode,
                            "duration_seconds": round(time.monotonic() - started, 3)})
                if result.returncode == 70 and "ERROR: libFuzzer: timeout" in text:
                    row["classification"] = "reproduced_timeout"
                elif result.returncode == 0:
                    row["classification"] = "not_reproduced_within_threshold"
                else:
                    row["classification"] = "other_nonzero_exit"
                row["output_tail"] = "\n".join(text.splitlines()[-18:])
            except subprocess.TimeoutExpired as exc:
                row.update({"classification": "replay_process_timeout",
                            "duration_seconds": round(time.monotonic() - started, 3)})
                output = exc.stdout or ""
                if isinstance(output, bytes):
                    output = output.decode("utf-8", errors="replace")
                row["output_tail"] = "\n".join(output.splitlines()[-18:])
        rows.append(row)
    counts = {}
    for row in rows:
        counts[row["classification"]] = counts.get(row["classification"], 0) + 1
    result = {"target": "telnetlib3 5.0.2 standard Atheris in-process replay",
              "artifact_count": len(paths), "timeout_seconds": args.timeout,
              "classifications": counts, "cases": rows}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: v for k, v in result.items() if k != "cases"}, indent=2))
    if any(row["classification"] in {"other_nonzero_exit", "replay_process_timeout"}
           for row in rows):
        raise SystemExit(1)


if __name__ == "__main__":
    main()

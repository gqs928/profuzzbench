#!/usr/bin/env python3
"""Run each fixed RFB seed once through the built upstream fuzz target."""
import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path


def main():
    if len(sys.argv) != 4:
        raise SystemExit("usage: seed-smoke.py FUZZ_SERVER SEED_DIR OUTPUT_JSON")
    target, seed_dir, output = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    rows = []
    for line in (seed_dir / "SHA256SUMS").read_text(encoding="ascii").splitlines():
        digest, name = line.split(maxsplit=1)
        name = name.lstrip("* ")
        path = seed_dir / name
        payload = path.read_bytes()
        actual_hash = hashlib.sha256(payload).hexdigest()
        row = {"name": name, "sha256": actual_hash, "bytes": len(payload)}
        if actual_hash != digest:
            row.update({"passed": False, "error": "seed hash mismatch"})
            rows.append(row)
            continue
        started = time.monotonic()
        try:
            result = subprocess.run(
                [str(target), "-runs=1", "-timeout=10", "-rss_limit_mb=2048", str(path)],
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
                timeout=15,
                check=False,
            )
            row.update({
                "exit_code": result.returncode,
                "duration_seconds": round(time.monotonic() - started, 3),
                "passed": result.returncode == 0,
                "output_tail": "\n".join(result.stdout.splitlines()[-8:]),
            })
        except subprocess.TimeoutExpired as exc:
            row.update({"passed": False, "error": "preflight process exceeded 15 seconds"})
            if exc.stdout:
                row["output_tail"] = exc.stdout[-2000:]
        rows.append(row)
    result = {"target": str(target), "seed_count": len(rows),
              "passed_count": sum(bool(row.get("passed")) for row in rows),
              "passed": bool(rows) and all(row.get("passed") for row in rows),
              "cases": rows}
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: result[k] for k in ("target", "seed_count", "passed_count", "passed")}, indent=2))
    if not result["passed"]:
        raise SystemExit("one or more RFB seeds failed the target preflight")


if __name__ == "__main__":
    main()

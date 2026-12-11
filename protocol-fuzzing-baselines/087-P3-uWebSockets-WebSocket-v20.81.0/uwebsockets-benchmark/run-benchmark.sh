#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
DURATION=${1:-1800}
NAME=${2:-formal-30m}
SEED=${FUZZ_SEED:-1}
[[ "$DURATION" =~ ^[0-9]+$ ]] || { echo 'duration must be integer seconds' >&2; exit 2; }
[[ "$SEED" =~ ^[0-9]+$ ]] || { echo 'seed must be a non-negative integer' >&2; exit 2; }
OUT=${RUN_OUTDIR:-"$ROOT/results/$NAME"}
[[ ! -e "$OUT" || -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output exists and is non-empty: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
cp build/build-lock.txt build/binaries.sha256 "$OUT/"
python3 - "$ROOT" "$OUT/corpus" <<'PY'
import hashlib
import json
import pathlib
import shutil
import sys

root = pathlib.Path(sys.argv[1])
out = pathlib.Path(sys.argv[2])
seed_dir = root / "seeds"
entries = json.loads((root / "seeds-manifest.json").read_text())["seeds"]
expected = {entry["file"] for entry in entries}
actual = {path.name for path in seed_dir.iterdir() if path.is_file()}
if actual != expected:
    raise SystemExit(f"seed files differ from manifest: extra={sorted(actual-expected)} missing={sorted(expected-actual)}")
for entry in entries:
    src = seed_dir / entry["file"]
    if hashlib.sha256(src.read_bytes()).hexdigest() != entry["sha256"]:
        raise SystemExit(f"seed SHA-256 mismatch: {src.name}")
    shutil.copy2(src, out / src.name)
print(f"verified and copied exactly {len(entries)} manifest seeds")
PY
printf 'requested_duration_seconds=%s\nseed_count=%s\ntarget=uWebSockets v20.81.0 upstream fuzzing/WebSocket.cpp\n' \
  "$DURATION" "$(find "$OUT/corpus" -type f | wc -l)" > "$OUT/run-parameters.txt"
printf 'seed=%s\n' "$SEED" >> "$OUT/run-parameters.txt"
set +e
build/bin/WebSocket "$OUT/corpus" -seed="$SEED" -max_total_time="$DURATION" -max_len=65536 \
  -timeout=10 -rss_limit_mb=4096 -print_final_stats=1 \
  -artifact_prefix="$OUT/artifacts/" > "$OUT/fuzzer.log" 2>&1
status=$?
set -e
printf '%s\n' "$status" > "$OUT/exit-code.txt"
if [[ "$status" -ne 0 ]]; then exit "$status"; fi
grep -E '^(stat::number_of_executed_units|stat::average_exec_per_sec|stat::new_units_added|stat::slowest_unit_time_sec|stat::peak_rss_mb):' "$OUT/fuzzer.log" > "$OUT/fuzzer-summary.txt" || true
printf 'run_exit_status=0\n' > "$OUT/ACCEPTANCE.txt"

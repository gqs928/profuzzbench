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
export PYTHONPATH="$ROOT/build/source/websockets-17.4/src"
mkdir -p "$OUT/corpus" "$OUT/artifacts"
build/venv/bin/python prepare-seeds.py --verify --report "$OUT/seed-corpus-at-start.tsv"
cp seeds-manifest.json source-lock.json "$OUT/"
cp build/build-lock.txt build/binaries.sha256 "$OUT/"
while IFS= read -r seed; do cp "seeds/$seed" "$OUT/corpus/"; done < <(build/venv/bin/python -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
seed_count=$(find "$OUT/corpus" -maxdepth 1 -type f | wc -l)
[[ "$seed_count" -eq 14 ]] || { echo "unexpected initial corpus size: $seed_count" >&2; exit 72; }
printf 'requested_duration_seconds=%s\nseed_count=%s\ntarget=websockets 17.4 Frame.parse(mask=True)\nfuzzer=Atheris 3.1.0 (libFuzzer engine, Python bytecode instrumentation)\n' \
  "$DURATION" "$seed_count" > "$OUT/run-parameters.txt"
printf 'seed=%s\n' "$SEED" >> "$OUT/run-parameters.txt"
set +e
PYTHONPATH="$ROOT/build/source/websockets-17.4/src" build/venv/bin/python harness/fuzz_frames.py "$OUT/corpus" -seed="$SEED" -max_total_time="$DURATION" \
  -max_len=1048576 -timeout=10 -rss_limit_mb=4096 -print_final_stats=1 \
  -artifact_prefix="$OUT/artifacts/" > "$OUT/fuzzer.log" 2>&1
status=$?
set -e
printf '%s\n' "$status" > "$OUT/exit-code.txt"
if [[ "$status" -ne 0 ]]; then exit "$status"; fi
build/venv/bin/python prepare-seeds.py --verify
grep -E '^(stat::number_of_executed_units|stat::average_exec_per_sec|stat::new_units_added|stat::slowest_unit_time_sec|stat::peak_rss_mb):' "$OUT/fuzzer.log" > "$OUT/fuzzer-summary.txt" || true
printf 'run_exit_status=0\n' > "$OUT/ACCEPTANCE.txt"

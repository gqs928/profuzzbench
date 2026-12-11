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
python3 prepare-seeds.py --verify --report "$OUT/seed-corpus-at-start.tsv"
cp seeds-manifest.json "$OUT/"
cp build/build-lock.txt build/binaries.sha256 "$OUT/"
while IFS= read -r seed; do cp "seeds/$seed" "$OUT/corpus/"; done < <(python3 -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
seed_count=$(find "$OUT/corpus" -maxdepth 1 -type f ! -name 'seeds-manifest.json' | wc -l)
[[ "$seed_count" -eq 12 ]] || { echo "unexpected initial corpus size: $seed_count" >&2; exit 72; }
printf 'requested_duration_seconds=%s\nseed_count=%s\ntarget=WebSocket++ 0.8.2 hybi13 server processor\n' \
  "$DURATION" "$seed_count" > "$OUT/run-parameters.txt"
printf 'seed=%s\n' "$SEED" >> "$OUT/run-parameters.txt"
set +e
build/bin/fuzz_hybi13 "$OUT/corpus" -seed="$SEED" -max_total_time="$DURATION" -max_len=65536 \
  -timeout=10 -rss_limit_mb=4096 -print_final_stats=1 \
  -artifact_prefix="$OUT/artifacts/" > "$OUT/fuzzer.log" 2>&1
status=$?
set -e
printf '%s\n' "$status" > "$OUT/exit-code.txt"
if [[ "$status" -ne 0 ]]; then exit "$status"; fi
python3 prepare-seeds.py --verify
grep -E '^(stat::number_of_executed_units|stat::average_exec_per_sec|stat::new_units_added|stat::slowest_unit_time_sec|stat::peak_rss_mb):' "$OUT/fuzzer.log" > "$OUT/fuzzer-summary.txt" || true
printf 'run_exit_status=0\n' > "$OUT/ACCEPTANCE.txt"

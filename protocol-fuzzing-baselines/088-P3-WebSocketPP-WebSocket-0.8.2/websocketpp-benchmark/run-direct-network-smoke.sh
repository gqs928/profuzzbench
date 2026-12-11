#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
OUT=${1:?usage: ./run-direct-network-smoke.sh OUTDIR [SECONDS]}
DURATION=${2:-5}
[[ "$DURATION" =~ ^[0-9]+$ ]] || { echo 'duration must be an integer' >&2; exit 2; }
FUZZER="$ROOT/build/direct-network/fuzz_hybi13_network"
[[ -x "$FUZZER" ]] || { echo 'run ./build-direct-network.sh first' >&2; exit 2; }
[[ ! -e "$OUT" || -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || {
  echo "output directory must be empty: $OUT" >&2; exit 2;
}
mkdir -p "$OUT/corpus" "$OUT/artifacts"
python3 prepare-seeds.py --verify --report "$OUT/seed-corpus-at-start.tsv"
while IFS= read -r seed; do cp "seeds/$seed" "$OUT/corpus/"; done \
  < <(python3 -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
{
  echo 'target=WebSocket++ 0.8.2 network server'
  echo 'transport=loopback TCP'
  echo "requested_seconds=$DURATION"
} > "$OUT/run-parameters.txt"
set +e
"$FUZZER" "$OUT/corpus" -seed=1 -max_total_time="$DURATION" -timeout=2 \
  -rss_limit_mb=2048 -print_final_stats=1 -artifact_prefix="$OUT/artifacts/" \
  > "$OUT/run.log" 2>&1
status=$?
set -e
printf '%s\n' "$status" > "$OUT/exit-code"
if [[ "$status" -ne 0 ]]; then exit "$status"; fi
grep -Eq '^DIRECT_PROTOCOL_STATS .*upgrades=[1-9][0-9]* .*messages=[1-9][0-9]*$' "$OUT/run.log" || {
  echo 'short run did not complete a WebSocket Upgrade and message exchange' >&2; exit 70;
}
grep -Eq 'stat::number_of_executed_units: [1-9][0-9]*' "$OUT/run.log" || {
  echo 'fuzzer reported no completed executions' >&2; exit 71;
}
echo 'loopback TCP WebSocket Upgrade and message exchange observed; fuzz executions completed.'

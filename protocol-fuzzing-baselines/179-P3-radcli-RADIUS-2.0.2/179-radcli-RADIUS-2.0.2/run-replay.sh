#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CORPUS=${1:?corpus directory required}
OUT=${2:?replay output directory required}
mkdir -p "$OUT"
python3 "$ROOT/radius-agent.py" > "$OUT/agent.log" 2>&1 &
AGENT_PID=$!
trap 'kill "$AGENT_PID" 2>/dev/null || true; wait "$AGENT_PID" 2>/dev/null || true' EXIT
sleep 0.2
: > "$OUT/tally.tsv"
count=0
for file in "$CORPUS"/*; do
  [[ -f "$file" ]] || continue
  "$ROOT/build/radcli-client-fuzzer" -runs=1 -timeout=5 "$file" > "$OUT/$(basename "$file").log" 2>&1
  printf '%s\tPASS\n' "$(basename "$file")" >> "$OUT/tally.tsv"
  count=$((count + 1))
done
(( count > 0 )) || { echo "empty replay corpus: $CORPUS" >&2; exit 2; }
printf 'files=%s\npassed=%s\nfailed=0\n' "$count" "$count" > "$OUT/summary.txt"

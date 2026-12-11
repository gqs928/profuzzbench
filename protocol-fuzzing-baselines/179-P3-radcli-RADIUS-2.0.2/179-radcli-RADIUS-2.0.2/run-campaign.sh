#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${RUN_OUTDIR:-"$ROOT/results/$LABEL"}
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
cp "$ROOT"/seeds/*.bin "$OUT/corpus/"
printf 'requested_seconds=%s\nlabel=%s\nprotocol=RADIUS Access-Request/Access-Accept over UDP/18121\ntarget=radcli 2.0.2 client API\nfeedback=Clang trace-pc-guard + ASan\n' "$DURATION" "$LABEL" > "$OUT/run-parameters.txt"
python3 "$ROOT/radius-agent.py" > "$OUT/agent.log" 2>&1 &
AGENT_PID=$!
trap 'kill "$AGENT_PID" 2>/dev/null || true; wait "$AGENT_PID" 2>/dev/null || true' EXIT
sleep 0.2
"$ROOT/build/radcli-client-fuzzer" -max_total_time="$DURATION" -seed="${ENTRY_SEED:-3}" -timeout=5 \
  -max_len=230 -print_final_stats=1 -artifact_prefix="$OUT/artifacts/" \
  "$OUT/corpus" > "$OUT/fuzzer.log" 2>&1

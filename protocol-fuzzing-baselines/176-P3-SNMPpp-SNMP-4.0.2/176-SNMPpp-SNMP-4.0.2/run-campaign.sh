#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${RUN_OUTDIR:-"$ROOT/results/$LABEL"}
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/artifacts" "$OUT/corpus"
cp "$ROOT"/seeds/*.bin "$OUT/corpus/"
BIN=${FUZZER_BIN:-$ROOT/build/bin/snmp-client-fuzzer}
"$BIN" -max_total_time="$DURATION" -seed="${ENTRY_SEED:-3}" -timeout=2 -max_len=1500 \
  -use_value_profile=1 -print_final_stats=1 -artifact_prefix="$OUT/artifacts/" \
  "$OUT/corpus" > "$OUT/fuzzer.log" 2>&1

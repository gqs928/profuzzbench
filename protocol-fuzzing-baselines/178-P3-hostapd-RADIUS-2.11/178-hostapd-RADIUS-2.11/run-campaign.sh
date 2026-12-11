#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${RUN_OUTDIR:-"$ROOT/results/$LABEL"}
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
cp "$ROOT"/seeds/*.bin "$OUT/corpus/"
"${FUZZER_BIN:-$ROOT/build/bin/hostapd-radius-fuzzer}" \
  -max_total_time="$DURATION" -seed="${ENTRY_SEED:-3}" -timeout=2 -max_len=4096 -print_final_stats=1 \
  -artifact_prefix="$OUT/artifacts/" "$OUT/corpus" > "$OUT/fuzzer.log" 2>&1

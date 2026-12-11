#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${RUN_OUTDIR:-"$ROOT/results/$LABEL"}
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
cp "$ROOT"/seeds/*.bin "$OUT/corpus/"
printf 'requested_seconds=%s\nlabel=%s\nprotocol=Kafka producer and consumer APIs against librdkafka mock cluster\nfeedback=Clang SanitizerCoverage + ASan\n' "$DURATION" "$LABEL" > "$OUT/run-parameters.txt"
"$ROOT/build/librdkafka-client-fuzzer" -max_total_time="$DURATION" -seed="${ENTRY_SEED:-3}" -timeout=5 \
  -max_len=1024 -print_final_stats=1 -artifact_prefix="$OUT/artifacts/" \
  "$OUT/corpus" 2>&1 | tee "$OUT/fuzzer.log"
mkdir -p "$OUT/final-corpus"
for input in "$OUT/corpus"/*; do
  [[ -f "$input" ]] && cp "$input" "$OUT/final-corpus/"
done

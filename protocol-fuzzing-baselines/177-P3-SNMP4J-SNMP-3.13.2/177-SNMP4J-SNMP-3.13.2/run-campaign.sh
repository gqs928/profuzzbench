#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${RUN_OUTDIR:-"$ROOT/results/$LABEL"}
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
cp "$ROOT"/seeds/*.bin "$OUT/corpus/"
java -cp "$ROOT/tools/jazzer_standalone.jar:$ROOT/build/classes:$ROOT/source/snmp4j-3.13.2.jar" \
  com.code_intelligence.jazzer.Jazzer \
  --target_class=Snmp4jClientHarness -max_total_time="$DURATION" -seed="${ENTRY_SEED:-3}" -timeout=2 \
  -use_value_profile=1 -artifact_prefix="$OUT/artifacts/" "$OUT/corpus" \
  > "$OUT/fuzzer.log" 2>&1

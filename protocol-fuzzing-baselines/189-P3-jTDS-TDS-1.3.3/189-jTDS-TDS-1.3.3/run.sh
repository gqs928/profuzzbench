#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
if [[ ! -f "$ROOT/build/classes/net/sourceforge/jtds/jdbc/JtdsResponseFuzz.class" ]]; then echo "run ./build.sh first" >&2; exit 66; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
cp -- "$ROOT"/seeds/jtds/* "$OUTDIR/corpus/" || exit 73
printf 'target=189\nmode=jTDS 1.3.3 in-process TDS response/token parser\nduration_seconds=%s\nseed=%s\nstarted_utc=%s\nseed_count=%s\njazzer_version=0.30.0\n' \
 "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "$(find "$ROOT/seeds/jtds" -type f | wc -l)" > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
set +e
java -cp "$ROOT/tools/jazzer_standalone-0.30.0.jar:$ROOT/build/classes:$ROOT/tools/jcifs-1.3.17.jar" \
  com.code_intelligence.jazzer.Jazzer --target_class=net.sourceforge.jtds.jdbc.JtdsResponseFuzz \
  -max_total_time="$DURATION" -seed="$SEED" -timeout=5 -max_len=4096 \
  -rss_limit_mb=4096 -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/corpus" \
  2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

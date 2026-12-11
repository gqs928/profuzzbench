#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
FUZZER="$ROOT/build/freetds-tokens-fuzz"
if [[ ! -x "$FUZZER" ]]; then "$ROOT/build.sh" || exit $?; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
cp -nR "$ROOT/seeds/freetds/." "$OUTDIR/corpus/" 2>/dev/null || true
printf 'target=188\nmode=FreeTDS 1.5.22 in-process TDS token parser\nduration_seconds=%s\nseed=%s\nseed_forwarding=libFuzzer -seed\nstarted_utc=%s\nknown_findings=the formal campaign counted 22 OOM events and retained 24 unique OOM samples; this bounded run may reproduce a finding\n' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
set +e
ASAN_OPTIONS="${ASAN_OPTIONS:-detect_leaks=1:allocator_may_return_null=1}" \
  "$FUZZER" -fork=1 -max_total_time="$DURATION" -seed="$SEED" \
  -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/corpus" 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

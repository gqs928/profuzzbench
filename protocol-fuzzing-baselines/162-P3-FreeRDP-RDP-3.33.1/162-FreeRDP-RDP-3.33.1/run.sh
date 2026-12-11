#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
if [[ ! -x "$ROOT/work/build-shared/Testing/TestFuzzCoreClient" ]]; then echo "fuzzer is missing; build this package first" >&2; exit 66; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
shopt -s nullglob
seed_files=("$ROOT"/seeds/*.bin)
if (( ${#seed_files[@]} == 0 )); then echo "no seed files found in $ROOT/seeds" >&2; exit 66; fi
cp -- "${seed_files[@]}" "$OUTDIR/corpus/" || exit 73
printf 'target=162
mode=FreeRDP client-side parser profile; each fuzz input crosses controlled loopback TCP before the production parser calls
duration_seconds=%s
seed=%s
started_utc=%s
seed_count=%s
' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "${#seed_files[@]}" > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
set +e
export LD_LIBRARY_PATH="$ROOT/work/build-shared/libfreerdp:$ROOT/work/build-shared/winpr/libwinpr:$ROOT/work/build-shared/client/common:$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
export WLOG_LEVEL=OFF
export FREERDP_DIRECT_TCP=1
"$ROOT/work/build-shared/Testing/TestFuzzCoreClient" "$OUTDIR/corpus" -- \
  -max_total_time="$DURATION" -seed="$SEED" -max_len=65536 -timeout=5 \
  -rss_limit_mb=2048 -artifact_prefix="$OUTDIR/artifacts/" -print_final_stats=1 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
if [[ ! -x "$ROOT/work/rdesktop-mcs-fuzzer" ]]; then echo "fuzzer is missing; build this package first" >&2; exit 66; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
shopt -s nullglob
seed_files=("$ROOT"/seeds/*.ber)
if (( ${#seed_files[@]} == 0 )); then echo "no seed files found in $ROOT/seeds" >&2; exit 66; fi
cp -- "${seed_files[@]}" "$OUTDIR/corpus/" || exit 73
printf 'target=163
  mode=rdesktop client MCS BER connection-response parser; fuzzed server response bytes sent by a controlled loopback TCP peer and read by the target iso_recv transport callback
duration_seconds=%s
seed=%s
started_utc=%s
seed_count=%s
' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "${#seed_files[@]}" > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
set +e
RDESKTOP_DIRECT_TCP=1 "$ROOT/work/rdesktop-mcs-fuzzer" "$OUTDIR/corpus" -- \
  -max_total_time="$DURATION" -seed="$SEED" -max_len=65536 -timeout=5 \
  -rss_limit_mb=2048 -artifact_prefix="$OUTDIR/artifacts/" -print_final_stats=1 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"
DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then
  echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64
fi
FUZZER="$ROOT/fuzz/ssh2_client_fuzzer"
SEED_DIR="$ROOT/seeds/initial"
if [[ ! -x "$FUZZER" ]]; then echo "fuzzer is missing: $FUZZER; build it with ./fuzz/build.sh" >&2; exit 66; fi
if [[ ! -d "$SEED_DIR" ]]; then echo "seed directory is missing: $SEED_DIR" >&2; exit 66; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
{
  printf 'target=160
mode=libFuzzer in-process SSH client handshake over a socketpair; no listener; fork mode preserves timeout accounting.
duration_seconds=%s
seed=%s
started_utc=%s
seed_corpus=%s
' \
    "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "$SEED_DIR"
} > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
set +e
"$FUZZER" "$OUTDIR/corpus" "$SEED_DIR" \
    -fork=1 \
        -max_total_time="$DURATION" -seed="$SEED" -timeout=5 -rss_limit_mb=2048 \
    -artifact_prefix="$OUTDIR/artifacts/" -print_final_stats=1 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

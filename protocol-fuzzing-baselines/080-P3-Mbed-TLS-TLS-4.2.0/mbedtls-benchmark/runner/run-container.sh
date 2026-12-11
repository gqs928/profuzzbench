#!/usr/bin/env bash
set -Eeuo pipefail

OUTDIR=${1:?usage: run-container.sh OUTDIR DURATION_SECONDS SEED}
DURATION=${2:?usage: run-container.sh OUTDIR DURATION_SECONDS SEED}
SEED=${3:?usage: run-container.sh OUTDIR DURATION_SECONDS SEED}
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || {
  echo "output directory must be empty: $OUTDIR" >&2
  exit 2
}
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts"
cp -a /opt/mbedtls/seeds/. "$OUTDIR/corpus/"
printf 'implementation=Mbed TLS 4.2.0\ntarget=upstream programs/fuzz/fuzz_server TLS parser\nbackend=LLVM libFuzzer with AddressSanitizer\nduration_seconds=%s\nseed=%s\nworkers=1\nexecution_model=in-process (no TCP listener)\n' \
  "$DURATION" "$SEED" > "$OUTDIR/run-parameters.txt"
date -u +%Y-%m-%dT%H:%M:%SZ > "$OUTDIR/start-utc.txt"
set +e
/opt/mbedtls/fuzz_server -seed="$SEED" -max_total_time="$DURATION" \
  -max_len=1048575 -timeout=1 -rss_limit_mb=2048 -print_final_stats=1 \
  -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/corpus/" \
  > "$OUTDIR/fuzzer.log" 2>&1
STATUS=$?
set -e
printf '%s\n' "$STATUS" > "$OUTDIR/exit-code.txt"
date -u +%Y-%m-%dT%H:%M:%SZ > "$OUTDIR/end-utc.txt"
exit "$STATUS"

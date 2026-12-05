#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then
  echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2
  exit 2
fi
OUTDIR=$1
DURATION=$2
SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
mkdir -p "$OUTDIR"
OUTDIR=$(cd -- "$OUTDIR" && pwd)
[[ -z $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit) ]] || {
  echo "output directory must be empty: $OUTDIR" >&2
  exit 2
}
record_parameters() {
  status=$?
  trap - EXIT
  printf 'requested_duration_seconds=%s\naflnet_seed=%s\ntarget=%s\n' \
    "$DURATION" "$SEED" "activemq-classic-stomp-benchmark" > "$OUTDIR/run-parameters.txt" 2>/dev/null || true
  exit "$status"
}
trap record_parameters EXIT
AFLNET_SEED=$SEED "$ROOT/fuzz.sh" "$OUTDIR" "$DURATION"

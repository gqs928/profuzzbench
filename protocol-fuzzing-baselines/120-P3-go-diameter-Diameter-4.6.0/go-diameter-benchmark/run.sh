#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR=$1; DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
OUTDIR=$(realpath -m -- "$OUTDIR")
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
IMAGE_TAG=${IMAGE_TAG:-codex-go-diameter-libfuzzer:4.6.0}
docker image inspect "$IMAGE_TAG" >/dev/null 2>&1 || { echo "missing image $IMAGE_TAG; run $ROOT/build.sh first" >&2; exit 2; }
RESULTS_ROOT=$(dirname -- "$OUTDIR")
LABEL=$(basename -- "$OUTDIR")
printf 'requested_seconds=%s\nrequested_seed=%s\nseed_behavior=The Go testing fuzz engine has no user-settable random-seed flag; SEED is recorded as a request and does not control its fuzz RNG.\n' "$DURATION" "$SEED" > "$OUTDIR/run-entry-parameters.txt"
RESULTS_ROOT="$RESULTS_ROOT" "$ROOT/run-host-campaign.sh" "$DURATION" "$LABEL"

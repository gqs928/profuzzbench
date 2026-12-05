#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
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
OUTDIR=$(CDPATH= cd -- "$OUTDIR" && pwd)
[[ -z $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit) ]] || {
  echo "output directory must be empty: $OUTDIR" >&2
  exit 2
}

OPENBGPD_OUT="$OUTDIR" AFLNET_SEED="$SEED" \
  "$ROOT/run-campaign.sh" "$DURATION" "$(basename "$OUTDIR")"

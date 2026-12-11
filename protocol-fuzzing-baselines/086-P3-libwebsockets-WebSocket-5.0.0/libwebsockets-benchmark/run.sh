#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR=$1; DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
[[ -x "$ROOT/build/bin/afl-fuzz" ]] || { echo "missing AFLNet build; run $ROOT/build.sh first" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
OUTDIR=$(realpath -m -- "$OUTDIR")
RUN_OUTDIR="$OUTDIR" AFLNET_REQUESTED_SEED="$SEED" "$ROOT/run-benchmark.sh" "$DURATION" "$(basename -- "$OUTDIR")"

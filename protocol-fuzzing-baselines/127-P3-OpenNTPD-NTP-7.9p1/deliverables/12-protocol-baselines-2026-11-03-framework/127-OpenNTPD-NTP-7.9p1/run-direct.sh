#!/usr/bin/env bash
set -Eeuo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUTDIR=$1
DURATION=$2
SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo 'duration and seed must be decimal values' >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
OUTDIR=$(realpath -m -- "$OUTDIR")
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
[[ -x "$ROOT/results/bin/openntpd-ntp-getmsg-udp-fuzzer" && -x "$ROOT/results/bin/openntpd-ntp-getmsg-udp-replay" ]] || "$ROOT/build.sh"
RESULTS_ROOT=$(dirname -- "$OUTDIR")
LABEL=$(basename -- "$OUTDIR")
RESULTS_ROOT="$RESULTS_ROOT" "$ROOT/run-direct-host-campaign.sh" "$DURATION" "$SEED" "$LABEL"

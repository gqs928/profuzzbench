#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: ./run.sh OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUT=$1; DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo 'duration and seed must be nonnegative integers (duration positive)' >&2; exit 2; }
[[ $OUT = /* ]] || OUT="$ROOT/$OUT"
OUT=$(realpath -m -- "$OUT")
[[ ! -e $OUT ]] || { echo "refusing to overwrite: $OUT" >&2; exit 2; }
mkdir -p "$OUT"
IMAGE=${IMAGE:-freeradius-tacacs-v4-development:2a193ce}
cleanup() { docker image rm "$IMAGE" >/dev/null 2>&1 || true; }
trap cleanup EXIT
bash "$ROOT/run-host-campaign.sh" "$DURATION" "$OUT" "$SEED"

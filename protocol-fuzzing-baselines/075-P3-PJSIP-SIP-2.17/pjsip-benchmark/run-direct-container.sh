#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 4 ]]; then
  echo "usage: $0 IMAGE OUTDIR DURATION_SECONDS SEED" >&2
  exit 2
fi
IMAGE=$1 OUTDIR=$2 DURATION=$3 SEED=$4
mkdir -p "$OUTDIR"
OUTDIR=$(realpath "$OUTDIR")
docker run --rm --network none --memory=3g --cpus=2 \
  -v "$OUTDIR:/results" "$IMAGE" "/results" "$DURATION" "$SEED"

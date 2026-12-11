#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR=$1; DURATION=$2; SEED=$3
IMAGE_TAG=${IMAGE_TAG:-codex-libreswan-5.4.1:run-entry-20261205}
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
OUTDIR=$(realpath -m -- "$OUTDIR")
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
docker image inspect "$IMAGE_TAG" >/dev/null 2>&1 || { echo "missing image $IMAGE_TAG; run $ROOT/build.sh first" >&2; exit 2; }
exec docker run --rm --network none --cap-add=NET_ADMIN --cap-add=NET_RAW \
  --cpus 1 --memory 2g -e HOST_UID="$(id -u)" -e HOST_GID="$(id -g)" \
  -v "$OUTDIR:/run-results" "$IMAGE_TAG" \
  bash /opt/benchmark/runner/run-ikev2.sh /run-results "$DURATION" "$SEED"

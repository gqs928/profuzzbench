#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 2 ]]; then
  echo "usage: $0 CORPUS_DIR RESULTS_DIR" >&2
  exit 2
fi
CORPUS=$(realpath -- "$1")
OUTDIR=$(realpath -m -- "$2")
IMAGE_TAG=${IMAGE_TAG:-codex-kerby-2.1.2:run-entry-20261205}
[[ -d $CORPUS ]] || { echo "corpus directory not found: $CORPUS" >&2; exit 2; }
[[ -n "$(find "$CORPUS" -type f -print -quit)" ]] || { echo "corpus is empty: $CORPUS" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
docker image inspect "$IMAGE_TAG" >/dev/null 2>&1 || { echo "missing image $IMAGE_TAG; run $ROOT/build.sh first" >&2; exit 2; }
HOSTLOG="${OUTDIR}.host-console.log"
set +e
docker run --rm --network none --cpus 1 --memory 3g \
  -v "$CORPUS:/run-corpus:ro" -v "$OUTDIR:/run-results" "$IMAGE_TAG" \
  sh /opt/benchmark/runner/replay-jazzer.sh /run-corpus /run-results \
  2>&1 | tee "$HOSTLOG"
status=${PIPESTATUS[0]}
set -e
cp "$HOSTLOG" "$OUTDIR/host-console.log"
exit "$status"

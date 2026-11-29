#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CORPUS=${1:-"$ROOT/results/formal-20261128-final/fuzz/replayable-queue"}
RUN=${RUN_DIR:-"$ROOT/results/replay-20261128"}
mkdir -p "$RUN"
if [[ -n $(find "$RUN" -mindepth 1 -maxdepth 1 -print -quit) ]]; then
  echo "result directory must be empty: $RUN" >&2
  exit 2
fi
mkdir -p "$RUN"
export RUN_DIR="$RUN"
shopt -s nullglob
inputs=("$CORPUS"/id:*)
if [[ ${#inputs[@]} -eq 0 ]]; then
  echo "no replayable corpus files found: $CORPUS" >&2
  exit 2
fi
trap 'bash "$ROOT/stop-bird.sh" || true' EXIT
count=0
for input in "${inputs[@]}"; do
  bash "$ROOT/reset-bird.sh"
  printf 'replay %s\n' "$(basename "$input")" | tee -a "$RUN/replay.log"
  set +e
  "$ROOT/tools/aflnet/aflnet-replay" "$input" BGP 179 250 250000 2>&1 | tee -a "$RUN/replay.log"
  status=${PIPESTATUS[0]}
  set -e
  if [[ "$status" -ne 0 ]]; then
    echo "$status" > "$RUN/exit-status.txt"
    exit "$status"
  fi
  count=$((count + 1))
done
echo "$count" > "$RUN/replay-count.txt"
echo 0 > "$RUN/exit-status.txt"
echo "replayed $count corpus files"

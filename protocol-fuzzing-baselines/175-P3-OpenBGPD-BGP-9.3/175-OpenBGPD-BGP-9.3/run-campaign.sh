#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${OPENBGPD_OUT:-"$ROOT/results/$LABEL"}
if [[ -e "$OUT" ]] && [[ -n $(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit) ]]; then
  echo "result directory must be empty: $OUT" >&2
  exit 2
fi
mkdir -p "$OUT"
export OPENBGPD_OUT="$OUT"
printf '%s\n' "requested_seconds=$DURATION" "label=$LABEL" "seed=${AFLNET_SEED:-3}" "protocol=BGP-4 over TCP/1179" "target=OpenBGPD 9.3" "feedback=black-box BGP response-state; no source coverage claim" > "$OUT/run-parameters.txt"
"$ROOT/run-in-netns.sh" "$ROOT/run-campaign-inner.sh" "$DURATION"

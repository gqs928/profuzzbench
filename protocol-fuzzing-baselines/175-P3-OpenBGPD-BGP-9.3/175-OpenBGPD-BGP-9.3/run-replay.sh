#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CORPUS=${1:?corpus directory required}
LABEL=${2:-replay-$(date -u +%Y%m%dT%H%M%SZ)}
OUT="$ROOT/results/$LABEL"
if [[ -e "$OUT" ]] && [[ -n $(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit) ]]; then
  echo "result directory must be empty: $OUT" >&2
  exit 2
fi
mkdir -p "$OUT"
export OPENBGPD_OUT="$OUT"
"$ROOT/run-in-netns.sh" "$ROOT/replay-inner.sh" "$CORPUS" "$OUT"

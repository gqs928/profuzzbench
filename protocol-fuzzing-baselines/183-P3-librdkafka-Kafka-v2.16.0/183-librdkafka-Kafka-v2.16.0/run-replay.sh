#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
LABEL=${1:?usage: run-replay.sh FORMAL_LABEL}
OUT="$ROOT/results/$LABEL"
CORPUS="$OUT/final-corpus"
REPLAY="$OUT/replay"
[[ -d "$CORPUS" && -n "$(find "$CORPUS" -type f -print -quit)" ]] || { echo "frozen corpus missing: $CORPUS" >&2; exit 2; }
mkdir -p "$REPLAY"
count=0
for input in "$CORPUS"/*; do
  [[ -f "$input" ]] || continue
  name=${input##*/}
  "$ROOT/build/librdkafka-client-fuzzer" -runs=1 -max_len=1024 "$input" > "$REPLAY/$name.log" 2>&1
  count=$((count + 1))
done
[[ "$count" -gt 0 ]] || { echo 'no frozen inputs replayed' >&2; exit 2; }
"$ROOT/build/librdkafka-client-fuzzer" -runs=100 -max_len=1024 "$CORPUS" > "$REPLAY/post-smoke-100.log" 2>&1
printf 'frozen_entries=%s\nreplay_passed=%s\npost_smoke_runs=100\nstatus=PASS\n' "$count" "$count" > "$REPLAY/summary.txt"

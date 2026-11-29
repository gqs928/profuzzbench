#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GO=${GO:-$(command -v go || true)}
[[ -n "$GO" ]] || { echo 'go 1.18 or newer is required' >&2; exit 2; }
LABEL=${1:?usage: run-replay.sh FORMAL_LABEL}
OUT="$ROOT/results/$LABEL"
CORPUS="$OUT/corpus"
REPLAY="$ROOT/build/source/testdata/fuzz/FuzzDecodeReply"
[[ -d "$CORPUS" && -n "$(find "$CORPUS" -type f -print -quit)" ]] || { echo "frozen corpus missing: $CORPUS" >&2; exit 2; }
mkdir -p "$REPLAY" "$OUT/replay"
cp "$CORPUS"/* "$REPLAY"/
persisted_entries=$(find "$CORPUS" -type f | wc -l)
printf 'persisted_entries=%s\n' "$persisted_entries" > "$OUT/replay/summary.txt"
"$GO" -C "$ROOT/build/source" test -run '^FuzzDecodeReply$' -count=1 -v ./... 2>&1 | tee "$OUT/replay/replay.log"
replayed_entries=$(grep -c '^=== RUN   FuzzDecodeReply/' "$OUT/replay/replay.log")
"$GO" -C "$ROOT/build/source" test -run '^TestDecoderSmoke100$' -count=1 -v ./... 2>&1 | tee "$OUT/replay/post-smoke-100.log"
printf 'replayed_entries=%s\nreplay_exit=0\npost_smoke_100_exit=0\n' "$replayed_entries" >> "$OUT/replay/summary.txt"

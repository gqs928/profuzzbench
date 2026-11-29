#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GO=${GO:-$(command -v go || true)}
[[ -n "$GO" ]] || { echo 'go 1.18 or newer is required' >&2; exit 2; }
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT="$ROOT/results/$LABEL"
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/fuzz-cache"
printf 'requested_seconds=%s\nlabel=%s\nprotocol=ZooKeeper Jute reply structures\ntarget=go-zookeeper v1.0.4 upstream decodePacket\nfeedback=Go native fuzz coverage\n' "$DURATION" "$LABEL" > "$OUT/run-parameters.txt"
"$GO" -C "$ROOT/build/source" test -run='^$' -fuzz=FuzzDecodeReply -fuzztime="${DURATION}s" -fuzzminimizetime=0s -test.fuzzcachedir="$OUT/fuzz-cache" -parallel=1 -timeout=35m ./... 2>&1 | tee "$OUT/fuzzer.log"
find "$OUT/fuzz-cache/FuzzDecodeReply" -type f -exec cp -t "$OUT/corpus" {} +

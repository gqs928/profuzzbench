#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GO="${GO_BIN:-${GO:-$(command -v go || true)}}"
PINNED_GO="$ROOT/../158-Linux-ksmbd-7.3.6/work/go126/go/bin/go"
if [[ -x "$PINNED_GO" ]]; then GO="$PINNED_GO"; fi
[[ -n "$GO" ]] || { echo 'go 1.18 or newer is required' >&2; exit 2; }
DURATION=${1:-1800}
LABEL=${2:-formal-$(date -u +%Y%m%dT%H%M%SZ)}
OUT=${RUN_OUTDIR:-"$ROOT/results/$LABEL"}
[[ ! -e "$OUT" ]] || { echo "result path already exists: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/fuzz-cache"
printf 'requested_seconds=%s\nlabel=%s\nprotocol=ZooKeeper Jute reply structures\ntarget=go-zookeeper v1.0.4 upstream decodePacket\nfeedback=Go native fuzz coverage\nrequested_seed=%s (recorded only; Go fuzz has no RNG seed flag)\n' "$DURATION" "$LABEL" "${ENTRY_SEED:-unset}" > "$OUT/run-parameters.txt"
"$GO" -C "$ROOT/build/source" test -run='^$' -fuzz=FuzzDecodeReply -fuzztime="${DURATION}s" -fuzzminimizetime=0s -test.fuzzcachedir="$OUT/fuzz-cache" -parallel=1 -timeout=35m . 2>&1 | tee "$OUT/fuzzer.log"
if [[ -d "$OUT/fuzz-cache/FuzzDecodeReply" ]]; then
  find "$OUT/fuzz-cache/FuzzDecodeReply" -type f -exec cp -t "$OUT/corpus" {} +
fi

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT="$ROOT/results/post-smoke-20261128"
mkdir -p "$OUT/corpus"
cp "$ROOT"/seeds/*.bin "$OUT/corpus/"
python3 "$ROOT/radius-agent.py" > "$OUT/agent.log" 2>&1 &
AGENT_PID=$!
trap 'kill "$AGENT_PID" 2>/dev/null || true; wait "$AGENT_PID" 2>/dev/null || true' EXIT
sleep 0.2
"$ROOT/build/radcli-client-fuzzer" -runs=100 -timeout=5 "$OUT/corpus" \
  > "$OUT/fuzzer.log" 2>&1

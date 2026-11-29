#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
RUN=${RUN_DIR:-"$ROOT/results/current"}
PID_FILE="$RUN/bird.pid"
SOCKET=${BIRD_CONTROL_SOCKET:-"/tmp/bird-173-${UID}.ctl"}
if [[ -f "$PID_FILE" ]]; then
  pid=$(cat "$PID_FILE")
  kill "$pid" 2>/dev/null || true
  for _ in $(seq 1 50); do kill -0 "$pid" 2>/dev/null || break; sleep 0.1; done
  rm -f "$PID_FILE" "$SOCKET"
fi

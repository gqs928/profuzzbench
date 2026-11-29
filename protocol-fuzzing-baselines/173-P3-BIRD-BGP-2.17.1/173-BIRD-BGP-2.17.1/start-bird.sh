#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
SRC="$ROOT/source/bird-2.17.1"
RUN=${RUN_DIR:-"$ROOT/results/current"}
mkdir -p "$RUN"
PID_FILE="$RUN/bird.pid"
SOCKET=${BIRD_CONTROL_SOCKET:-"/tmp/bird-173-${UID}.ctl"}
LOG="$RUN/bird.log"
if [[ -f "$PID_FILE" ]] && kill -0 "$(cat "$PID_FILE")" 2>/dev/null; then
  kill "$(cat "$PID_FILE")"
  for _ in $(seq 1 50); do kill -0 "$(cat "$PID_FILE")" 2>/dev/null || break; sleep 0.1; done
fi
rm -f "$SOCKET" "$PID_FILE"
"$SRC/bird" -p -c "$ROOT/bird-bgp.conf" >"$RUN/config-check.log" 2>&1
"$SRC/bird" -f -c "$ROOT/bird-bgp.conf" -s "$SOCKET" -P "$PID_FILE" \
  >"$LOG" 2>&1 &
pid=$!
for _ in $(seq 1 100); do
  kill -0 "$pid" 2>/dev/null || { cat "$LOG" >&2; exit 1; }
  if test -S "$SOCKET"; then echo "$pid" > "$PID_FILE"; echo "BIRD ready pid=$pid endpoint=127.0.0.1:179"; exit 0; fi
  sleep 0.1
done
cat "$LOG" >&2
exit 1

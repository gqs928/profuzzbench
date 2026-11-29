#!/usr/bin/env bash
set -euo pipefail
PIDFILE=${BGPD_PID_FILE:-${OPENBGPD_OUT:?}/bgpd.pid}
if [[ -s "$PIDFILE" ]]; then
  pid=$(cat "$PIDFILE")
  kill -TERM "$pid" 2>/dev/null || true
  for _ in $(seq 1 50); do
    kill -0 "$pid" 2>/dev/null || break
    sleep 0.1
  done
  kill -KILL "$pid" 2>/dev/null || true
  wait "$pid" 2>/dev/null || true
  rm -f "$PIDFILE"
fi

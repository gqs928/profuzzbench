#!/usr/bin/env bash
set -u
WORK=${WORKDIR:-/tmp/pymodbus-bench}
pidfile="${WORK}/service.pid"
[[ -s $pidfile ]] || exit 0
pid=$(cat "$pidfile")
kill -TERM "$pid" 2>/dev/null || true
for _ in $(seq 1 100); do
  state=$(awk '{print $3}' "/proc/${pid}/stat" 2>/dev/null || true)
  [[ -z $state || $state == Z ]] && break
  sleep .05
done
kill -KILL "$pid" 2>/dev/null || true
rm -f "$pidfile" "${WORK}/active-log.txt"

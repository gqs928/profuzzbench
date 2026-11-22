#!/usr/bin/env bash
set -u
WORK=${WORKDIR:-/tmp/twemproxy-bench}
for name in nutcracker memcached; do
  file="${WORK}/${name}.pid"
  [[ -s $file ]] || file="${WORK}/${name}.launch-pid"
  if [[ -s $file ]]; then
    pid=$(cat "$file")
    kill -TERM "$pid" 2>/dev/null || true
    for _ in $(seq 1 100); do
      kill -0 "$pid" 2>/dev/null || break
      sleep .05
    done
    kill -KILL "$pid" 2>/dev/null || true
    rm -f "$file"
  fi
done
rm -f "${WORK}/memcached.pid" "${WORK}/memcached.launch-pid" "${WORK}/nutcracker.pid" "${WORK}/active-logs.txt"

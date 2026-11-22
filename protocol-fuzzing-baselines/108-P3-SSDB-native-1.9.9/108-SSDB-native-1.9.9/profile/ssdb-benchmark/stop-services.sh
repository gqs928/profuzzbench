#!/usr/bin/env bash
set -u
WORK=${WORKDIR:-/tmp/ssdb-bench}
for file in "${WORK}/ssdb.pid" "${WORK}/data/ssdb.pid"; do
  [[ -s $file ]] || continue
  pid=$(cat "$file")
  kill -TERM "$pid" 2>/dev/null || true
  for _ in $(seq 1 200); do
    kill -0 "$pid" 2>/dev/null || break
    sleep .05
  done
  kill -KILL "$pid" 2>/dev/null || true
done
rm -f "${WORK}/ssdb.pid" "${WORK}/data/ssdb.pid"

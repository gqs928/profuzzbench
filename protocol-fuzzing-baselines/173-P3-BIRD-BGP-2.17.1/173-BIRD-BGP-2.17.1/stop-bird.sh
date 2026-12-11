#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
RUN_DIR="${RUN_DIR:-$ROOT/run}"
CONTROL_SOCKET="${BIRD_CONTROL_SOCKET:-/tmp/bird173-$(id -u)-$(basename "$RUN_DIR").ctl}"
if [[ -s "$RUN_DIR/bird.pid" ]]; then
  pid=$(cat "$RUN_DIR/bird.pid")
  kill -TERM "$pid" 2>/dev/null || true
  for _ in {1..100}; do
    if [[ ! -r "/proc/$pid/stat" ]]; then break; fi
    stat_line=$(<"/proc/$pid/stat"); state=${stat_line##*) }; state=${state%% *}
    [[ "$state" == Z ]] && break
    sleep .02
  done
  if [[ -r "/proc/$pid/stat" ]]; then
    stat_line=$(<"/proc/$pid/stat"); state=${stat_line##*) }; state=${state%% *}
    if [[ "$state" != Z ]]; then kill -KILL "$pid" 2>/dev/null || true; fi
  fi
fi
rm -f "$CONTROL_SOCKET"

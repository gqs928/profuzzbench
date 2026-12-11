#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
RUN_DIR="${RUN_DIR:-$ROOT/run}"
if [[ -s "$RUN_DIR/gobgpd.pid" ]]; then
 pid=$(cat "$RUN_DIR/gobgpd.pid"); kill -TERM "$pid" 2>/dev/null || true
 for _ in {1..100}; do kill -0 "$pid" 2>/dev/null || break; sleep .02; done
 kill -KILL "$pid" 2>/dev/null || true
fi

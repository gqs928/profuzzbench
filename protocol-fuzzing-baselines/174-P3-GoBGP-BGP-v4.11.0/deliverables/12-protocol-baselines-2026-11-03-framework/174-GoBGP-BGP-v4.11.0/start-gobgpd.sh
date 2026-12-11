#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
RUN_DIR="${RUN_DIR:-$ROOT/run}"
mkdir -p "$RUN_DIR"
bash "$ROOT/stop-gobgpd.sh"
nohup "$ROOT/build/gobgpd" --config-file "$ROOT/gobgpd.toml" --log-level info --log-plain --pprof-disable --metrics-path '' --api-hosts 127.0.0.1:50051 >"$RUN_DIR/gobgpd.log" 2>&1 </dev/null &
pid=$!; printf '%s\n' "$pid" > "$RUN_DIR/gobgpd.pid"
for _ in {1..250}; do
  if ! kill -0 "$pid" 2>/dev/null; then cat "$RUN_DIR/gobgpd.log" >&2; exit 1; fi
  if ss -H -lntp 'sport = :179' 2>/dev/null | grep -Fq "pid=$pid,"; then echo "GoBGP ready pid=$pid endpoint=127.0.0.1:179"; exit 0; fi
  sleep .02
done
cat "$RUN_DIR/gobgpd.log" >&2; echo 'GoBGP failed to listen on TCP/179' >&2; exit 1

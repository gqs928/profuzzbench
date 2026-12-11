#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
RUN_DIR="${RUN_DIR:-$ROOT/run}"
mkdir -p "$RUN_DIR"
CONTROL_SOCKET="${BIRD_CONTROL_SOCKET:-/tmp/bird173-$(id -u)-$(basename "$RUN_DIR").ctl}"
[[ -x "$ROOT/build/bird" ]] || { echo "BIRD binary is missing; run ./build.sh" >&2; exit 66; }
bash "$ROOT/stop-bird.sh"
rm -f "$RUN_DIR/bird.pid" "$RUN_DIR/bird.log"
nohup "$ROOT/build/bird" -f -c "$ROOT/bird-bgp.conf" -P "$RUN_DIR/bird.pid" -s "$CONTROL_SOCKET" >"$RUN_DIR/bird.log" 2>&1 </dev/null &
pid=$!
printf '%s\n' "$pid" > "$RUN_DIR/bird.pid"
for _ in {1..150}; do
  if ! kill -0 "$pid" 2>/dev/null; then cat "$RUN_DIR/bird.log" >&2; exit 1; fi
  if ss -H -lntp 'sport = :179' 2>/dev/null | grep -Fq "pid=$pid,"; then
    echo "BIRD ready pid=$pid endpoint=127.0.0.1:179"
    exit 0
  fi
  sleep .02
done
cat "$RUN_DIR/bird.log" >&2; echo "BIRD process $pid did not own the TCP/179 listener" >&2; exit 1

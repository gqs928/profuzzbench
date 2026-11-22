#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
DURATION=${1:-1800}
NAME=${2:-formal-30m}
PORT=${3:-7681}
[[ "$DURATION" =~ ^[0-9]+$ && "$PORT" =~ ^[0-9]+$ ]] || { echo 'duration and port must be integers' >&2; exit 2; }
OUT="$ROOT/results/$NAME"
[[ ! -e "$OUT" || -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output exists and is non-empty: $OUT" >&2; exit 2; }
mkdir -p "$OUT/preflight" "$OUT/campaign" "$OUT/post-smoke"
cp build/build-lock.txt build/binaries.sha256 "$OUT/"
printf 'target=libwebsockets 5.0.0 upstream test-server (AddressSanitizer build)\nprotocol=HTTP/1.1 WebSocket Upgrade + dumb-increment-protocol over loopback TCP\nfeedback=AFLNet dumb mode (-n) + built-in HTTP response-state parser; target code coverage bitmap is unavailable\n' > "$OUT/run-method.txt"
printf 'requested_duration_seconds=%s\nport=%s\nseed_count=%s\n' "$DURATION" "$PORT" "$(find seeds -maxdepth 1 -type f | wc -l)" > "$OUT/run-parameters.txt"
SERVER_PID=
FUZZER_PID=
TIMER_PID=
start_server() {
  local phase="$1"
  if [[ -e /tmp/lws-benchmark-server.pid ]]; then echo 'stale LWS server pid marker exists' >&2; return 1; fi
  build/bin/libwebsockets-test-server -p "$PORT" -n -I -i lo \
    > "$OUT/$phase/server.log" 2>&1 &
  SERVER_PID=$!
  printf '%s\n' "$SERVER_PID" > /tmp/lws-benchmark-server.pid
  local deadline=$((SECONDS + 30))
  while (( SECONDS < deadline )); do
    if build/bin/tcp-ready 127.0.0.1 "$PORT" >/dev/null 2>&1; then return 0; fi
    if ! kill -0 "$SERVER_PID" 2>/dev/null; then tail -80 "$OUT/$phase/server.log" >&2; return 1; fi
    sleep .2
  done
  echo 'LWS listener did not become ready' >&2
  tail -80 "$OUT/$phase/server.log" >&2
  return 1
}
stop_server() {
  local phase="$1" status=0
  [[ -n "$SERVER_PID" ]] || return 0
  kill -TERM "$SERVER_PID" 2>/dev/null || true
  for _ in $(seq 1 100); do
    kill -0 "$SERVER_PID" 2>/dev/null || break
    sleep .1
  done
  kill -0 "$SERVER_PID" 2>/dev/null && { kill -KILL "$SERVER_PID"; status=1; }
  wait "$SERVER_PID" 2>/dev/null || status=$?
  printf 'signal=SIGTERM\nprocess_exit_code=%s\n' "$status" > "$OUT/$phase/server-stop-status.txt"
  SERVER_PID=
  rm -f /tmp/lws-benchmark-server.pid
}
cleanup() {
  local rc=$?
  trap - EXIT INT TERM
  if [[ -n "$FUZZER_PID" ]] && kill -0 "$FUZZER_PID" 2>/dev/null; then
    kill -INT "$FUZZER_PID" 2>/dev/null || true
    wait "$FUZZER_PID" 2>/dev/null || true
  fi
  [[ -z "$TIMER_PID" ]] || { kill "$TIMER_PID" 2>/dev/null || true; wait "$TIMER_PID" 2>/dev/null || true; }
  if [[ -n "$SERVER_PID" ]]; then
    mkdir -p "$OUT/interrupted"
    stop_server interrupted || true
  fi
  exit "$rc"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

start_server preflight
python3 protocol-smoke.py "$PORT" "$OUT/preflight/websocket-smoke.json"
stop_server preflight

start_server campaign
mkdir -p "$OUT/campaign/aflnet-out"
export AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1 AFL_I_DONT_CARE_ABOUT_MISSING_CRASHES=1
date -u +%s > "$OUT/campaign/start-epoch.txt"
build/bin/afl-fuzz -d -n -i "$ROOT/seeds" -o "$OUT/campaign/aflnet-out" \
  -N "tcp://127.0.0.1/$PORT" -P HTTP -E -q 3 -s 3 -R -K \
  -D 10000 -W 100 -w 10000 -m none -t 5000+ \
  -- "$ROOT/build/bin/tcp-ready" 127.0.0.1 "$PORT" \
  > "$OUT/campaign/aflnet.log" 2>&1 &
FUZZER_PID=$!
while kill -0 "$FUZZER_PID" 2>/dev/null && [[ ! -s "$OUT/campaign/aflnet-out/fuzzer_stats" ]]; do sleep .2; done
[[ -s "$OUT/campaign/aflnet-out/fuzzer_stats" ]] || { wait "$FUZZER_PID"; echo 'AFLNet exited before campaign initialization' >&2; exit 1; }
touch "$OUT/campaign/active-started"
ACTIVE_START=$(date +%s)
TARGET_SURVIVED=yes
DURATION_REACHED=no
while kill -0 "$FUZZER_PID" 2>/dev/null; do
  state=$(awk '/^State:/ {print $2}' "/proc/$SERVER_PID/status" 2>/dev/null || echo gone)
  if [[ "$state" == gone || "$state" == Z || "$state" == X ]]; then
    TARGET_SURVIVED=no
    printf 'target_pid=%s\ntarget_state=%s\nobserved_after_seconds=%s\n' \
      "$SERVER_PID" "$state" "$(( $(date +%s) - ACTIVE_START ))" > "$OUT/campaign/target-exit-observed.txt"
    kill -INT "$FUZZER_PID" 2>/dev/null || true
    break
  fi
  if (( $(date +%s) - ACTIVE_START >= DURATION )); then
    DURATION_REACHED=yes
    printf 'SIGINT after requested active duration of %s seconds\n' "$DURATION" > "$OUT/campaign/duration-signal.txt"
    kill -INT "$FUZZER_PID" 2>/dev/null || true
    break
  fi
  sleep 1
done
set +e
wait "$FUZZER_PID"
FUZZER_STATUS=$?
set -e
ACTIVE_SECONDS=$(( $(date +%s) - ACTIVE_START ))
FUZZER_PID=
WRAPPER_STATUS=$FUZZER_STATUS
if [[ "$DURATION_REACHED" == yes && "$FUZZER_STATUS" -eq 0 ]]; then WRAPPER_STATUS=124; fi
date -u +%s > "$OUT/campaign/end-epoch.txt"
printf 'fuzzer_exit_status=%s\nwrapper_status=%s\nactive_seconds=%s\nrequested_duration_seconds=%s\ntarget_survived=%s\nduration_reached=%s\n' \
  "$FUZZER_STATUS" "$WRAPPER_STATUS" "$ACTIVE_SECONDS" "$DURATION" "$TARGET_SURVIVED" "$DURATION_REACHED" > "$OUT/campaign/run-status.txt"
grep -E '^(start_time|last_update|execs_done|paths_total|paths_found|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' \
  "$OUT/campaign/aflnet-out/fuzzer_stats" > "$OUT/campaign/fuzzer-summary.txt" || true
stop_server campaign
if [[ "$TARGET_SURVIVED" != yes ]]; then
  echo 'LWS server exited during the formal campaign.' >&2
  tail -80 "$OUT/campaign/server.log" >&2 || true
  exit 1
fi
if [[ "$DURATION_REACHED" != yes || ( "$FUZZER_STATUS" -ne 0 && "$FUZZER_STATUS" -ne 130 ) ]]; then
  tail -80 "$OUT/campaign/aflnet.log" >&2 || true
  exit "$FUZZER_STATUS"
fi

start_server post-smoke
python3 protocol-smoke.py "$PORT" "$OUT/post-smoke/websocket-smoke.json"
stop_server post-smoke
trap - EXIT INT TERM
printf 'run_exit_status=0\n' > "$OUT/ACCEPTANCE.txt"
echo "Completed $DURATION active seconds; inspect $OUT/campaign/fuzzer-summary.txt and server lifecycle evidence."

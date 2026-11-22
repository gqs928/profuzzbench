#!/usr/bin/env bash
set -euo pipefail
OUTDIR="${1:-/work/results/inetutils-telnet-30m}"
DURATION="${2:-1800s}"
SECONDS_RUN="${DURATION%s}"
[[ "$SECONDS_RUN" =~ ^[0-9]+$ ]] || { echo 'Duration must be integer seconds.' >&2; exit 2; }
if [[ -e "$OUTDIR" ]] && [[ -n "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null)" ]]; then
  echo "Output directory is not empty: $OUTDIR" >&2; exit 2
fi
mkdir -p "$OUTDIR/preflight" "$OUTDIR/campaign" "$OUTDIR/post-smoke"
cp /work/build-evidence/build-lock.txt "$OUTDIR/build-lock.txt"
(cd /work/seeds && sha256sum -c SHA256SUMS) | tee "$OUTDIR/canonical-seed-check.txt"
find /work/seeds -maxdepth 1 -type f -name '*.bin' -printf '%f\n' | sort > "$OUTDIR/seed-files.txt"
cp /work/seeds/SHA256SUMS "$OUTDIR/seed-manifest.txt"
mkdir -p "$OUTDIR/input-seeds"
while read -r digest name; do cp "/work/seeds/$name" "$OUTDIR/input-seeds/$name"; done < /work/seeds/SHA256SUMS
find "$OUTDIR/input-seeds" -maxdepth 1 -type f -printf '%f\n' | sort > "$OUTDIR/input-seeds-files.txt"
python3 /work/smoke.py --output "$OUTDIR/preflight/telnet-smoke.json"

AFL_PID=''
TIMER_PID=''
bounded_stop() {
  local pid="$1"
  kill -INT "$pid" 2>/dev/null || true
  for _ in {1..10}; do
    if ! kill -0 "$pid" 2>/dev/null; then return 0; fi
    sleep 1
  done
  kill -TERM "$pid" 2>/dev/null || true
  sleep 2
  kill -KILL "$pid" 2>/dev/null || true
}
cleanup() {
  local rc=$?
  trap - EXIT INT TERM
  if [[ -n "$AFL_PID" ]] && kill -0 "$AFL_PID" 2>/dev/null; then
    bounded_stop "$AFL_PID"
    wait "$AFL_PID" 2>/dev/null || true
  fi
  if [[ -n "$TIMER_PID" ]] && kill -0 "$TIMER_PID" 2>/dev/null; then
    kill "$TIMER_PID" 2>/dev/null || true
    wait "$TIMER_PID" 2>/dev/null || true
  fi
  chmod -R a+rX "$OUTDIR" 2>/dev/null || true
  exit "$rc"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

printf 'target=GNU Inetutils 2.8 telnetd through inetd\nprotocol=Telnet RFC 854, TCP 127.0.0.1:2323\nfeedback=AFLNet instrumented server bitmap plus Telnet option/subnegotiation state parser\nscope=container network none; test login handler is a local echo stub; no host listener\n' > "$OUTDIR/run-method.txt"
date -u +%s > "$OUTDIR/campaign-start-epoch.txt"
set +e
/opt/aflnet/afl-fuzz -d -i "$OUTDIR/input-seeds" -o "$OUTDIR/aflnet-out" \
  -N tcp://127.0.0.1/2323 -P TELNET -E -q 3 -s 3 -R -K -D 100000 -W 10 -w 10000 \
  -x /work/telnet.dict -m none -t 10000+ \
  -- /opt/inetutils/inetd -d /work/inetd.conf \
  > "$OUTDIR/aflnet.log" 2>&1 &
AFL_PID=$!
sleep "$SECONDS_RUN" & TIMER_PID=$!
wait -n -p FIRST_EXITED_PID "$AFL_PID" "$TIMER_PID"
FIRST_STATUS=$?
set -e
if [[ "${FIRST_EXITED_PID:-}" == "$TIMER_PID" ]]; then
  echo "SIGINT after $SECONDS_RUN seconds" > "$OUTDIR/duration-signal.txt"
  bounded_stop "$AFL_PID"
  set +e; wait "$AFL_PID"; FUZZER_STATUS=$?; set -e
  WRAPPER_STATUS=124
else
  FUZZER_STATUS="$FIRST_STATUS"
  kill "$TIMER_PID" 2>/dev/null || true; wait "$TIMER_PID" 2>/dev/null || true
  WRAPPER_STATUS="$FUZZER_STATUS"
fi
AFL_PID=''; TIMER_PID=''
date -u +%s > "$OUTDIR/campaign-end-epoch.txt"
ACTUAL_SECONDS=$(( $(cat "$OUTDIR/campaign-end-epoch.txt") - $(cat "$OUTDIR/campaign-start-epoch.txt") ))
printf '%s\n' "$ACTUAL_SECONDS" > "$OUTDIR/campaign-duration-seconds.txt"
printf '%s\n' "$FUZZER_STATUS" > "$OUTDIR/fuzzer-exit-code.txt"
printf '%s\n' "$WRAPPER_STATUS" > "$OUTDIR/wrapper-exit-code.txt"
STATS="$(find "$OUTDIR/aflnet-out" -type f -name fuzzer_stats -print -quit 2>/dev/null || true)"
if [[ -n "$STATS" ]]; then
  grep -E '^(execs_done|paths_total|paths_found|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "$STATS" > "$OUTDIR/fuzzer-summary.txt" || true
  printf '%s\n' "$STATS" > "$OUTDIR/fuzzer-stats-path.txt"
fi
python3 /work/smoke.py --output "$OUTDIR/post-smoke/telnet-smoke.json"
(cd /work/seeds && sha256sum -c SHA256SUMS) > "$OUTDIR/post-seed-check.txt"
if [[ "$FUZZER_STATUS" -ne 0 ]]; then
  echo "AFLNet exited with $FUZZER_STATUS" >&2
  exit "$FUZZER_STATUS"
fi
if (( ACTUAL_SECONDS < SECONDS_RUN )); then
  echo "campaign ended early: ${ACTUAL_SECONDS}s < ${SECONDS_RUN}s" >&2
  exit 1
fi
if [[ "$WRAPPER_STATUS" -ne 124 && "$WRAPPER_STATUS" -ne 0 ]]; then exit "$WRAPPER_STATUS"; fi
exit 0

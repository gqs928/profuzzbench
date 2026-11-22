#!/usr/bin/env bash
set -euo pipefail
OUTDIR="${1:-/work/results/dnsmasq-dhcp-30m}"
DURATION="${2:-1800s}"
SECONDS_RUN="${DURATION%s}"
[[ "$SECONDS_RUN" =~ ^[0-9]+$ ]] || { echo 'Duration must be integer seconds.' >&2; exit 2; }
[[ ! -e "$OUTDIR" || -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null)" ]] || { echo "Output directory is not empty: $OUTDIR" >&2; exit 2; }
mkdir -p "$OUTDIR/preflight" "$OUTDIR/campaign" "$OUTDIR/post-smoke" "$OUTDIR/replay"
mkdir -p "$OUTDIR/target" "$OUTDIR/source"
cp /work/build-evidence/build-lock.txt "$OUTDIR/build-lock.txt"
cp /work/build-evidence/BUILD-PACKAGES.txt "$OUTDIR/build-packages.txt"
cp /work/build-evidence/BUILD-SHA256SUMS "$OUTDIR/build-sha256sums.txt"
(cd /work/seeds && sha256sum -c SHA256SUMS) | tee "$OUTDIR/canonical-seed-check.txt"
cp /work/seeds/SHA256SUMS "$OUTDIR/seed-manifest.txt"
cp -a /work/source/. "$OUTDIR/source/"
cp /opt/dnsmasq/sbin/dnsmasq /opt/aflnet/afl-fuzz "$OUTDIR/target/"
mkdir -p "$OUTDIR/input-seeds"
while read -r digest name; do cp "/work/seeds/$name" "$OUTDIR/input-seeds/$name"; done < /work/seeds/SHA256SUMS
find "$OUTDIR/input-seeds" -maxdepth 1 -type f -printf '%f\n' | sort > "$OUTDIR/input-seeds-files.txt"
python3 /work/smoke.py --output "$OUTDIR/preflight/dhcp-smoke.json"
python3 /work/replay.py --corpus "$OUTDIR/input-seeds" --output "$OUTDIR/preflight/seed-replay.json"
printf 'target=dnsmasq 2.93 DHCPv4 server\nfeedback=AFLNet instrumented bitmap plus DHCP BOOTP/op53 parser state\ntransport=UDP; one DHCPv4 packet per testcase\nnetwork=container network none; loopback only\ncapability=NET_ADMIN in isolated container namespace; no external network\nsource_port=68\ndestination_port=67\n' > "$OUTDIR/run-method.txt"
date -u +%s > "$OUTDIR/campaign-start-epoch.txt"
python3 -c 'import time; print(time.monotonic_ns())' > "$OUTDIR/campaign-start-monotonic-ns.txt"
AFL_PID=''; TIMER_PID=''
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
  if [[ -n "$AFL_PID" ]] && kill -0 "$AFL_PID" 2>/dev/null; then bounded_stop "$AFL_PID"; wait "$AFL_PID" 2>/dev/null || true; fi
  if [[ -n "$TIMER_PID" ]] && kill -0 "$TIMER_PID" 2>/dev/null; then kill "$TIMER_PID" 2>/dev/null || true; wait "$TIMER_PID" 2>/dev/null || true; fi
  chmod -R a+rX "$OUTDIR" 2>/dev/null || true
  exit "$rc"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
set +e
/opt/aflnet/afl-fuzz -d -i "$OUTDIR/input-seeds" -o "$OUTDIR/aflnet-out" \
  -N udp://127.0.0.1/67 -l 68 -P DHCP -E -q 3 -s 3 -R -K -D 100000 -W 10 -w 10000 \
  -m none -t 10000+ \
  -- /opt/dnsmasq/sbin/dnsmasq --no-daemon --port=0 --interface=lo --bind-interfaces \
  --listen-address=127.0.0.1 --dhcp-range=127.0.0.2,127.0.0.10,255.0.0.0,1h \
  --dhcp-authoritative --dhcp-leasefile=/tmp/dnsmasq-dhcp.leases \
  --no-resolv --no-hosts --user=root --log-facility=- \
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
python3 -c 'import time; print(time.monotonic_ns())' > "$OUTDIR/campaign-end-monotonic-ns.txt"
ACTUAL_SECONDS="$(python3 -c 'import pathlib,sys; print(f"{(int(pathlib.Path(sys.argv[2]).read_text())-int(pathlib.Path(sys.argv[1]).read_text()))/1e9:.3f}")' \
  "$OUTDIR/campaign-start-monotonic-ns.txt" "$OUTDIR/campaign-end-monotonic-ns.txt")"
printf '%s\n' "$ACTUAL_SECONDS" > "$OUTDIR/campaign-duration-seconds.txt"
printf '%s\n' "$FUZZER_STATUS" > "$OUTDIR/fuzzer-exit-code.txt"
printf '%s\n' "$WRAPPER_STATUS" > "$OUTDIR/wrapper-exit-code.txt"
STATS="$(find "$OUTDIR/aflnet-out" -type f -name fuzzer_stats -print -quit 2>/dev/null || true)"
if [[ -n "$STATS" ]]; then
  grep -E '^(execs_done|paths_total|paths_found|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "$STATS" > "$OUTDIR/fuzzer-summary.txt" || true
  cp "$STATS" "$OUTDIR/fuzzer-stats.txt"
fi
if [[ -d "$OUTDIR/aflnet-out/queue" ]]; then
  python3 /work/replay.py --corpus "$OUTDIR/aflnet-out/queue" --output "$OUTDIR/replay/queue-replay.json"
else
  echo 'AFLNet did not create a queue directory.' > "$OUTDIR/replay/queue-replay-error.txt"
  exit 1
fi
python3 /work/smoke.py --output "$OUTDIR/post-smoke/dhcp-smoke.json"
(cd /work/seeds && sha256sum -c SHA256SUMS) > "$OUTDIR/post-seed-check.txt"
if [[ "$FUZZER_STATUS" -ne 0 && "$FUZZER_STATUS" -ne 130 ]]; then echo "AFLNet exited with $FUZZER_STATUS" >&2; exit "$FUZZER_STATUS"; fi
if python3 -c 'import sys; sys.exit(0 if float(sys.argv[1]) < float(sys.argv[2]) - 2 else 1)' "$ACTUAL_SECONDS" "$SECONDS_RUN"; then
  echo "campaign ended early: ${ACTUAL_SECONDS}s < ${SECONDS_RUN}s" >&2; exit 1
fi
if [[ "$WRAPPER_STATUS" -ne 124 && "$WRAPPER_STATUS" -ne 0 ]]; then exit "$WRAPPER_STATUS"; fi
exit 0

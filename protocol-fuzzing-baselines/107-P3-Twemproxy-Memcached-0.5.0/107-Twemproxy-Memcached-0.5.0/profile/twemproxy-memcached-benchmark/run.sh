#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/107-twemproxy-memcached-formal}
DURATION=${2:-1800}
SEEDS=/opt/benchmark/seeds
FUZZER=/opt/aflnet/afl-fuzz
[[ -x $FUZZER && -x /opt/twemproxy/nutcracker && -x /usr/bin/memcached ]] || { echo 'required binary missing' >&2; exit 2; }
[[ -d $SEEDS && $DURATION =~ ^[0-9]+$ ]] || { echo 'seed corpus or duration invalid' >&2; exit 2; }
if [[ -e $OUTDIR ]] && [[ -n $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "result directory is not empty: $OUTDIR" >&2; exit 2; fi
mkdir -p "$OUTDIR" "$OUTDIR/campaign" "$OUTDIR/source" "$OUTDIR/replay" "$OUTDIR/target" "$OUTDIR/target-logs" "$OUTDIR/target-runtime" "$OUTDIR/fuzz-seeds"
cp "$SEEDS"/*.raw "$OUTDIR/fuzz-seeds/"
cleanup_permissions() { chmod -R a+rX "$OUTDIR" 2>/dev/null || true; }
cleanup() { local rc=$?; /opt/benchmark/stop-services.sh || true; cleanup_permissions; return "$rc"; }
trap cleanup EXIT
export WORKDIR="$OUTDIR/target-runtime" TARGET_LOG_DIR="$OUTDIR/target-logs" RESET_LOG="$OUTDIR/reset-hook-events.csv"
printf 'timestamp_utc,elapsed_ms,result\n' >"$RESET_LOG"
python3 /opt/benchmark/make-seeds.py >"$OUTDIR/seed-generation.txt" || exit 10
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/seed-check.txt" || exit 11
cp /opt/twemproxy/BUILD-LOCK.txt /opt/twemproxy/twemproxy-0.5.0.tar.gz /opt/twemproxy/SHARED-LIBRARIES.txt /opt/twemproxy/AFLNET-SHARED-LIBRARIES.txt /opt/benchmark/twemproxy-version.txt /opt/benchmark/memcached-backend-version.txt /opt/benchmark/runtime-twemproxy-ldd.txt /opt/benchmark/runtime-aflnet-ldd.txt /opt/benchmark/runtime-packages.txt /opt/benchmark/README.md /opt/benchmark/ACCEPTANCE.md /opt/benchmark/nutcracker.yml /opt/benchmark/start-services.sh /opt/benchmark/stop-services.sh /opt/benchmark/reset-target.sh /opt/benchmark/run.sh /opt/benchmark/run_aflnet_timed.py /opt/benchmark/protocol_smoke.py /opt/benchmark/replay_queue.py "$OUTDIR/"
cp /opt/benchmark/source/* "$OUTDIR/source/"
cp /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay /opt/aflnet/memcached_aflnet.c /opt/twemproxy/nutcracker /usr/bin/memcached /opt/twemproxy/parser-test /opt/twemproxy/parser-test.c "$OUTDIR/target/"
cp "$SEEDS/SHA256SUMS" "$OUTDIR/seed-manifest.txt"
cp "$SEEDS"/*.raw "$OUTDIR/"
/opt/twemproxy/parser-test >"$OUTDIR/parser-test.txt" 2>&1 || exit 12
python3 /opt/benchmark/protocol_smoke.py --report "$OUTDIR/protocol-smoke-before.json" || exit 13
python3 /opt/benchmark/replay_queue.py "$SEEDS" "$OUTDIR/replay/pre-seed.json" --timeout 2 --max-cases 10000 || exit 14
cat >"$OUTDIR/run-method.txt" <<METHOD
implementation=Twemproxy 0.5.0; official tag and exact source commit in BUILD-LOCK.txt
protocol=Memcached ASCII over TCP
target=nutcracker single proxy pool at 127.0.0.1:11211; one real Memcached backend at 127.0.0.1:11212
fuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732 with MEMCACHED request/response parser
feedback=black-box Memcached response-state feedback; no target source coverage is claimed
reset=restart both proxy and Memcached before each testcase; reset-hook event and latency are recorded
network=loopback-only inside a Docker container launched with --network none
scope=single Memcached ASCII pool; no Redis, TLS, UDP, sharding or failover
requested_mutation_seconds=${DURATION}
METHOD
date -u +%FT%TZ >"$OUTDIR/run-start-utc.txt"
export AFL_NO_FORKSRV=1 AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION + 720))s" python3 /opt/benchmark/run_aflnet_timed.py "$DURATION" "$OUTDIR/aflnet.log" "$OUTDIR/duration-control.json" -- "$FUZZER" -n -d -i "$OUTDIR/fuzz-seeds" -o "$OUTDIR/campaign" -N tcp://127.0.0.1/11211 -P MEMCACHED -E -q 3 -s 3 -R -K -D 100000 -W 250 -w 250000 -m none -t 5000+ -c /opt/benchmark/reset-target.sh -- /bin/sleep 86400
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ >"$OUTDIR/run-end-utc.txt"
printf '%s\n' "$FUZZ_STATUS" >"$OUTDIR/fuzzer-exit-code.txt"
if [[ -f $OUTDIR/campaign/fuzzer_stats ]]; then
  cp "$OUTDIR/campaign/fuzzer_stats" "$OUTDIR/fuzzer-stats.txt"
  grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "$OUTDIR/fuzzer-stats.txt" >"$OUTDIR/fuzzer-summary.txt" || true
fi
[[ ! -f $OUTDIR/campaign/plot_data ]] || cp "$OUTDIR/campaign/plot_data" "$OUTDIR/plot-data.csv"
python3 /opt/benchmark/replay_queue.py "$OUTDIR/campaign/queue" "$OUTDIR/replay/queue.json" --timeout 2 --max-cases 10000 || exit 21
if [[ -d $OUTDIR/campaign/crashes ]]; then python3 /opt/benchmark/replay_queue.py "$OUTDIR/campaign/crashes" "$OUTDIR/replay/crashes.json" --timeout 2 --max-cases 10000 || exit 22; fi
python3 /opt/benchmark/protocol_smoke.py --report "$OUTDIR/protocol-smoke-after.json" || exit 23
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/post-seed-check.txt" || exit 24
/opt/benchmark/stop-services.sh
python3 - <<'PY' >"$OUTDIR/listener-shutdown.txt"
import socket
for port in (11211, 11212):
    s = socket.socket(); s.settimeout(.5); rc = s.connect_ex(('127.0.0.1', port)); s.close()
    if rc == 0: raise SystemExit(f'listener still open on {port}')
print('listeners_closed=true')
PY
if [[ $FUZZ_STATUS -ne 0 ]]; then echo "AFLNet campaign did not finish successfully (exit=$FUZZ_STATUS)" >&2; exit 20; fi
exit 0

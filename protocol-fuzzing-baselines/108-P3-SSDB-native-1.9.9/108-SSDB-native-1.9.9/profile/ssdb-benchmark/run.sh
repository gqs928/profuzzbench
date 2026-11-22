#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/108-ssdb-formal}
DURATION=${2:-1800}
SEEDS=/opt/ssdb/seeds
FUZZER=/opt/aflnet/afl-fuzz
[[ -x $FUZZER && -x /opt/ssdb/ssdb-server && -d $SEEDS ]] || { echo 'SSDB/AFLNet/seed files missing' >&2; exit 2; }
[[ $DURATION =~ ^[0-9]+$ ]] || { echo 'duration must be integer seconds' >&2; exit 2; }
if [[ -e $OUTDIR ]] && [[ -n $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "result directory is not empty: $OUTDIR" >&2; exit 2; fi
mkdir -p "$OUTDIR" "$OUTDIR/campaign" "$OUTDIR/source" "$OUTDIR/replay" "$OUTDIR/target" "$OUTDIR/target-logs" "$OUTDIR/target-runtime" "$OUTDIR/fuzz-seeds"
cp "$SEEDS"/*.raw "$OUTDIR/fuzz-seeds/"
cleanup() { local rc=$?; /opt/ssdb/stop-services.sh || true; chmod -R a+rX "$OUTDIR" 2>/dev/null || true; return "$rc"; }
trap cleanup EXIT
export WORKDIR="$OUTDIR/target-runtime" TARGET_LOG_DIR="$OUTDIR/target-logs" RESET_LOG="$OUTDIR/reset-hook-events.csv"
printf 'timestamp_utc,elapsed_ms,result\n' >"$RESET_LOG"
python3 /opt/ssdb/make-seeds.py >"$OUTDIR/seed-generation.txt" || exit 10
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/seed-check.txt" || exit 11
cp /opt/ssdb/BUILD-LOCK.txt /opt/ssdb/SHARED-LIBRARIES.txt /opt/ssdb/AFLNET-SHARED-LIBRARIES.txt /opt/ssdb/ssdb-version.txt /opt/ssdb/runtime-ssdb-ldd.txt /opt/ssdb/runtime-aflnet-ldd.txt /opt/ssdb/runtime-packages.txt /opt/ssdb/SSDB-SOURCE-SHA256SUMS /opt/ssdb/ssdb-1.9.9.tar.gz "$OUTDIR/"
cp /opt/ssdb/source/* "$OUTDIR/source/"
cp /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay /opt/aflnet/ssdb_aflnet.c /opt/ssdb/ssdb-server /opt/ssdb/ssdb-cli /opt/ssdb/parser-test /opt/ssdb/parser-test.c "$OUTDIR/target/"
cp "$SEEDS/SHA256SUMS" "$OUTDIR/seed-manifest.txt"; cp "$SEEDS"/*.raw "$OUTDIR/"
/opt/ssdb/parser-test >"$OUTDIR/parser-test.txt" 2>&1 || exit 12
python3 /opt/ssdb/protocol_smoke.py --report "$OUTDIR/protocol-smoke-before.json" || exit 13
python3 /opt/ssdb/replay_queue.py "$SEEDS" "$OUTDIR/replay/pre-seed.json" --timeout 2 --max-cases 10000 || exit 14
printf 'implementation=SSDB 1.9.9; official tag and source commit in BUILD-LOCK.txt\nprotocol=native SSDB length-prefixed TCP blocks; values may contain LF\nfeedback=AFLNet custom SSDB response-state parser; black-box feedback, no source coverage claimed\nreset=stop SSDB and remove only the dedicated LevelDB work directory before each testcase\nnetwork=loopback-only inside a Docker container launched with --network none\nscope=native SSDB protocol; Redis RESP compatibility and replication excluded\nrequested_mutation_seconds=%s\n' "$DURATION" >"$OUTDIR/run-method.txt"
date -u +%FT%TZ >"$OUTDIR/run-start-utc.txt"
export AFL_NO_FORKSRV=1 AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION+720))s" python3 /opt/ssdb/run_aflnet_timed.py "$DURATION" "$OUTDIR/aflnet.log" "$OUTDIR/duration-control.json" -- "$FUZZER" -n -d -i "$OUTDIR/fuzz-seeds" -o "$OUTDIR/campaign" -N tcp://127.0.0.1/8888 -P SSDB -E -q 3 -s 3 -R -K -D 100000 -W 250 -w 250000 -m none -t 10000+ -c /opt/ssdb/reset-target.sh -- /bin/sleep 86400
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ >"$OUTDIR/run-end-utc.txt"; printf '%s\n' "$FUZZ_STATUS" >"$OUTDIR/fuzzer-exit-code.txt"
if [[ -f $OUTDIR/campaign/fuzzer_stats ]]; then cp "$OUTDIR/campaign/fuzzer_stats" "$OUTDIR/fuzzer-stats.txt"; grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "$OUTDIR/fuzzer-stats.txt" >"$OUTDIR/fuzzer-summary.txt" || true; fi
[[ ! -f $OUTDIR/campaign/plot_data ]] || cp "$OUTDIR/campaign/plot_data" "$OUTDIR/plot-data.csv"
python3 /opt/ssdb/replay_queue.py "$OUTDIR/campaign/queue" "$OUTDIR/replay/queue.json" --timeout 3 --max-cases 10000 || exit 21
if [[ -d $OUTDIR/campaign/crashes ]]; then python3 /opt/ssdb/replay_queue.py "$OUTDIR/campaign/crashes" "$OUTDIR/replay/crashes.json" --timeout 3 --max-cases 10000 || exit 22; fi
python3 /opt/ssdb/protocol_smoke.py --report "$OUTDIR/protocol-smoke-after.json" || exit 23
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/post-seed-check.txt" || exit 24
/opt/ssdb/stop-services.sh
python3 - <<'PY' >"$OUTDIR/listener-shutdown.txt"
import socket
s=socket.socket(); s.settimeout(.5); rc=s.connect_ex(('127.0.0.1',8888)); s.close()
if rc==0: raise SystemExit('SSDB listener remained open')
print('listener_closed=true')
PY
if [[ $FUZZ_STATUS -ne 0 ]]; then echo "AFLNet campaign failed (exit=$FUZZ_STATUS)" >&2; exit 20; fi
exit 0

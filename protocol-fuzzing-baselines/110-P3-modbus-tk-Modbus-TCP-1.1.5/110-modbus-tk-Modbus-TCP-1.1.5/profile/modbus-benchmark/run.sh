#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/modbus-formal}
DURATION=${2:-1800}
KIND=${3:-${TARGET_KIND:-libmodbus}}
BUNDLED_SEEDS=/opt/modbus/seeds
SEEDS="$OUTDIR/seed-source"
FUZZER=/opt/aflnet/afl-fuzz
case "$KIND" in
  libmodbus) PORT=1502; VERSION='libmodbus 3.2.0'; LOCK=/opt/modbus/libmodbus-BUILD-LOCK.txt ;;
  modbus-tk) PORT=1503; VERSION='modbus-tk 1.1.5'; LOCK=/opt/modbus/modbus-tk-BUILD-LOCK.txt ;;
  *) echo "unknown TARGET_KIND: $KIND" >&2; exit 2 ;;
esac
export TARGET_KIND=$KIND
[[ -x $FUZZER && -d $BUNDLED_SEEDS && $DURATION =~ ^[0-9]+$ ]] || { echo 'AFLNet, seed corpus or duration is invalid' >&2; exit 2; }
if [[ -e $OUTDIR ]] && [[ -n $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "result directory is not empty: $OUTDIR" >&2; exit 2; fi
mkdir -p "$OUTDIR" "$OUTDIR/campaign" "$OUTDIR/source" "$OUTDIR/replay" "$OUTDIR/target" "$OUTDIR/target-logs" "$OUTDIR/target-runtime" "$OUTDIR/fuzz-seeds" "$SEEDS"
cleanup() { local rc=$?; /opt/modbus/stop-services.sh || true; chmod -R a+rX "$OUTDIR" 2>/dev/null || true; return "$rc"; }
trap cleanup EXIT
export WORKDIR="$OUTDIR/target-runtime" TARGET_LOG_DIR="$OUTDIR/target-logs" RESET_LOG="$OUTDIR/reset-hook-events.csv"
printf 'timestamp_utc,elapsed_ms,result\n' >"$RESET_LOG"
MODBUS_SEEDS_DIR="$SEEDS" python3 /opt/modbus/make-seeds.py >"$OUTDIR/seed-generation.txt" || exit 10
cmp "$BUNDLED_SEEDS/SHA256SUMS" "$SEEDS/SHA256SUMS" || exit 11
(cd "$BUNDLED_SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/bundled-seed-check.txt" || exit 11
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/seed-check.txt" || exit 11
cp "$SEEDS"/*.raw "$OUTDIR/fuzz-seeds/"
cp "$LOCK" "$OUTDIR/BUILD-LOCK.txt"
cp /opt/modbus/AFLNET-SHARED-LIBRARIES.txt /opt/modbus/runtime-aflnet-ldd.txt /opt/modbus/runtime-packages.txt "$OUTDIR/"
cp /opt/modbus/README.md /opt/modbus/ACCEPTANCE.md /opt/modbus/requirements.txt /opt/modbus/Dockerfile "$OUTDIR/"
cp /opt/modbus/make-seeds.py /opt/modbus/run_aflnet_timed.py /opt/modbus/start-services.sh /opt/modbus/stop-services.sh /opt/modbus/reset-target.sh /opt/modbus/protocol_smoke.py /opt/modbus/replay_queue.py /opt/modbus/run.sh "$OUTDIR/"
cp /opt/modbus/source/* "$OUTDIR/source/"
if [[ $KIND == libmodbus ]]; then
  cp /opt/modbus/libmodbus-v3.2.0.tar.gz /opt/modbus/libmodbus-SOURCE-SHA256SUMS "$OUTDIR/source/"
  cp /opt/modbus/libmodbus-SHARED-LIBRARIES.txt /opt/modbus/runtime-libmodbus-ldd.txt "$OUTDIR/"
else
  cp /opt/modbus/modbus_tk-1.1.5.tar.gz "$OUTDIR/source/"
fi
cp /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay /opt/aflnet/modbus_aflnet.c "$OUTDIR/target/"
cp /opt/modbus/modbus-parser-test /opt/modbus/source/parser-test.c "$OUTDIR/target/"
if [[ $KIND == libmodbus ]]; then
  cp /opt/modbus/libmodbus-server /opt/modbus/libmodbus-version.txt /opt/modbus/runtime-libmodbus-ldd.txt "$OUTDIR/target/"
else
  cp /opt/modbus/modbus_tk_server.py "$OUTDIR/target/"
  cp -a /opt/modbus/python/modbus_tk "$OUTDIR/target/"
fi
cp "$SEEDS/SHA256SUMS" "$OUTDIR/seed-manifest.txt"
cp "$SEEDS"/*.raw "$OUTDIR/"
/opt/modbus/modbus-parser-test >"$OUTDIR/parser-test.txt" 2>&1 || exit 12
python3 /opt/modbus/protocol_smoke.py --report "$OUTDIR/protocol-smoke-before.json" || exit 13
python3 /opt/modbus/replay_queue.py "$SEEDS" "$OUTDIR/replay/pre-seed.json" --timeout 2 --max-cases 10000 || exit 14
printf 'implementation=%s\nprotocol=Modbus/TCP MBAP-framed request/response ADUs\nfuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732 with a custom MODBUS parser\nfeedback=black-box response function/exception states; target source coverage is not claimed\nreset=restart the selected target service before every testcase; log reset latency\nnetwork=loopback-only inside a Docker container launched with --network none\nseed_basis=deterministic FC01/02/03/04/05/06/0F/10/16/17 requests, pipelining, illegal function, invalid length and truncated ADU\nrequested_mutation_seconds=%s\n' "$VERSION" "$DURATION" >"$OUTDIR/run-method.txt"
date -u +%FT%TZ >"$OUTDIR/run-start-utc.txt"
export AFL_NO_FORKSRV=1 AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION + 720))s" python3 /opt/modbus/run_aflnet_timed.py "$DURATION" "$OUTDIR/aflnet.log" "$OUTDIR/duration-control.json" -- "$FUZZER" -n -d -i "$OUTDIR/fuzz-seeds" -o "$OUTDIR/campaign" -N "tcp://127.0.0.1/${PORT}" -P MODBUS -E -q 3 -s 3 -R -K -D 100000 -W 250 -w 250000 -m none -t 5000+ -c /opt/modbus/reset-target.sh -- /bin/sleep 86400
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ >"$OUTDIR/run-end-utc.txt"
printf '%s\n' "$FUZZ_STATUS" >"$OUTDIR/fuzzer-exit-code.txt"
if [[ -f $OUTDIR/campaign/fuzzer_stats ]]; then
  cp "$OUTDIR/campaign/fuzzer_stats" "$OUTDIR/fuzzer-stats.txt"
  grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "$OUTDIR/fuzzer-stats.txt" >"$OUTDIR/fuzzer-summary.txt" || true
fi
[[ ! -f $OUTDIR/campaign/plot_data ]] || cp "$OUTDIR/campaign/plot_data" "$OUTDIR/plot-data.csv"
python3 /opt/modbus/replay_queue.py "$OUTDIR/campaign/queue" "$OUTDIR/replay/queue.json" --timeout 2 --max-cases 10000 || exit 21
if [[ -d $OUTDIR/campaign/crashes ]]; then python3 /opt/modbus/replay_queue.py "$OUTDIR/campaign/crashes" "$OUTDIR/replay/crashes.json" --timeout 2 --max-cases 10000 || exit 22; fi
python3 /opt/modbus/protocol_smoke.py --report "$OUTDIR/protocol-smoke-after.json" || exit 23
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/post-seed-check.txt" || exit 24
/opt/modbus/stop-services.sh
python3 - "$PORT" >"$OUTDIR/listener-shutdown.txt" <<'PY'
import socket, sys
port = int(sys.argv[1]); s = socket.socket(); s.settimeout(.5); rc = s.connect_ex(('127.0.0.1', port)); s.close()
if rc == 0: raise SystemExit(f'listener still open on {port}')
print('listener_closed=true')
PY
if [[ $FUZZ_STATUS -ne 0 ]]; then echo "AFLNet campaign did not complete successfully (exit=$FUZZ_STATUS)" >&2; exit 20; fi
exit 0

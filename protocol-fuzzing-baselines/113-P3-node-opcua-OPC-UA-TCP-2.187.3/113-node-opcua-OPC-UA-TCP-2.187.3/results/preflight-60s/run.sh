#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/formal}
DURATION=${2:-1800}
SEEDS="$OUTDIR/seed-source"
FUZZER=/opt/aflnet/afl-fuzz
[[ -x $FUZZER && $DURATION =~ ^[0-9]+$ ]] || { echo 'AFLNet or duration is invalid' >&2; exit 2; }
if [[ -e $OUTDIR ]] && [[ -n $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "result directory is not empty: $OUTDIR" >&2; exit 2; fi
mkdir -p "$OUTDIR" "$OUTDIR/campaign" "$OUTDIR/replay" "$OUTDIR/target" "$OUTDIR/target-logs" "$OUTDIR/target-runtime" "$OUTDIR/fuzz-seeds" "$SEEDS"
cleanup() { local rc=$?; /opt/node-opcua-bench/stop-services.sh || true; chmod -R a+rX "$OUTDIR" 2>/dev/null || true; return "$rc"; }
trap cleanup EXIT
export WORKDIR="$OUTDIR/target-runtime" TARGET_LOG_DIR="$OUTDIR/target-logs" RESET_LOG="$OUTDIR/reset-hook-events.csv"
printf 'timestamp_utc,elapsed_ms,result\n' >"$RESET_LOG"
OPCUA_SOURCE_CORPUS=/opt/node-opcua-bench/seeds/source-corpus OPCUA_SEEDS_DIR="$SEEDS" python3 /opt/node-opcua-bench/make-seeds.py >"$OUTDIR/seed-generation.txt" || exit 10
(cd /opt/node-opcua-bench/seeds/source-corpus && sha256sum -c SHA256SUMS) >"$OUTDIR/source-corpus-check.txt" || exit 11
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/seed-check.txt" || exit 11
cp "$SEEDS"/*.raw "$OUTDIR/fuzz-seeds/"
cp "$SEEDS/SHA256SUMS" "$OUTDIR/seed-manifest.txt"
cp "$SEEDS/SEED-INDEX.tsv" "$OUTDIR/SEED-INDEX.tsv"
cp /opt/node-opcua-bench/BUILD-LOCK.txt /opt/node-opcua-bench/AFLNET-SHARED-LIBRARIES.txt /opt/node-opcua-bench/runtime-aflnet-ldd.txt /opt/node-opcua-bench/runtime-node-ldd.txt /opt/node-opcua-bench/runtime-packages.txt /opt/node-opcua-bench/npm-dependency-tree.json "$OUTDIR/"
cp /opt/node-opcua-bench/README.md /opt/node-opcua-bench/ACCEPTANCE.md /opt/node-opcua-bench/package.json /opt/node-opcua-bench/package-lock.json /opt/node-opcua-bench/Dockerfile "$OUTDIR/"
cp /opt/node-opcua-bench/*.py /opt/node-opcua-bench/*.sh /opt/node-opcua-bench/*.mjs "$OUTDIR/"
cp -a /opt/node-opcua-bench/source/. "$OUTDIR/source/"
cp -a /opt/node-opcua-bench/seeds/source-corpus "$OUTDIR/bundled-source-corpus"
cp /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay /opt/aflnet/opcua_aflnet.c "$OUTDIR/target/"
cp /opt/node-opcua-bench/opcua-parser-test "$OUTDIR/target/"
node -p "require('./node_modules/node-opcua/package.json').version" >"$OUTDIR/target-version.txt" || exit 12
/opt/node-opcua-bench/opcua-parser-test >"$OUTDIR/parser-test.txt" 2>&1 || exit 12
/opt/node-opcua-bench/reset-target.sh || exit 13
node /opt/node-opcua-bench/protocol_smoke.mjs --report "$OUTDIR/protocol-smoke-before.json" || exit 14
python3 /opt/node-opcua-bench/replay_queue.py "$SEEDS" "$OUTDIR/replay/pre-seed.json" --timeout 2 --max-cases 10000 || exit 15
python3 /opt/node-opcua-bench/validate_replay.py "$OUTDIR/SEED-INDEX.tsv" "$OUTDIR/replay/pre-seed.json" >"$OUTDIR/replay/pre-seed-gate.txt" || exit 16
/opt/node-opcua-bench/stop-services.sh
printf 'implementation=node-opcua 2.187.3\nprotocol=OPC UA Binary over TCP (UACP/UASC); SecurityPolicy None only\nfuzzer=AFLNet ProFuzzBench snapshot 0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732 with OPC UA UACP parser\nfeedback=black-box ACK/ERR/OPN/CLO and MSG service response type IDs; target source coverage is not claimed\nreset=restart the selected node-opcua server before every testcase; record reset latency\nnetwork=loopback-only inside a Docker container launched with --network none\nseed_basis=upstream open62541 HEL/OPN/MSG/CLO fixtures; strip only external OSS-Fuzz trailer; retarget ChannelId=2/TokenId=1 and fresh OPN->MSG/CLO sequence 1->2\nrequested_mutation_seconds=%s\n' "$DURATION" >"$OUTDIR/run-method.txt"
date -u +%FT%TZ >"$OUTDIR/run-start-utc.txt"
export AFL_NO_FORKSRV=1 AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION + 720))s" python3 /opt/node-opcua-bench/run_aflnet_timed.py "$DURATION" "$OUTDIR/aflnet.log" "$OUTDIR/duration-control.json" -- "$FUZZER" -n -d -i "$OUTDIR/fuzz-seeds" -o "$OUTDIR/campaign" -N tcp://127.0.0.1/4841 -P OPCUA -E -q 3 -s 3 -R -K -D 100000 -W 250 -w 250000 -m none -t 5000+ -c /opt/node-opcua-bench/reset-target.sh -- /bin/sleep 86400
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ >"$OUTDIR/run-end-utc.txt"
printf '%s\n' "$FUZZ_STATUS" >"$OUTDIR/fuzzer-exit-code.txt"
if [[ -f $OUTDIR/campaign/fuzzer_stats ]]; then
  cp "$OUTDIR/campaign/fuzzer_stats" "$OUTDIR/fuzzer-stats.txt"
  grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "$OUTDIR/fuzzer-stats.txt" >"$OUTDIR/fuzzer-summary.txt" || true
fi
[[ ! -f $OUTDIR/campaign/plot_data ]] || cp "$OUTDIR/campaign/plot_data" "$OUTDIR/plot-data.csv"
python3 /opt/node-opcua-bench/replay_queue.py "$OUTDIR/campaign/queue" "$OUTDIR/replay/queue.json" --timeout 2 --max-cases 10000 || exit 21
if [[ -d $OUTDIR/campaign/crashes ]]; then python3 /opt/node-opcua-bench/replay_queue.py "$OUTDIR/campaign/crashes" "$OUTDIR/replay/crashes.json" --timeout 2 --max-cases 10000 || exit 22; fi
/opt/node-opcua-bench/reset-target.sh || exit 23
node /opt/node-opcua-bench/protocol_smoke.mjs --report "$OUTDIR/protocol-smoke-after.json" || exit 23
(cd "$SEEDS" && sha256sum -c SHA256SUMS) >"$OUTDIR/post-seed-check.txt" || exit 24
/opt/node-opcua-bench/stop-services.sh
python3 - 4841 >"$OUTDIR/listener-shutdown.txt" <<'PY'
import socket, sys
port = int(sys.argv[1]); s = socket.socket(); s.settimeout(.5); rc = s.connect_ex(('127.0.0.1', port)); s.close()
if rc == 0: raise SystemExit(f'listener still open on {port}')
print('listener_closed=true')
PY
if [[ $FUZZ_STATUS -ne 0 ]]; then echo "AFLNet campaign did not complete successfully (exit=$FUZZ_STATUS)" >&2; exit 20; fi
exit 0

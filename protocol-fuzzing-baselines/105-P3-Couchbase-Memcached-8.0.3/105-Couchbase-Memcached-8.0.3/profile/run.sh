#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/couchbase-105-formal}
DURATION=${2:-1800}
SEEDS=/opt/couchbase/profile/seeds
DICT=/opt/couchbase/profile/source/memcached-binary.dict
FUZZER=/opt/aflnet/afl-fuzz
[[ -x ${FUZZER} && -f ${DICT} ]] || { echo "AFLNet or binary-protocol dictionary missing" >&2; exit 2; }
[[ -d ${SEEDS} && ${DURATION} =~ ^[0-9]+$ ]] || { echo "seed directory or duration invalid" >&2; exit 2; }
if [[ -e ${OUTDIR} ]] && [[ -n $(find "${OUTDIR}" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then
  echo "Output directory is nonempty: ${OUTDIR}; use a fresh path" >&2; exit 2
fi
mkdir -p "${OUTDIR}/preflight/seed-campaign/queue" "${OUTDIR}/aflnet-input" "${OUTDIR}/target"
python3 /opt/couchbase/profile/make-seeds.py > "${OUTDIR}/seed-generation.txt" || exit 10
(cd "${SEEDS}" && sha256sum -c SHA256SUMS) > "${OUTDIR}/seed-check.txt" || exit 11
cp /opt/couchbase/locks/BUILD-LOCK.txt /opt/couchbase/locks/BUILD-SHA256SUMS \
  /opt/couchbase/locks/BUILD-PACKAGES.txt /opt/couchbase/locks/AFLNET-LDD.txt \
  /opt/couchbase/locks/RUNTIME-SHA256SUMS /opt/couchbase/locks/RUNTIME-PACKAGES.txt \
  /opt/couchbase/locks/RUNTIME-AFLNET-LDD.txt "${OUTDIR}/"
cp /opt/couchbase/source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz "${OUTDIR}/"
cp /opt/couchbase/profile/source/SHA256SUMS /opt/couchbase/profile/source/couchbase_binary_aflnet.c \
  /opt/couchbase/profile/source/*.patch /opt/couchbase/profile/source/memcached-binary.dict "${OUTDIR}/"
cp /opt/couchbase/profile/tests/parser-test.c "${OUTDIR}/" || exit 30
cp /opt/aflnet/afl-fuzz /opt/aflnet/afl-replay /opt/aflnet/aflnet-replay \
  /opt/aflnet/couchbase_binary_aflnet.c "${OUTDIR}/target/"
cp "${SEEDS}/SHA256SUMS" "${OUTDIR}/seed-manifest.txt"
cp "${SEEDS}"/*.raw "${OUTDIR}/"
cp "${SEEDS}"/*.raw "${OUTDIR}/preflight/seed-campaign/queue/"
cp "${SEEDS}"/*.raw "${OUTDIR}/aflnet-input/"
if [[ -f /results/target-image-id.txt ]]; then cp /results/target-image-id.txt "${OUTDIR}/"; fi

python3 /opt/couchbase/profile/protocol_smoke.py "${OUTDIR}/preflight/protocol-smoke" || exit 12
COUCHBASE_REPLAY_TIMEOUT=6 python3 /opt/couchbase/profile/replay_queue.py \
  "${OUTDIR}/preflight/seed-campaign" "${OUTDIR}/preflight/seed-replay" 10000 || exit 13
echo 'protocol=Couchbase Server 8.0.3 Memcached binary KV (classic 0x80/0x81) over TCP' > "${OUTDIR}/run-method.txt"
echo 'target=official couchbase/server:8.0.3 in a separate container on an internal network without external routing; fuzzer shares target network namespace' >> "${OUTDIR}/run-method.txt"
echo 'feedback=AFLNet -n black-box response-state parser; Couchbase source coverage unavailable' >> "${OUTDIR}/run-method.txt"
echo 'target_lifecycle=one persistent single-node Couchbase process; ephemeral bucket reset before each testcase through the authenticated Couchbase management REST bucket flush endpoint; per-testcase TCP connection and AFLNet sleep-child reset' >> "${OUTDIR}/run-method.txt"
echo 'network=internal Docker network without external routing; fuzzer shares only the target container network namespace' >> "${OUTDIR}/run-method.txt"
echo 'timeouts=AFLNet testcase timeout 90000ms includes the REST reset hook; each network send/receive has a 500000us socket timeout and 1000ms poll window' >> "${OUTDIR}/run-method.txt"
export COUCHBASE_RESET_TIMEOUT=${COUCHBASE_RESET_TIMEOUT:-60}
export COUCHBASE_RESET_LOG=${OUTDIR}/reset-hook-events.csv
printf 'started_utc,elapsed_ms,result,exit_code\n' > "${COUCHBASE_RESET_LOG}"
echo "duration_seconds=${DURATION}" >> "${OUTDIR}/run-method.txt"
date -u +%FT%TZ > "${OUTDIR}/run-start-utc.txt"
date +%s%N > "${OUTDIR}/campaign-start-monotonic-ns.txt"
export AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION + 720))s" \
  python3 /opt/couchbase/profile/run_aflnet_timed.py "${DURATION}" "${OUTDIR}/aflnet.log" "${OUTDIR}/duration-control.json" -- \
  "${FUZZER}" -n -d -i "${OUTDIR}/aflnet-input" -x "${DICT}" \
  -o "${OUTDIR}/aflnet-campaign" -N "tcp://127.0.0.1/11210" -P COUCHBASE -E \
  -q 3 -s 3 -R -K -D 500000 -W 1000 -w 500000 -m none -t 90000+ \
  -c /opt/couchbase/profile/clean.sh -- /bin/sleep 86400
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ > "${OUTDIR}/run-end-utc.txt"
date +%s%N > "${OUTDIR}/campaign-end-monotonic-ns.txt"
python3 -c 'import pathlib,sys; print(f"{(int(pathlib.Path(sys.argv[2]).read_text())-int(pathlib.Path(sys.argv[1]).read_text()))/1e9:.3f}")' \
  "${OUTDIR}/campaign-start-monotonic-ns.txt" "${OUTDIR}/campaign-end-monotonic-ns.txt" > "${OUTDIR}/campaign-duration-seconds.txt"
printf '%s\n' "${FUZZ_STATUS}" > "${OUTDIR}/fuzzer-exit-code.txt"
if [[ -f ${OUTDIR}/aflnet-campaign/fuzzer_stats ]]; then cp "${OUTDIR}/aflnet-campaign/fuzzer_stats" "${OUTDIR}/fuzzer-stats.txt"; fi
grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' \
  "${OUTDIR}/fuzzer-stats.txt" > "${OUTDIR}/fuzzer-summary.txt" 2>/dev/null || true
if [[ -s ${OUTDIR}/aflnet-campaign/plot_data ]]; then cp "${OUTDIR}/aflnet-campaign/plot_data" "${OUTDIR}/plot-data.csv"; fi
COUCHBASE_REPLAY_TIMEOUT=6 python3 /opt/couchbase/profile/replay_queue.py \
  "${OUTDIR}/aflnet-campaign" "${OUTDIR}/post-replay" 10000 || exit 21
python3 /opt/couchbase/profile/protocol_smoke.py "${OUTDIR}/post-smoke" || exit 22
(cd "${SEEDS}" && sha256sum -c SHA256SUMS) > "${OUTDIR}/post-seed-check.txt" || exit 23
if [[ ${FUZZ_STATUS} -ne 0 ]]; then echo "AFLNet did not finish its configured duration cleanly (exit=${FUZZ_STATUS})" >&2; exit "${FUZZ_STATUS}"; fi
exit "${FUZZ_STATUS}"

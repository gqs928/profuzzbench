#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/garnet-102-formal}
DURATION=${2:-1800}
OPTIONS=${3:-}
INPUTS=/opt/garnet/profile/seeds
DICT=/opt/garnet/profile/redis.dict
FUZZER=/opt/aflnet/afl-fuzz
STARTER=/opt/garnet/profile/start-garnet.sh
PORT=6379
[[ -x ${FUZZER} && -x ${STARTER} ]] || { echo "AFLNet or Garnet launcher missing" >&2; exit 2; }
[[ -d ${INPUTS} && -f ${DICT} ]] || { echo "RESP corpus or dictionary missing" >&2; exit 2; }
grep -a -q REDIS "${FUZZER}" || { echo "AFLNet REDIS RESP parser missing" >&2; exit 2; }
[[ ${DURATION} =~ ^[0-9]+$ ]] || { echo "duration must be integer seconds" >&2; exit 2; }
if [[ -e ${OUTDIR} ]] && [[ -n $(find "${OUTDIR}" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "Output directory is nonempty: ${OUTDIR}; use a fresh path" >&2; exit 2; fi
mkdir -p "${OUTDIR}"
CAMPAIGN="${OUTDIR}/aflnet-campaign"
mkdir -p "${OUTDIR}/preflight" "${OUTDIR}/seed-campaign/queue" "${OUTDIR}/target"
(cd "${INPUTS}" && sha256sum -c SHA256SUMS) > "${OUTDIR}/seed-check.txt" || exit 10
cp /opt/garnet/locks/BUILD-LOCK.txt /opt/garnet/locks/BUILD-SHA256SUMS /opt/garnet/locks/BUILD-PACKAGES.txt /opt/garnet/locks/AFLNET-LDD.txt "${OUTDIR}/"
cp /opt/garnet/locks/RUNTIME-SHA256SUMS /opt/garnet/locks/RUNTIME-PACKAGES.txt "${OUTDIR}/"
cp /opt/garnet/source/commit.txt /opt/garnet/source/garnet-v2.2.13.tar.gz "${OUTDIR}/"
cp -a /opt/garnet/publish/. "${OUTDIR}/target/"
cp /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c "${OUTDIR}/target/"
cp "${INPUTS}/SHA256SUMS" "${OUTDIR}/seed-manifest.txt"
cp "${INPUTS}"/*.raw "${OUTDIR}/"
cp "${INPUTS}"/*.raw "${OUTDIR}/seed-campaign/queue/"
mkdir -p "${OUTDIR}/aflnet-input"
cp "${INPUTS}"/*.raw "${OUTDIR}/aflnet-input/"
python3 /opt/garnet/profile/protocol_smoke.py "${OUTDIR}/preflight/protocol-smoke" || exit 11
python3 /opt/garnet/profile/replay_queue.py "${OUTDIR}/seed-campaign" "${OUTDIR}/preflight/seed-replay" 10000 || exit 12
echo 'protocol=Redis RESP2/RESP3 over TCP' > "${OUTDIR}/run-method.txt"
echo 'target=Garnet v2.2.13 official source build' >> "${OUTDIR}/run-method.txt"
echo 'fuzzer=AFLNet with REDIS request/response parser' >> "${OUTDIR}/run-method.txt"
echo 'feedback=black-box response-state paths (-n); Garnet source coverage unavailable' >> "${OUTDIR}/run-method.txt"
echo 'target_lifecycle=restart server process for each testcase (-K); no persistence/AOF' >> "${OUTDIR}/run-method.txt"
echo "loopback=127.0.0.1:${PORT}" >> "${OUTDIR}/run-method.txt"
echo 'network=container network disabled' >> "${OUTDIR}/run-method.txt"
echo "duration_seconds=${DURATION}" >> "${OUTDIR}/run-method.txt"
date -u +%FT%TZ > "${OUTDIR}/run-start-utc.txt"
date +%s%N > "${OUTDIR}/campaign-start-monotonic-ns.txt"
export AFL_NO_FORKSRV=1 AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
read -r -a EXTRA_OPTIONS <<< "${OPTIONS}"
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION + 720))s" python3 /opt/garnet/profile/run_aflnet_timed.py "${DURATION}" "${OUTDIR}/aflnet.log" "${OUTDIR}/duration-control.json" -- "${FUZZER}" -n -d -i "${OUTDIR}/aflnet-input" -x "${DICT}" -o "${CAMPAIGN}" -N "tcp://127.0.0.1/${PORT}" -P REDIS -E -q 3 -s 3 -R -K -D 500000 -W 1000 -w 500000 -m none -t 5000+ -c /opt/garnet/profile/clean.sh "${EXTRA_OPTIONS[@]}" -- /bin/bash "${STARTER}"
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ > "${OUTDIR}/run-end-utc.txt"
date +%s%N > "${OUTDIR}/campaign-end-monotonic-ns.txt"
python3 -c 'import pathlib,sys; print(f"{(int(pathlib.Path(sys.argv[2]).read_text())-int(pathlib.Path(sys.argv[1]).read_text()))/1e9:.3f}")' "${OUTDIR}/campaign-start-monotonic-ns.txt" "${OUTDIR}/campaign-end-monotonic-ns.txt" > "${OUTDIR}/campaign-duration-seconds.txt"
printf '%s\n' "${FUZZ_STATUS}" > "${OUTDIR}/fuzzer-exit-code.txt"
if [[ -f ${CAMPAIGN}/fuzzer_stats ]]; then cp "${CAMPAIGN}/fuzzer_stats" "${OUTDIR}/fuzzer-stats.txt"; fi
grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "${OUTDIR}/fuzzer-stats.txt" > "${OUTDIR}/fuzzer-summary.txt" 2>/dev/null || true
if [[ -s ${CAMPAIGN}/plot_data ]]; then cp "${CAMPAIGN}/plot_data" "${OUTDIR}/plot-data.csv"; fi
python3 /opt/garnet/profile/replay_queue.py "${CAMPAIGN}" "${OUTDIR}/post-replay" 10000 || exit 21
python3 /opt/garnet/profile/protocol_smoke.py "${OUTDIR}/post-smoke" || exit 22
(cd "${INPUTS}" && sha256sum -c SHA256SUMS) > "${OUTDIR}/post-seed-check.txt" || exit 23
if [[ ${FUZZ_STATUS} -ne 0 ]]; then echo "AFLNet did not finish its configured duration cleanly (exit=${FUZZ_STATUS})" >&2; exit "${FUZZ_STATUS}"; fi
exit "${FUZZ_STATUS}"

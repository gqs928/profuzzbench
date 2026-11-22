#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/valkey-104-formal}
DURATION=${2:-1800}
OPTIONS=${3:-}
INPUTS=/opt/valkey/profile/seeds
DICT=/opt/valkey/profile/redis.dict
FUZZER=/opt/aflnet/afl-fuzz
STARTER=/opt/valkey/profile/start-valkey.sh
PORT=6379
[[ -x ${FUZZER} && -x ${STARTER} && -x /opt/valkey/valkey-server ]] || { echo "AFLNet or Valkey missing" >&2; exit 2; }
[[ -d ${INPUTS} && -f ${DICT} ]] || { echo "RESP corpus or dictionary missing" >&2; exit 2; }
grep -a -q REDIS "${FUZZER}" || { echo "AFLNet Redis RESP parser missing" >&2; exit 2; }
[[ ${DURATION} =~ ^[0-9]+$ ]] || { echo "duration must be integer seconds" >&2; exit 2; }
if [[ -e ${OUTDIR} ]] && [[ -n $(find "${OUTDIR}" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "Output directory is nonempty: ${OUTDIR}; use a fresh path" >&2; exit 2; fi
mkdir -p "${OUTDIR}" "${OUTDIR}/preflight" "${OUTDIR}/seed-campaign/queue" "${OUTDIR}/target" "${OUTDIR}/aflnet-input"
(cd "${INPUTS}" && sha256sum -c SHA256SUMS) > "${OUTDIR}/seed-check.txt" || exit 10
cp /opt/valkey/locks/BUILD-LOCK.txt /opt/valkey/locks/BUILD-SHA256SUMS /opt/valkey/locks/BUILD-PACKAGES.txt /opt/valkey/locks/VALKEY-LDD.txt /opt/valkey/locks/AFLNET-LDD.txt "${OUTDIR}/"
cp /opt/valkey/locks/RUNTIME-SHA256SUMS /opt/valkey/locks/RUNTIME-PACKAGES.txt /opt/valkey/locks/RUNTIME-VALKEY-LDD.txt /opt/valkey/locks/RUNTIME-AFLNET-LDD.txt "${OUTDIR}/"
cp /opt/valkey/source/valkey-9.1.3-source.tar.gz "${OUTDIR}/"
cat /opt/valkey/locks/BUILD-LOCK.txt | grep '^commit=' | cut -d= -f2 > "${OUTDIR}/commit.txt"
cp /opt/valkey/valkey-server /opt/aflnet/afl-fuzz /opt/aflnet/redis_aflnet.c "${OUTDIR}/target/"
cp "${INPUTS}/SHA256SUMS" "${OUTDIR}/seed-manifest.txt"
cp "${INPUTS}"/*.raw "${OUTDIR}/"
cp "${INPUTS}"/*.raw "${OUTDIR}/seed-campaign/queue/"
cp "${INPUTS}"/*.raw "${OUTDIR}/aflnet-input/"
python3 /opt/valkey/profile/protocol_smoke.py "${OUTDIR}/preflight/protocol-smoke" || exit 11
VALKEY_REPLAY_TIMEOUT=6 python3 /opt/valkey/profile/replay_queue.py "${OUTDIR}/seed-campaign" "${OUTDIR}/preflight/seed-replay" 10000 || exit 12
echo 'protocol=Redis RESP2/RESP3 over TCP' > "${OUTDIR}/run-method.txt"
echo 'target=Valkey 9.1.3 official source build' >> "${OUTDIR}/run-method.txt"
echo 'fuzzer=AFLNet with REDIS request/response parser' >> "${OUTDIR}/run-method.txt"
echo 'feedback=black-box response-state paths (-n); Valkey source coverage unavailable' >> "${OUTDIR}/run-method.txt"
echo 'target_lifecycle=restart server process for each testcase (-K); RDB/AOF disabled' >> "${OUTDIR}/run-method.txt"
echo "loopback=127.0.0.1:${PORT}; Valkey default event loop" >> "${OUTDIR}/run-method.txt"
echo 'network=container network disabled' >> "${OUTDIR}/run-method.txt"
echo "duration_seconds=${DURATION}" >> "${OUTDIR}/run-method.txt"
date -u +%FT%TZ > "${OUTDIR}/run-start-utc.txt"
date +%s%N > "${OUTDIR}/campaign-start-monotonic-ns.txt"
export AFL_FAST_CAL=1 AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
read -r -a EXTRA_OPTIONS <<< "${OPTIONS}"
set +e
timeout --signal=TERM --kill-after=120s "$((DURATION + 720))s" python3 /opt/valkey/profile/run_aflnet_timed.py "${DURATION}" "${OUTDIR}/aflnet.log" "${OUTDIR}/duration-control.json" -- "${FUZZER}" -n -d -i "${OUTDIR}/aflnet-input" -x "${DICT}" -o "${OUTDIR}/aflnet-campaign" -N "tcp://127.0.0.1/${PORT}" -P REDIS -E -q 3 -s 3 -R -K -D 500000 -W 1000 -w 500000 -m none -t 5000+ -c /opt/valkey/profile/clean.sh "${EXTRA_OPTIONS[@]}" -- /bin/bash "${STARTER}"
FUZZ_STATUS=$?
set -e
date -u +%FT%TZ > "${OUTDIR}/run-end-utc.txt"
date +%s%N > "${OUTDIR}/campaign-end-monotonic-ns.txt"
python3 -c 'import pathlib,sys; print(f"{(int(pathlib.Path(sys.argv[2]).read_text())-int(pathlib.Path(sys.argv[1]).read_text()))/1e9:.3f}")' "${OUTDIR}/campaign-start-monotonic-ns.txt" "${OUTDIR}/campaign-end-monotonic-ns.txt" > "${OUTDIR}/campaign-duration-seconds.txt"
printf '%s\n' "${FUZZ_STATUS}" > "${OUTDIR}/fuzzer-exit-code.txt"
if [[ -f ${OUTDIR}/aflnet-campaign/fuzzer_stats ]]; then cp "${OUTDIR}/aflnet-campaign/fuzzer_stats" "${OUTDIR}/fuzzer-stats.txt"; fi
grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "${OUTDIR}/fuzzer-stats.txt" > "${OUTDIR}/fuzzer-summary.txt" 2>/dev/null || true
if [[ -s ${OUTDIR}/aflnet-campaign/plot_data ]]; then cp "${OUTDIR}/aflnet-campaign/plot_data" "${OUTDIR}/plot-data.csv"; fi
VALKEY_REPLAY_TIMEOUT=6 python3 /opt/valkey/profile/replay_queue.py "${OUTDIR}/aflnet-campaign" "${OUTDIR}/post-replay" 10000 || exit 21
if [[ -d ${OUTDIR}/aflnet-campaign/replayable-hangs ]]; then
  VALKEY_REPLAY_TIMEOUT=6 python3 /opt/valkey/profile/triage_hangs.py \
    "${OUTDIR}/aflnet-campaign/replayable-hangs" "${OUTDIR}/hang-triage" || exit 24
fi
python3 /opt/valkey/profile/protocol_smoke.py "${OUTDIR}/post-smoke" || exit 22
(cd "${INPUTS}" && sha256sum -c SHA256SUMS) > "${OUTDIR}/post-seed-check.txt" || exit 23
if [[ ${FUZZ_STATUS} -ne 0 ]]; then echo "AFLNet did not finish its configured duration cleanly (exit=${FUZZ_STATUS})" >&2; exit "${FUZZ_STATUS}"; fi
exit "${FUZZ_STATUS}"

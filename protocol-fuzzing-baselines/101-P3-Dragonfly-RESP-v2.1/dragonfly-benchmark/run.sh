#!/usr/bin/env bash
set -uo pipefail
OUTDIR=${1:-/results/dragonfly-101-formal}
DURATION=${2:-1800}
SEEDS=/opt/dragonfly/profile/seeds
TARGET=/opt/dragonfly/dragonfly
SMOKE_TARGET=/opt/dragonfly/dragonfly-smoke
FUZZER=$(command -v afl-fuzz || true)
REPLAY=/opt/dragonfly/profile/replay.py
SMOKE=/opt/dragonfly/profile/protocol_smoke.py
PORT=${PORT:-6379}
[[ -x ${FUZZER} ]] || { echo "afl-fuzz not found" >&2; exit 2; }
[[ -x ${TARGET} ]] || { echo "Dragonfly target not found" >&2; exit 2; }
[[ -d ${SEEDS} ]] || { echo "seed corpus not found" >&2; exit 2; }
[[ ${DURATION} =~ ^[0-9]+$ ]] || { echo "duration must be integer seconds" >&2; exit 2; }
if [[ -e ${OUTDIR} ]] && [[ -n $(find "${OUTDIR}" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null) ]]; then echo "Output directory is nonempty: ${OUTDIR}; use a fresh path" >&2; exit 2; fi
mkdir -p "${OUTDIR}/artifacts" "${OUTDIR}/replay" "${OUTDIR}/target"
make_evidence_readable() {
  find "${OUTDIR}" -mindepth 1 -type d -exec chmod a+rx {} + 2>/dev/null || true
  find "${OUTDIR}" -type f -exec chmod a+r {} + 2>/dev/null || true
}
trap make_evidence_readable EXIT
make_evidence_readable
(cd "${SEEDS}" && sha256sum -c SHA256SUMS --quiet) || exit 10
cp /opt/dragonfly/BUILD-LOCK.txt /opt/dragonfly/BUILD-SHA256SUMS /opt/dragonfly/SUBMODULES.txt /opt/dragonfly/SHARED-LIBRARIES.txt "${OUTDIR}/"
cp "${TARGET}" "${OUTDIR}/target/dragonfly"
cp "${SEEDS}/SHA256SUMS" "${OUTDIR}/seed-manifest.txt"
cp "${SEEDS}"/*.raw "${OUTDIR}/"
printf 'implementation=Dragonfly\nprotocol=Redis RESP2/RESP3\ntarget=upstream USE_AFL persistent-mode server adapter\n' > "${OUTDIR}/run-method.txt"
printf 'duration_seconds=%s\nengine=AFL++\nmode=native edge coverage, one testcase per process\nloop_limit=1\nbind=127.0.0.1\nnetwork=container loopback only; Docker network disabled\n' "${DURATION}" >> "${OUTDIR}/run-method.txt"
printf 'per_testcase_process_reset=true\n' >> "${OUTDIR}/run-method.txt"
printf 'persistence=disabled (no dbfilename; no dir)\n' >> "${OUTDIR}/run-method.txt"
"${REPLAY}" --target "${TARGET}" --corpus "${SEEDS}" --output "${OUTDIR}/replay/pre-seed.json" --mode queue --max-cases 10000 --port 6379 || exit 11
cp /opt/dragonfly/profile/README.md "${OUTDIR}/profile-readme.txt"
python3 "${SMOKE}" --target "${SMOKE_TARGET}" --port "${PORT}" --report "${OUTDIR}/protocol-smoke-before.json" || exit 12
date -u +%FT%TZ > "${OUTDIR}/run-start-utc.txt"
date +%s%N > "${OUTDIR}/campaign-start-monotonic-ns.txt"
export AFL_NO_UI=1 AFL_SKIP_CPUFREQ=1 AFL_NO_AFFINITY=1
export AFL_USE_ASAN=1 ASAN_OPTIONS=${ASAN_OPTIONS:-abort_on_error=1:symbolize=0:detect_leaks=0}
set +e
timeout --signal=INT --kill-after=60s "$((DURATION + 90))s" "${FUZZER}" -i "${SEEDS}" -o "${OUTDIR}/artifacts" -V "${DURATION}" -m none -t 2000+ -G 65536 -- "${TARGET}" --bind=127.0.0.1 --port=6379 --proactor_threads=1 --version_check=false --dbfilename= --afl_loop_limit=1 --logtostderr > "${OUTDIR}/afl-fuzz.log" 2>&1
FUZZER_STATUS=$?
set -e
date -u +%FT%TZ > "${OUTDIR}/run-end-utc.txt"
date +%s%N > "${OUTDIR}/campaign-end-monotonic-ns.txt"
python3 -c 'import pathlib,sys; print(f"{(int(pathlib.Path(sys.argv[2]).read_text())-int(pathlib.Path(sys.argv[1]).read_text()))/1e9:.3f}")' "${OUTDIR}/campaign-start-monotonic-ns.txt" "${OUTDIR}/campaign-end-monotonic-ns.txt" > "${OUTDIR}/campaign-duration-seconds.txt"
printf '%s\n' "${FUZZER_STATUS}" > "${OUTDIR}/fuzzer-exit-code.txt"
if [[ -f ${OUTDIR}/artifacts/default/fuzzer_stats ]]; then cp "${OUTDIR}/artifacts/default/fuzzer_stats" "${OUTDIR}/fuzzer_stats"; fi
grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs|cycles_done)[[:space:]]*:' "${OUTDIR}/fuzzer_stats" > "${OUTDIR}/fuzzer-summary.txt" 2>/dev/null || true
if [[ -d ${OUTDIR}/artifacts/default/queue ]]; then
  "${REPLAY}" --target "${TARGET}" --corpus "${OUTDIR}/artifacts/default/queue" --output "${OUTDIR}/replay/queue.json" --mode queue --max-cases 10000 --port 6379 || exit 21
fi
if [[ -d ${OUTDIR}/artifacts/default/crashes ]]; then
  "${REPLAY}" --target "${TARGET}" --corpus "${OUTDIR}/artifacts/default/crashes" --output "${OUTDIR}/replay/crashes.json" --mode crashes --max-cases 10000 --port 6379 || exit 22
fi
python3 "${SMOKE}" --target "${SMOKE_TARGET}" --port "${PORT}" --report "${OUTDIR}/protocol-smoke-after.json" || exit 23
if [[ ${FUZZER_STATUS} -ne 0 ]]; then echo "AFL++ did not finish its configured duration cleanly (exit=${FUZZER_STATUS})" >&2; exit 20; fi
exit 0

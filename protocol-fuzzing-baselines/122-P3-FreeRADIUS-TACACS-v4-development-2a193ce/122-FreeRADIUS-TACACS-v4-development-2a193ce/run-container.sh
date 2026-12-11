#!/usr/bin/env bash
set -euo pipefail

DURATION=${1:-1800}
SEED=${2:-1}
RESULTS=${RESULTS_DIR:-/results}
SEEDS=/opt/benchmark/seeds/corpus
CORPUS=${RESULTS}/corpus
mkdir -p "${RESULTS}/artifacts" "${CORPUS}"
if [[ -n "$(find "${CORPUS}" -mindepth 1 -maxdepth 1 -print -quit)" ]]; then
	 echo "results corpus directory is not empty: ${CORPUS}" >&2
	 exit 2
fi
cp -a "${SEEDS}/." "${CORPUS}/"
cp /opt/benchmark/seeds/SEED-MANIFEST.json "${RESULTS}/SEED-MANIFEST-initial.json"
cp /opt/benchmark/toolchain-lock.txt /opt/benchmark/clang-version.txt \
   /opt/benchmark/llvm-profdata-version.txt /opt/benchmark/config.log "${RESULTS}/"
cat > "${RESULTS}/run-parameters.txt" <<EOF
protocol=TACACS+
implementation=FreeRADIUS v4 development snapshot (unreleased)
source_commit=2a193ce9307aa548456efcbb4a873e0027531fe6
target=upstream fuzzer_tacacs / fr_tacacs_decode protocol test point
corpus=${CORPUS}
seed_corpus=/opt/benchmark/seeds/corpus
max_total_time_seconds=${DURATION}
seed=${SEED}
max_len=4096
timeout_seconds=5
memory_limit_mb=4096
sanitizers=address,undefined
coverage=LLVM source coverage instrumentation
build_flags=--enable-fuzzer --enable-address-sanitizer --enable-undefined-behaviour-sanitizer --enable-coverage
EOF

export LLVM_PROFILE_FILE="${RESULTS}/fuzz-%p.profraw"
set +e
timeout --signal=INT --kill-after=20s "$((DURATION + 30))s" \
  ./build/make/jlibtool --mode=execute ./build/bin/local/fuzzer_tacacs \
    -artifact_prefix="${RESULTS}/artifacts/" \
    -max_len=4096 -timeout=5 -rss_limit_mb=4096 \
    -max_total_time="${DURATION}" -seed="${SEED}" -print_final_stats=1 \
    "${CORPUS}" \
  > "${RESULTS}/fuzz.log" 2>&1
FUZZ_STATUS=$?
set -e
echo "fuzzer_exit_status=${FUZZ_STATUS}" >> "${RESULTS}/run-parameters.txt"

export LLVM_PROFILE_FILE="${RESULTS}/replay-%p.profraw"
set +e
./build/make/jlibtool --mode=execute ./build/bin/local/fuzzer_tacacs \
  -max_len=4096 -timeout=5 -seed="${SEED}" -runs=0 -print_final_stats=1 \
  "${CORPUS}" \
  > "${RESULTS}/replay.log" 2>&1
REPLAY_STATUS=$?
set -e
echo "final_corpus_replay_exit_status=${REPLAY_STATUS}" >> "${RESULTS}/run-parameters.txt"

shopt -s nullglob
PROFILES=("${RESULTS}"/fuzz-*.profraw)
if (( ${#PROFILES[@]} > 0 )); then
  llvm-profdata-18 merge -sparse "${PROFILES[@]}" -o "${RESULTS}/coverage.profdata"
  llvm-cov-18 report ./build/bin/local/fuzzer_tacacs \
    -object=./build/lib/local/.libs/libfreeradius-tacacs.so \
    -object=./build/lib/local/.libs/libfreeradius-util.so \
    -instr-profile="${RESULTS}/coverage.profdata" \
    -ignore-filename-regex='/(tests|fuzzer)/' \
    > "${RESULTS}/llvm-cov-report.txt" 2>&1 || true
fi

find "${CORPUS}" -maxdepth 1 -type f -print0 | sort -z | xargs -0 sha256sum \
  > "${RESULTS}/final-corpus-SHA256SUMS.txt"
echo "fuzzer_exit_status=${FUZZ_STATUS} replay_exit_status=${REPLAY_STATUS}"
if (( FUZZ_STATUS != 0 )); then
  exit "${FUZZ_STATUS}"
fi
exit "${REPLAY_STATUS}"

#!/usr/bin/env bash
set -euo pipefail

DURATION=${1:-1800}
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
cp /opt/benchmark/clang-version.txt /opt/benchmark/llvm-profdata-version.txt \
   /opt/benchmark/config.log /opt/benchmark/toolchain-lock.txt \
   /opt/benchmark/source-archive-SHA256SUMS.txt "${RESULTS}/"

cat > "${RESULTS}/run-parameters.txt" <<EOF
protocol=NTP
implementation=chrony 4.9
target=static parse_packet() in upstream ntp_core.c, reached via direct source inclusion as in chrony's own unit test
scope=packet header/version/length, extension-field framing and classification, NTPv3/v4 MAC boundaries
excluded=UDP receive, NTS cryptographic validation, network session/state, clock discipline
seed_files_in_package=$(find "${SEEDS}" -maxdepth 1 -type f -name '*.bin' | wc -l)
max_total_time_seconds=${DURATION}
max_len=1140
timeout_seconds=5
memory_limit_mb=4096
sanitizers=address,undefined
coverage=LLVM source coverage instrumentation
build_flags=-fsanitize=fuzzer,address,undefined -fprofile-instr-generate -fcoverage-mapping -ffunction-sections -fdata-sections
EOF

export LLVM_PROFILE_FILE="${RESULTS}/fuzz-%p.profraw"
set +e
timeout --signal=INT --kill-after=20s "$((DURATION + 30))s" \
  /opt/benchmark/build/fuzzer_ntp_packet \
    -artifact_prefix="${RESULTS}/artifacts/" -max_len=1140 -timeout=5 \
    -rss_limit_mb=4096 -max_total_time="${DURATION}" -print_final_stats=1 \
    "${CORPUS}" > "${RESULTS}/fuzz.log" 2>&1
FUZZ_STATUS=$?
set -e
echo "fuzzer_exit_status=${FUZZ_STATUS}" >> "${RESULTS}/run-parameters.txt"

export LLVM_PROFILE_FILE="${RESULTS}/replay-%p.profraw"
set +e
/opt/benchmark/build/fuzzer_ntp_packet -max_len=1140 -timeout=5 -runs=0 \
  -print_final_stats=1 "${CORPUS}" > "${RESULTS}/replay.log" 2>&1
FUZZ_REPLAY_STATUS=$?
set -e
echo "fuzzer_final_corpus_replay_exit_status=${FUZZ_REPLAY_STATUS}" >> "${RESULTS}/run-parameters.txt"

set +e
/opt/benchmark/build/ntp_packet_replay "${CORPUS}" > "${RESULTS}/parser-classification.txt" 2>&1
CLASSIFY_STATUS=$?
set -e
echo "parser_classification_exit_status=${CLASSIFY_STATUS}" >> "${RESULTS}/run-parameters.txt"

shopt -s nullglob
PROFILES=("${RESULTS}"/fuzz-*.profraw)
if (( ${#PROFILES[@]} > 0 )); then
  llvm-profdata-18 merge -sparse "${PROFILES[@]}" -o "${RESULTS}/coverage.profdata"
  llvm-cov-18 report /opt/benchmark/build/fuzzer_ntp_packet \
    -instr-profile="${RESULTS}/coverage.profdata" \
    -ignore-filename-regex='/(tests|fuzzer_ntp_packet\.c)' \
    "${CHRONY_SOURCE}/ntp_core.c" "${CHRONY_SOURCE}/ntp_ext.c" \
    > "${RESULTS}/llvm-cov-report.txt" 2>&1
  llvm-cov-18 report /opt/benchmark/build/fuzzer_ntp_packet \
    -instr-profile="${RESULTS}/coverage.profdata" --show-functions \
    --name=parse_packet "${CHRONY_SOURCE}/ntp_core.c" \
    > "${RESULTS}/llvm-cov-parse-packet.txt" 2>&1
fi

find "${CORPUS}" -maxdepth 1 -type f -print0 | sort -z | xargs -0 sha256sum \
  > "${RESULTS}/final-corpus-SHA256SUMS.txt"
echo "fuzzer_exit_status=${FUZZ_STATUS} fuzzer_replay_status=${FUZZ_REPLAY_STATUS} classification_status=${CLASSIFY_STATUS}"
if (( FUZZ_STATUS != 0 )); then exit "${FUZZ_STATUS}"; fi
if (( FUZZ_REPLAY_STATUS != 0 )); then exit "${FUZZ_REPLAY_STATUS}"; fi
exit "${CLASSIFY_STATUS}"

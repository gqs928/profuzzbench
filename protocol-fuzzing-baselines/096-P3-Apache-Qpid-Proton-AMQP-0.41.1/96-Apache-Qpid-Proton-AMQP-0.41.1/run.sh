#!/usr/bin/env bash
set -uo pipefail
RESULT=${1:-/results/qpid-proton-96-formal}
DURATION=${2:-1800}
TARGET=/opt/qpid-benchmark/fuzz-connection-driver
SEEDS=/opt/qpid-benchmark/seeds
mkdir -p "$RESULT" "$RESULT/corpus" "$RESULT/artifacts"
umask 022
cp /opt/qpid-benchmark/BUILD-LOCK.txt "$RESULT/build-lock.txt"
cp /opt/qpid-benchmark/BUILD-PACKAGES.txt "$RESULT/build-packages.txt"
cp /opt/qpid-benchmark/CMAKE-CONFIG.txt "$RESULT/cmake-config.txt"
cp /opt/qpid-benchmark/source/SHA512SUMS "$RESULT/source-sha512sums.txt"
cp "$SEEDS/SHA256SUMS" "$RESULT/seed-manifest.txt"
(cd "$SEEDS" && sha256sum -c SHA256SUMS) > "$RESULT/pre-seed-check.txt" || exit 20
python3 /opt/qpid-benchmark/replay.py "$TARGET" "$SEEDS" --json "$RESULT/pre-seed-replay.json" > "$RESULT/pre-seed-replay.log" || exit 21
cp "$SEEDS"/*.raw "$RESULT/corpus/"
printf '%s\n' "$TARGET -max_total_time=$DURATION -print_final_stats=1 -artifact_prefix=$RESULT/artifacts/ $RESULT/corpus" > "$RESULT/fuzz-command.txt"
printf 'duration_seconds=%s\nengine=LLVM libFuzzer\nmode=file-corpus\n' "$DURATION" > "$RESULT/run-method.txt"
date -u +%FT%TZ > "$RESULT/run-start-utc.txt"
date +%s%N > "$RESULT/campaign-start-monotonic-ns.txt"
set +e
timeout --signal=INT --kill-after=30s "$((DURATION + 90))s" "$TARGET" "-max_total_time=$DURATION" -print_final_stats=1 "-artifact_prefix=$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/libfuzzer.log" 2>&1
FUZZER_STATUS=$?
date -u +%FT%TZ > "$RESULT/campaign-end-utc.txt"
date +%s%N > "$RESULT/campaign-end-monotonic-ns.txt"
python3 /opt/qpid-benchmark/replay.py "$TARGET" "$RESULT/corpus" --json "$RESULT/post-corpus-replay.json" > "$RESULT/post-corpus-replay.log"
POST_REPLAY_STATUS=$?
python3 /opt/qpid-benchmark/replay.py "$TARGET" "$RESULT/artifacts" --json "$RESULT/post-artifact-replay.json" > "$RESULT/post-artifact-replay.log"
ARTIFACT_REPLAY_STATUS=$?
set -e
printf '%s\n' "$FUZZER_STATUS" > "$RESULT/fuzzer-exit-code.txt"
printf '%s\n' "$POST_REPLAY_STATUS" > "$RESULT/post-replay-exit-code.txt"
printf '%s\n' "$ARTIFACT_REPLAY_STATUS" > "$RESULT/artifact-replay-exit-code.txt"
date -u +%FT%TZ > "$RESULT/run-end-utc.txt"
grep -E 'DONE|cov:|exec/s|stat::|ERROR:|SUMMARY:' "$RESULT/libfuzzer.log" > "$RESULT/fuzzer-summary.txt" || true
if [[ "$FUZZER_STATUS" -ne 0 || "$POST_REPLAY_STATUS" -ne 0 || "$ARTIFACT_REPLAY_STATUS" -ne 0 ]]; then
  exit 22
fi
exit 0

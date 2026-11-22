#!/usr/bin/env bash
set -uo pipefail
RESULT=${1:-/results/aiocoap-97-formal}
DURATION=${2:-1800}
PYTHON=/opt/aiocoap-venv/bin/python
TARGET=/opt/aiocoap-benchmark/fuzz_target.py
SEEDS=/opt/aiocoap-benchmark/seeds
mkdir -p "$RESULT" "$RESULT/corpus" "$RESULT/artifacts"
umask 022
cp /opt/aiocoap-benchmark/BUILD-LOCK.txt "$RESULT/build-lock.txt"
cp /opt/aiocoap-benchmark/PYTHON-PACKAGES.txt "$RESULT/python-packages.txt"
cp /opt/aiocoap-benchmark/source/SHA256SUMS "$RESULT/source-sha256sums.txt"
cp "$SEEDS/SHA256SUMS" "$RESULT/seed-manifest.txt"
(cd "$SEEDS" && sha256sum -c SHA256SUMS) > "$RESULT/pre-seed-check.txt" || exit 20
"$PYTHON" /opt/aiocoap-benchmark/replay.py "$TARGET" "$SEEDS" --json "$RESULT/pre-seed-replay.json" > "$RESULT/pre-seed-replay.log" || exit 21
cp "$SEEDS"/*.raw "$RESULT/corpus/"
printf '%s %s -max_total_time=%s -rss_limit_mb=3500 -print_final_stats=1 -artifact_prefix=%s %s\n' "$PYTHON" "$TARGET" "$DURATION" "$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/fuzz-command.txt"
printf 'duration_seconds=%s\nengine=Atheris/libFuzzer\nmode=Python file-corpus\nsource_entry=aiocoap.Message.decode (CoAP datagram parser)\n' "$DURATION" > "$RESULT/run-method.txt"
date -u +%FT%TZ > "$RESULT/run-start-utc.txt"
date +%s%N > "$RESULT/campaign-start-monotonic-ns.txt"
set +e
timeout --signal=INT --kill-after=30s "$((DURATION + 90))s" "$PYTHON" "$TARGET" "-max_total_time=$DURATION" -rss_limit_mb=3500 -print_final_stats=1 "-artifact_prefix=$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/atheris.log" 2>&1
FUZZER_STATUS=$?
date -u +%FT%TZ > "$RESULT/campaign-end-utc.txt"
date +%s%N > "$RESULT/campaign-end-monotonic-ns.txt"
"$PYTHON" /opt/aiocoap-benchmark/replay.py "$TARGET" "$RESULT/corpus" --json "$RESULT/post-corpus-replay.json" > "$RESULT/post-corpus-replay.log"
POST_REPLAY_STATUS=$?
"$PYTHON" /opt/aiocoap-benchmark/replay.py "$TARGET" "$RESULT/artifacts" --json "$RESULT/post-artifact-replay.json" > "$RESULT/post-artifact-replay.log"
ARTIFACT_REPLAY_STATUS=$?
set -e
printf '%s\n' "$FUZZER_STATUS" > "$RESULT/fuzzer-exit-code.txt"
printf '%s\n' "$POST_REPLAY_STATUS" > "$RESULT/post-replay-exit-code.txt"
printf '%s\n' "$ARTIFACT_REPLAY_STATUS" > "$RESULT/artifact-replay-exit-code.txt"
date -u +%FT%TZ > "$RESULT/run-end-utc.txt"
grep -E 'Done |stat::|ERROR:|Traceback|Exception' "$RESULT/atheris.log" > "$RESULT/fuzzer-summary.txt" || true
if [[ "$FUZZER_STATUS" -ne 0 || "$POST_REPLAY_STATUS" -ne 0 || "$ARTIFACT_REPLAY_STATUS" -ne 0 ]]; then
  exit 22
fi
exit 0

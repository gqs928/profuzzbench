#!/usr/bin/env bash
set -uo pipefail
RESULT=${1:-/results/libcoap-99-formal}
DURATION=${2:-1800}
TARGET=/opt/libcoap/profile/fuzz-coap-pdu
SEEDS=/opt/libcoap/profile/seeds
mkdir -p "$RESULT" "$RESULT/corpus" "$RESULT/artifacts"
umask 022
cp /opt/libcoap/profile/BUILD-LOCK.txt "$RESULT/build-lock.txt"
cp /opt/libcoap/profile/BUILD-SHA256SUMS "$RESULT/build-sha256sums.txt"
cp /opt/libcoap/profile/LIBCOAP-LIBRARIES.txt "$RESULT/libcoap-libraries.txt"
cp /opt/libcoap/profile/COVERAGE-SYMBOLS.txt "$RESULT/coverage-symbols.txt"
cp /opt/libcoap/profile/BUILD-PACKAGES.txt "$RESULT/build-packages.txt"
mkdir -p "$RESULT/source"
cp -a /opt/libcoap/source/. "$RESULT/source/"
cp "$SEEDS/SHA256SUMS" "$RESULT/seed-manifest.txt"
(cd "$SEEDS" && sha256sum -c SHA256SUMS) > "$RESULT/pre-seed-check.txt" || exit 20
/opt/libcoap/profile/replay.sh "$TARGET" "$SEEDS" > "$RESULT/pre-seed-replay.txt" || exit 21
cp "$SEEDS"/*.raw "$RESULT/corpus/"
printf '%s -max_total_time=%s -print_final_stats=1 -artifact_prefix=%s %s\n' "$TARGET" "$DURATION" "$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/fuzz-command.txt"
printf 'duration_seconds=%s\nengine=LLVM libFuzzer\nmode=coverage-guided file-corpus\nlibrary_instrumentation=fuzzer-no-link,address,undefined\nharness_runtime=fuzzer,address,undefined\nsource_entry=coap_pdu_parse(COAP_PROTO_UDP)\ntransport=offline parser target; no network\n' "$DURATION" > "$RESULT/run-method.txt"
date -u +%FT%TZ > "$RESULT/run-start-utc.txt"
date +%s%N > "$RESULT/campaign-start-monotonic-ns.txt"
set +e
timeout --signal=INT --kill-after=30s "$((DURATION + 90))s" "$TARGET" "-max_total_time=$DURATION" -print_final_stats=1 "-artifact_prefix=$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/libfuzzer.log" 2>&1
FUZZER_STATUS=$?
date -u +%FT%TZ > "$RESULT/campaign-end-utc.txt"
date +%s%N > "$RESULT/campaign-end-monotonic-ns.txt"
/opt/libcoap/profile/replay.sh "$TARGET" "$RESULT/corpus" > "$RESULT/post-corpus-replay.txt"
POST_REPLAY_STATUS=$?
/opt/libcoap/profile/replay.sh "$TARGET" "$RESULT/artifacts" > "$RESULT/post-artifact-replay.txt"
ARTIFACT_REPLAY_STATUS=$?
set -e
printf '%s\n' "$FUZZER_STATUS" > "$RESULT/fuzzer-exit-code.txt"
printf '%s\n' "$POST_REPLAY_STATUS" > "$RESULT/post-replay-exit-code.txt"
printf '%s\n' "$ARTIFACT_REPLAY_STATUS" > "$RESULT/artifact-replay-exit-code.txt"
date -u +%FT%TZ > "$RESULT/run-end-utc.txt"
grep -E 'Done |stat::|ERROR:|SUMMARY:|runtime error:' "$RESULT/libfuzzer.log" > "$RESULT/fuzzer-summary.txt" || true
if [[ "$FUZZER_STATUS" -ne 0 || "$POST_REPLAY_STATUS" -ne 0 || "$ARTIFACT_REPLAY_STATUS" -ne 0 ]]; then exit 22; fi
exit 0

#!/usr/bin/env bash
set -uo pipefail
RESULT=${1:-/results/californium-98-formal}
DURATION=${2:-1800}
JAZZER=/opt/jazzer/jazzer
CP=/opt/californium-benchmark/classes
for JAR in /opt/californium-benchmark/dependency/*.jar; do CP="$CP:$JAR"; done
TARGET=benchmark.CoapUdpFuzzTarget
SEEDS=/opt/californium-benchmark/seeds
mkdir -p "$RESULT" "$RESULT/corpus" "$RESULT/artifacts"
umask 022
cp /opt/californium-benchmark/BUILD-LOCK.txt "$RESULT/build-lock.txt"
cp /opt/californium-benchmark/BUILD-SHA256SUMS "$RESULT/build-sha256sums.txt"
cp /opt/californium-benchmark/DEPENDENCY-JARS.txt "$RESULT/dependency-jars.txt"
cp /opt/californium-benchmark/BUILD-PACKAGES.txt "$RESULT/build-packages.txt"
cp /opt/californium-benchmark/BUILD-JDK.txt "$RESULT/build-jdk.txt"
cp /opt/californium-benchmark/BUILD-MAVEN.txt "$RESULT/build-maven.txt"
cp /opt/californium-benchmark/BUILD-JAZZER.txt "$RESULT/build-jazzer.txt"
mkdir -p "$RESULT/source" "$RESULT/dependency"
cp -a /opt/californium-benchmark/source/. "$RESULT/source/"
cp -a /opt/californium-benchmark/dependency/. "$RESULT/dependency/"
cp /opt/californium-benchmark/seeds/SHA256SUMS "$RESULT/seed-manifest.txt"
(cd "$SEEDS" && sha256sum -c SHA256SUMS) > "$RESULT/pre-seed-check.txt" || exit 20
/opt/californium-benchmark/replay.sh "$SEEDS" > "$RESULT/pre-seed-replay.txt" || exit 21
cp "$SEEDS"/*.raw "$RESULT/corpus/"
printf '%s --cp=%s --target_class=%s -max_total_time=%s -print_final_stats=1 -artifact_prefix=%s %s\n' "$JAZZER" "$CP" "$TARGET" "$DURATION" "$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/fuzz-command.txt"
printf 'duration_seconds=%s\nengine=Jazzer/libFuzzer\nmode=Java bytecode coverage\nsource_entry=UdpDataParser.parseMessage(byte[])\ntransport=offline parser target; no network\n' "$DURATION" > "$RESULT/run-method.txt"
date -u +%FT%TZ > "$RESULT/run-start-utc.txt"
date +%s%N > "$RESULT/campaign-start-monotonic-ns.txt"
set +e
timeout --signal=INT --kill-after=30s "$((DURATION + 90))s" "$JAZZER" "--cp=$CP" "--target_class=$TARGET" --instrumentation_includes=org.eclipse.californium.** "-max_total_time=$DURATION" -print_final_stats=1 "-artifact_prefix=$RESULT/artifacts/" "$RESULT/corpus" > "$RESULT/jazzer.log" 2>&1
FUZZER_STATUS=$?
date -u +%FT%TZ > "$RESULT/campaign-end-utc.txt"
date +%s%N > "$RESULT/campaign-end-monotonic-ns.txt"
/opt/californium-benchmark/replay.sh "$RESULT/corpus" > "$RESULT/post-corpus-replay.txt"
POST_REPLAY_STATUS=$?
/opt/californium-benchmark/replay.sh "$RESULT/artifacts" > "$RESULT/post-artifact-replay.txt"
ARTIFACT_REPLAY_STATUS=$?
set -e
printf '%s\n' "$FUZZER_STATUS" > "$RESULT/fuzzer-exit-code.txt"
printf '%s\n' "$POST_REPLAY_STATUS" > "$RESULT/post-replay-exit-code.txt"
printf '%s\n' "$ARTIFACT_REPLAY_STATUS" > "$RESULT/artifact-replay-exit-code.txt"
date -u +%FT%TZ > "$RESULT/run-end-utc.txt"
grep -E 'Done |stat::|ERROR:|Exception|Exception in thread' "$RESULT/jazzer.log" > "$RESULT/fuzzer-summary.txt" || true
if [[ "$FUZZER_STATUS" -ne 0 || "$POST_REPLAY_STATUS" -ne 0 || "$ARTIFACT_REPLAY_STATUS" -ne 0 ]]; then exit 22; fi
exit 0

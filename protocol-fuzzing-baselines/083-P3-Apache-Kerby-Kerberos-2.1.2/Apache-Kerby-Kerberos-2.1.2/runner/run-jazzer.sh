#!/bin/sh
set -eu

mode=${1:-preflight}
case "$mode" in
  preflight) duration=60; run=preflight-60s ;;
  formal) duration=1800; run=formal-30m ;;
  *) echo "usage: $0 {preflight|formal}" >&2; exit 2 ;;
esac

results="/results/$run"
rm -rf "$results"
mkdir -p "$results"
# Host-side tooling must be able to add container logs and timing metadata here.
chmod 0777 "$results"
mkdir -p "$results/corpus" "$results/artifacts"
cp /opt/benchmark/seeds/upstream/*.der "$results/corpus/"
cp /opt/benchmark/seeds/known-findings/*.der "$results/corpus/"
cd /opt/src/kerby-all-2.1.2
classpath="/opt/benchmark/classes:kerby-kerb/kerb-core/target/classes:$(cat /opt/benchmark/kerby-deps.cp)"
set +e
/opt/benchmark/jazzer/jazzer \
  --cp="$classpath" --target_class=baseline.KerbyMessageFuzzer \
  -max_total_time="$duration" -max_len=1048575 -timeout=5 \
  -rss_limit_mb=2048 -print_final_stats=1 \
  -artifact_prefix="$results/artifacts/" "$results/corpus"
engine_rc=$?
set -e
printf 'fuzzer_exit_status=%s\n' "$engine_rc" > "$results/runner-status.txt"
exit "$engine_rc"

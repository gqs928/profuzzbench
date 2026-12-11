#!/bin/sh
set -eu

if [ "$#" -eq 3 ]; then
  results=$1
  duration=$2
  seed=$3
  case "$duration" in ''|*[!0-9]*|0) echo "duration must be a positive integer in seconds" >&2; exit 2;; esac
  case "$seed" in ''|*[!0-9]*) echo "seed must be a non-negative integer" >&2; exit 2;; esac
  if [ -e "$results" ] && [ -n "$(find "$results" -mindepth 1 -maxdepth 1 -print -quit)" ]; then
    echo "output directory must be empty: $results" >&2
    exit 2
  fi
  mode=standard-entry
else
  mode=${1:-preflight}
  case "$mode" in
    preflight) duration=60; run=preflight-60s ;;
    formal) duration=1800; run=formal-30m ;;
    *) echo "usage: $0 {preflight|formal} OR $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2 ;;
  esac
  results="/results/$run"
  seed=1
  rm -rf "$results"
fi

mkdir -p "$results"
# Host-side tooling must be able to add container logs and timing metadata here.
chmod 0777 "$results"
mkdir -p "$results/corpus" "$results/artifacts"
cp /opt/benchmark/seeds/upstream/*.der "$results/corpus/"
cp /opt/benchmark/seeds/known-findings/*.der "$results/corpus/"
cd /opt/src/kerby-all-2.1.2
classpath="/opt/benchmark/classes:$(cat /opt/benchmark/kerby-classes.cp):$(cat /opt/benchmark/kerby-deps.cp)"
set +e
/opt/benchmark/jazzer/jazzer \
  --jvm_args=-Xmx512m --cp="$classpath" --target_class=baseline.KerbyKdcUdpFuzzer \
  -seed="$seed" -max_total_time="$duration" -max_len=65507 -timeout=5 \
  -rss_limit_mb=2048 -print_final_stats=1 \
  -artifact_prefix="$results/artifacts/" "$results/corpus"
engine_rc=$?
set -e
printf 'fuzzer_exit_status=%s\n' "$engine_rc" > "$results/runner-status.txt"
exit "$engine_rc"

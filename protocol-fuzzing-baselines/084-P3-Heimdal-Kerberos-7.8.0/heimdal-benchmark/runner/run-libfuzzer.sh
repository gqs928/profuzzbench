#!/bin/sh
set -eu

if [ "$#" -eq 3 ]; then
  results=$1
  duration=$2
  seed=$3
else
  mode=${1:-preflight}
  case "$mode" in
    preflight) duration=60; run=preflight-60s ;;
    formal) duration=1800; run=formal-30m ;;
    *) echo "usage: $0 {preflight|formal} OR $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2 ;;
  esac
  results="/results/$run"
  seed=1
fi
case "$duration" in ''|*[!0-9]*) echo "duration must be integer seconds" >&2; exit 2;; esac
case "$seed" in ''|*[!0-9]*) echo "seed must be a non-negative integer" >&2; exit 2;; esac
if [ -e "$results" ] && [ -n "$(find "$results" -mindepth 1 -maxdepth 1 -print -quit)" ]; then
  echo "output directory must be empty: $results" >&2
  exit 2
fi
mkdir -p "$results/corpus" "$results/artifacts"
cp /opt/benchmark/seeds/cross-implementation/kerby-2.1.2/*.der "$results/corpus/"
printf 'target=Heimdal 7.8.0 KDC request dispatcher (krb5_kdc_process_request)\nduration_seconds=%s\nseed=%s\nworkers=1\n' \
  "$duration" "$seed" > "$results/run-parameters.txt"
set +e
/opt/benchmark/fuzz_kdc_requests \
  -seed="$seed" -max_total_time="$duration" -max_len=1048575 -timeout=5 \
  -rss_limit_mb=2048 -print_final_stats=1 \
  -artifact_prefix="$results/artifacts/" "$results/corpus"
engine_rc=$?
set -e
printf 'fuzzer_exit_status=%s\n' "$engine_rc" > "$results/runner-status.txt"
exit "$engine_rc"

#!/bin/sh
set -eu

seconds=${1:?usage: run-campaign.sh SECONDS SEED LABEL}
seed=${2:?usage: run-campaign.sh SECONDS SEED LABEL}
label=${3:?usage: run-campaign.sh SECONDS SEED LABEL}
results_root=${RESULTS_ROOT:-/results}
campaign_dir="$results_root/$label"
corpus_dir="$campaign_dir/corpus"
artifact_dir="$campaign_dir/artifacts"
mkdir -p "$corpus_dir" "$artifact_dir"
cp --update=none /opt/freediameter-benchmark/seeds/corpus/* "$corpus_dir/"

set +e
/opt/freediameter-benchmark/diameter-parse-fuzzer \
    -max_total_time="$seconds" \
    -seed="$seed" \
    -max_len=65535 \
    -timeout=25 \
    -rss_limit_mb=2048 \
    -fork=1 \
    -ignore_crashes=1 \
    -jobs=1 \
    -workers=1 \
    -print_final_stats=1 \
    -artifact_prefix="$artifact_dir/" \
    "$corpus_dir" >"$campaign_dir/fuzzer.log" 2>&1
exit_code=$?
set -e
printf '%s\n' "$exit_code" > "$campaign_dir/exit-code.txt"
tail -n 80 "$campaign_dir/fuzzer.log"
exit "$exit_code"

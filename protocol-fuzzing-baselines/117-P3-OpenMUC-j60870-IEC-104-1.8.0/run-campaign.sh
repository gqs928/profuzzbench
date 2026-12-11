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
cp --update=none /opt/j60870-benchmark/seeds/corpus/* "$corpus_dir/"

set +e
/opt/j60870-benchmark/tools/jazzer/jazzer \
    --cp=/opt/j60870-benchmark/classes \
    --target_class=org.openmuc.j60870.J60870Fuzzer \
    --keep_going=0 \
    -max_total_time="$seconds" \
    -seed="$seed" \
    -timeout=25 \
    -rss_limit_mb=4096 \
    -print_final_stats=1 \
    --reproducer_path="$artifact_dir" \
    -artifact_prefix="$artifact_dir/" \
    "$corpus_dir" >"$campaign_dir/jazzer.log" 2>&1
exit_code=$?
set -e
printf '%s\n' "$exit_code" > "$campaign_dir/exit-code.txt"
cat "$campaign_dir/jazzer.log"
exit "$exit_code"

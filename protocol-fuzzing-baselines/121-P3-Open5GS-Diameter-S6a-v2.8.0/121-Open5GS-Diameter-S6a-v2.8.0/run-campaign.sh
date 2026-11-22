#!/bin/sh
set -eu

if [ "$#" -ne 3 ]; then
    echo "usage: run-campaign.sh SECONDS SEED LABEL" >&2
    exit 2
fi
seconds=$1
seed=$2
label=$3
results_root=${RESULTS_ROOT:-/results}
campaign_dir="$results_root/$label"
corpus_dir="$campaign_dir/corpus"
artifact_dir="$campaign_dir/artifacts"
mkdir -p "$corpus_dir" "$artifact_dir"
cp --update=none /opt/open5gs-benchmark/seeds/corpus/* "$corpus_dir/"

set +e
if [ "${IGNORE_KNOWN_CRASHES:-0}" = "1" ]; then
    ignore_crashes_flags='-fork=1 -ignore_crashes=1'
else
    ignore_crashes_flags=
fi
LD_PRELOAD=/usr/lib/llvm-18/lib/clang/18/lib/linux/libclang_rt.asan-x86_64.so \
ASAN_OPTIONS=detect_leaks=1:abort_on_error=1:strict_string_checks=1 \
UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
/opt/open5gs-benchmark/source/build/lib/diameter/s6a/open5gs_s6a_diameter_fuzz \
    -max_total_time="$seconds" -seed="$seed" -max_len=65535 \
    -timeout=25 -rss_limit_mb=2048 -print_final_stats=1 \
    ${ignore_crashes_flags:+$ignore_crashes_flags} \
    -artifact_prefix="$artifact_dir/" "$corpus_dir" > "$campaign_dir/fuzzer.log" 2>&1
exit_code=$?
set -e
printf '%s\n' "$exit_code" > "$campaign_dir/exit-code.txt"
tail -n 100 "$campaign_dir/fuzzer.log"

set +e
LD_PRELOAD=/usr/lib/llvm-18/lib/clang/18/lib/linux/libclang_rt.asan-x86_64.so \
ASAN_OPTIONS=detect_leaks=1:abort_on_error=1:strict_string_checks=1 \
UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
    /opt/open5gs-benchmark/source/build/lib/diameter/s6a/open5gs_s6a_diameter_replay \
    "$corpus_dir" > "$campaign_dir/final-replay.log" 2>&1
replay_exit_code=$?
set -e
printf '%s\n' "$replay_exit_code" > "$campaign_dir/final-replay-exit-code.txt"
tail -n 80 "$campaign_dir/final-replay.log"
if [ "$replay_exit_code" -ne 0 ]; then
    exit "$replay_exit_code"
fi
exit "$exit_code"

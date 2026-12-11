#!/usr/bin/env bash
set -Eeuo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 SECONDS SEED LABEL" >&2; exit 2; fi
SECONDS_REQUESTED=$1
SEED=$2
LABEL=$3
[[ $SECONDS_REQUESTED =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo 'duration and seed must be decimal values' >&2; exit 2; }
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
RESULTS_ROOT=${RESULTS_ROOT:-"$ROOT/results"}
OUT="$RESULTS_ROOT/$LABEL"
CORPUS="$OUT/corpus"
ARTIFACTS="$OUT/artifacts"
mkdir -p "$CORPUS" "$ARTIFACTS"
cp -n "$ROOT/seeds/corpus/"* "$CORPUS/"
set +e
ASAN_OPTIONS=detect_leaks=1:abort_on_error=1:strict_string_checks=1 \
UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
    "$ROOT/results/bin/openntpd-ntp-getmsg-udp-fuzzer" \
    -max_total_time="$SECONDS_REQUESTED" -seed="$SEED" \
    -max_len=65508 -timeout=5 -rss_limit_mb=2048 -print_final_stats=1 \
    -artifact_prefix="$ARTIFACTS/" "$CORPUS" > "$OUT/fuzzer.log" 2>&1
FUZZ_EXIT=$?
set -e
printf '%s\n' "$FUZZ_EXIT" > "$OUT/fuzzer-exit-code.txt"
mapfile -d '' CORPUS_FILES < <(find "$CORPUS" -maxdepth 1 -type f -print0 | sort -z)
set +e
ASAN_OPTIONS=detect_leaks=1:abort_on_error=1:strict_string_checks=1 \
UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
    "$ROOT/results/bin/openntpd-ntp-getmsg-udp-replay" "${CORPUS_FILES[@]}" \
    > "$OUT/final-replay.log" 2>&1
REPLAY_EXIT=$?
set -e
printf '%s\n' "$REPLAY_EXIT" > "$OUT/final-replay-exit-code.txt"
tail -n 25 "$OUT/fuzzer.log"
tail -n 10 "$OUT/final-replay.log"
[[ $FUZZ_EXIT -eq 0 && $REPLAY_EXIT -eq 0 ]]

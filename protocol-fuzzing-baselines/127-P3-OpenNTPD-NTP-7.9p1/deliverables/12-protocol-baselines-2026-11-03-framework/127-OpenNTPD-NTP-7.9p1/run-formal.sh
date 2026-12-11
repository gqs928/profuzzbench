#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
RUN_DIR="${1:-$ROOT/results/formal-1801s}"
if [[ -e "$RUN_DIR" && ( ! -d "$RUN_DIR" || -n "$(find "$RUN_DIR" -mindepth 1 -maxdepth 1 -print -quit)" ) ]]; then
  printf 'Refusing to overwrite non-empty run directory: %s\n' "$RUN_DIR" >&2
  exit 2
fi
DURATION=${2:-1801}
SEED=${3:-1}
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
mkdir -p "$RUN_DIR/corpus" "$RUN_DIR/artifacts"
printf 'requested_seconds=%s\nrequested_seed=%s\nseed_effect=libFuzzer -seed\n' "$DURATION" "$SEED" > "$RUN_DIR/run-parameters.txt"
cp -a "$ROOT/seeds/corpus/." "$RUN_DIR/corpus/"
date -u '+%FT%TZ' > "$RUN_DIR/start-time-utc.txt"
set +e
"$ROOT/results/bin/openntpd-ntp-getmsg-fuzzer" \
  -max_total_time="$DURATION" -seed="$SEED" -timeout=5 -rss_limit_mb=1536 -max_len=65508 \
  -print_final_stats=1 -artifact_prefix="$RUN_DIR/artifacts/" \
  "$RUN_DIR/corpus" > "$RUN_DIR/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$RUN_DIR/exit-code.txt"
date -u '+%FT%TZ' > "$RUN_DIR/end-time-utc.txt"
exit "$rc"

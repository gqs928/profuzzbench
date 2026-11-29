#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
RUN_DIR="${1:-$ROOT/results/new-formal-run}"
if [[ -e "$RUN_DIR" ]]; then
  printf 'Refusing to overwrite existing run directory: %s\n' "$RUN_DIR" >&2
  exit 2
fi
mkdir -p "$RUN_DIR/corpus" "$RUN_DIR/artifacts"
cp -a "$ROOT/seeds/corpus/." "$RUN_DIR/corpus/"
date -u '+%FT%TZ' > "$RUN_DIR/start-time-utc.txt"
set +e
"$ROOT/results/bin/ntpsec-parse-packet-fuzzer" \
  -max_total_time=1801 -timeout=5 -rss_limit_mb=1536 -max_len=4169 \
  -print_final_stats=1 -artifact_prefix="$RUN_DIR/artifacts/" \
  "$RUN_DIR/corpus" > "$RUN_DIR/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$RUN_DIR/exit-code.txt"
date -u '+%FT%TZ' > "$RUN_DIR/end-time-utc.txt"
exit "$rc"

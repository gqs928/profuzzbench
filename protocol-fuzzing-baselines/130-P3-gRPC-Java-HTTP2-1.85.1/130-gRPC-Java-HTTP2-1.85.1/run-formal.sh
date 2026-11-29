#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
JAVA="${JAVA:-java}"
RUN_DIR="${1:-$ROOT/results/formal-1801s}"
if [[ -e "$RUN_DIR" ]]; then
  printf 'Refusing to overwrite existing run directory: %s\n' "$RUN_DIR" >&2
  exit 2
fi
mkdir -p "$RUN_DIR/corpus" "$RUN_DIR/artifacts"
cp -a "$ROOT/seeds/corpus/." "$RUN_DIR/corpus/"
CP="$ROOT/results/classes:$(printf '%s:' "$ROOT"/lib/*.jar)"
CP="${CP%:}"
date -u '+%FT%TZ' > "$RUN_DIR/start-time-utc.txt"
set +e
"$ROOT/run-limited.sh" "$ROOT/tools/jazzer" --cp="$CP" --jvm_args=-Xmx384m \
  --target_class=io.grpc.GrpcJavaMetadataFuzzer \
  --instrumentation_includes='io.grpc.**' \
  --coverage_report="$RUN_DIR/coverage-report.txt" \
  --coverage_dump="$RUN_DIR/coverage.exec" \
  -max_total_time=1801 -timeout=5 -rss_limit_mb=1280 -print_final_stats=1 \
  -artifact_prefix="$RUN_DIR/artifacts/" "$RUN_DIR/corpus" \
  > "$RUN_DIR/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$RUN_DIR/exit-code.txt"
date -u '+%FT%TZ' > "$RUN_DIR/end-time-utc.txt"
exit "$rc"

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
JAZZER=${JAZZER:-"$ROOT/tools/jazzer"}
CORPUS=${1:-"$ROOT/results/formal-20261128/corpus"}
RUN=${RUN_DIR:-"$ROOT/results/formal-20261128"}
CP=$(cat "$ROOT/results/build/runtime-classpath.txt")
mkdir -p "$RUN/replay-artifacts"
RUN_ABS=$(CDPATH= cd -- "$RUN" && pwd)
"$JAZZER" --cp="$CP" --target_class=NetconfCodecFuzzer \
  --instrumentation_includes='org.opendaylight.netconf.codec.**:org.opendaylight.netconf.api.xml.**:org.opendaylight.netconf.api.messages.**' \
  --jvm_args=-Dio.netty.noUnsafe=true:-Dorg.slf4j.simpleLogger.defaultLogLevel=off \
  "$CORPUS" -runs=0 -timeout=5 -rss_limit_mb=2048 -max_len=65536 \
  -artifact_prefix="$RUN_ABS/replay-artifacts/" -print_final_stats=1 2>&1 \
  | awk -v count_file="$RUN/replay-filtered-xml-diagnostics.count" \
      '/^\[Fatal Error\]/{n++;next} {print; fflush()} END {print n+0 > count_file}' \
  | tee "$RUN/replay.log"

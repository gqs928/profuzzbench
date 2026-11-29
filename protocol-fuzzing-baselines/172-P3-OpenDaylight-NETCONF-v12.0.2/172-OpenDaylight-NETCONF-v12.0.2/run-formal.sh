#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
JAZZER=${JAZZER:-"$ROOT/tools/jazzer"}
RUN=${RUN_DIR:-"$ROOT/results/formal-20261128"}
CORPUS="$RUN/corpus"
mkdir -p "$CORPUS"
mkdir -p "$RUN/artifacts"
if [ -z "$(find "$CORPUS" -maxdepth 1 -type f -print -quit)" ]; then
  cp "$ROOT"/seeds/*.bin "$CORPUS/"
fi
CP=$(cat "$ROOT/results/build/runtime-classpath.txt")
"$JAZZER" --cp="$CP" --target_class=NetconfCodecFuzzer \
  --instrumentation_includes='org.opendaylight.netconf.codec.**:org.opendaylight.netconf.api.xml.**:org.opendaylight.netconf.api.messages.**' \
  --jvm_args=-Dio.netty.noUnsafe=true:-Dorg.slf4j.simpleLogger.defaultLogLevel=off \
  "$CORPUS" -max_total_time=1800 -timeout=5 -rss_limit_mb=2048 -max_len=65536 \
  -artifact_prefix="$RUN/artifacts/" -print_final_stats=1 2>&1 \
  | awk -v count_file="$RUN/filtered-xml-diagnostics.count" \
      '/^\[Fatal Error\]/{n++;next} {print; fflush()} END {print n+0 > count_file}' \
  | tee "$RUN/formal.log"

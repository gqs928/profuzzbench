#!/usr/bin/env bash
set -euo pipefail
started_ns=$(date +%s%N)
/opt/pymodbus-bench/stop-services.sh
/opt/pymodbus-bench/start-services.sh
ended_ns=$(date +%s%N)
if [[ -n ${RESET_LOG:-} ]]; then
  printf '%s,%s,success\n' "$(date -u +%FT%TZ)" "$(((ended_ns-started_ns)/1000000))" >>"$RESET_LOG"
fi

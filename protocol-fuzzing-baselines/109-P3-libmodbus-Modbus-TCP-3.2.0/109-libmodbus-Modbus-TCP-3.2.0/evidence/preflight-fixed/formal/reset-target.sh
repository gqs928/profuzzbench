#!/usr/bin/env bash
set -euo pipefail
WORK=${WORKDIR:-/tmp/modbus-bench}
started_ns=$(date +%s%N)
/opt/modbus/stop-services.sh
/opt/modbus/start-services.sh
ended_ns=$(date +%s%N)
if [[ -n ${RESET_LOG:-} ]]; then
  elapsed_ms=$(((ended_ns-started_ns)/1000000))
  printf '%s,%s,success\n' "$(date -u +%FT%TZ)" "$elapsed_ms" >>"$RESET_LOG"
fi

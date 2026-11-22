#!/usr/bin/env bash
set -euo pipefail
WORK=${WORKDIR:-/tmp/ssdb-bench}
started_ns=$(date +%s%N)
/opt/ssdb/stop-services.sh
rm -rf "${WORK}/data"
mkdir -p "${WORK}/data"
/opt/ssdb/start-services.sh
ended_ns=$(date +%s%N)
if [[ -n ${RESET_LOG:-} ]]; then
  elapsed_ms=$(((ended_ns-started_ns)/1000000))
  printf '%s,%s,success\n' "$(date -u +%FT%TZ)" "$elapsed_ms" >>"$RESET_LOG"
fi

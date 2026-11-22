#!/usr/bin/env bash
set -euo pipefail
export COUCHBASE_RESET_TIMEOUT=${COUCHBASE_RESET_TIMEOUT:-60}
LOG=${COUCHBASE_RESET_LOG:-/tmp/couchbase-reset-events.csv}
START_UTC=$(date -u +%FT%TZ)
START_NS=$(date +%s%N)
set +e
python3 /opt/couchbase/profile/couchbase_client.py --flush >/dev/null 2>&1
RC=$?
set -e
END_NS=$(date +%s%N)
ELAPSED_MS=$(((END_NS - START_NS) / 1000000))
if [[ ${RC} -eq 0 ]]; then RESULT=ok; else RESULT=failed; fi
printf '%s,%s,%s,%s\n' "${START_UTC}" "${ELAPSED_MS}" "${RESULT}" "${RC}" >> "${LOG}"
if [[ ${RC} -ne 0 ]]; then
  echo "Couchbase REST bucket reset failed (exit=${RC}, elapsed_ms=${ELAPSED_MS})" >&2
  exit "${RC}"
fi

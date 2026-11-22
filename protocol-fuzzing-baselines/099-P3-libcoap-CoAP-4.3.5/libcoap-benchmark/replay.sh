#!/usr/bin/env bash
set -uo pipefail
TARGET=${1:?target binary required}
CORPUS=${2:?corpus directory required}
TMP=$(mktemp)
trap 'rm -f "$TMP"' EXIT
INPUTS=0
FAILURES=0
while IFS= read -r -d '' FILE; do
  [[ -f "$FILE" ]] || continue
  [[ "${FILE##*/}" == README.md || "${FILE##*/}" == SHA256SUMS ]] && continue
  INPUTS=$((INPUTS + 1))
  "$TARGET" -runs=1 -verbosity=0 "$FILE" >"$TMP" 2>&1
  STATUS=$?
  (( STATUS == 0 )) && continue
  FAILURES=$((FAILURES + 1))
  printf 'failure_file=%s\nexit_code=%s\n' "$FILE" "$STATUS"
  cat "$TMP"
done < <(find "$CORPUS" -type f -print0 | sort -z)
printf 'input_count=%s\nfailure_count=%s\n' "$INPUTS" "$FAILURES"
(( FAILURES == 0 ))

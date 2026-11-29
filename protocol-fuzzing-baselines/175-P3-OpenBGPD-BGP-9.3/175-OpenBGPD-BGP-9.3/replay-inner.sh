#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CORPUS=${1:?corpus directory required}
OUT=${2:?replay output directory required}
mkdir -p "$OUT"
shopt -s nullglob
items=("$CORPUS"/id:*)
(( ${#items[@]} > 0 )) || { echo "empty replay corpus: $CORPUS" >&2; exit 2; }
trap 'bash "$ROOT/stop-bgpd.sh"' EXIT
ok=0
failed=0
for item in "${items[@]}"; do
  name=$(basename "$item")
  bash "$ROOT/start-bgpd.sh" >> "$OUT/readiness.log" 2>&1
  set +e
  "$ROOT/tools/aflnet-replay" "$item" BGP 1179 250 250000 > "$OUT/$name.log" 2>&1
  status=$?
  set -e
  if [[ $status -eq 0 ]]; then ok=$((ok + 1)); else failed=$((failed + 1)); fi
  bash "$ROOT/stop-bgpd.sh"
  printf '%s\t%s\n' "$name" "$status" >> "$OUT/tally.tsv"
done
printf 'files=%s\npassed=%s\nfailed=%s\n' "${#items[@]}" "$ok" "$failed" > "$OUT/summary.txt"
[[ $failed -eq 0 ]]

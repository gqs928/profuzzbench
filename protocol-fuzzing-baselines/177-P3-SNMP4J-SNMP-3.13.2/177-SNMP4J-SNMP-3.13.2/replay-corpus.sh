#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CORPUS=${1:?corpus directory required}
OUT=${2:?replay output directory required}
mkdir -p "$OUT"
shopt -s nullglob
files=("$CORPUS"/*)
[[ ${#files[@]} -gt 0 ]] || { echo "empty corpus: $CORPUS" >&2; exit 2; }
: > "$OUT/tally.tsv"
for file in "${files[@]}"; do
  java -cp "$ROOT/tools/jazzer_standalone.jar:$ROOT/build/classes:$ROOT/source/snmp4j-3.13.2.jar" \
    com.code_intelligence.jazzer.Jazzer --target_class=Snmp4jClientHarness -runs=1 -timeout=2 "$file" \
    > "$OUT/$(basename "$file").log" 2>&1
  printf '%s\tPASS\n' "$(basename "$file")" >> "$OUT/tally.tsv"
done
printf 'files=%s\npassed=%s\nfailed=0\n' "${#files[@]}" "${#files[@]}" > "$OUT/summary.txt"

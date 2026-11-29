#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
CORPUS=${1:-$ROOT/results/formal/final-corpus}
OUT=${2:-$ROOT/results/replay-final}
BIN=${FUZZER_BIN:-$ROOT/build/bin/snmp-client-fuzzer}
mkdir -p "$OUT"
shopt -s nullglob
files=("$CORPUS"/*)
[[ ${#files[@]} -gt 0 ]] || { echo "empty corpus: $CORPUS" >&2; exit 2; }
: > "$OUT/tally.tsv"
for file in "${files[@]}"; do
  "$BIN" -runs=1 -timeout=2 "$file" > "$OUT/$(basename "$file").log" 2>&1
  printf '%s\tPASS\n' "$(basename "$file")" >> "$OUT/tally.tsv"
done
printf 'files=%s\npassed=%s\nfailed=0\n' "${#files[@]}" "${#files[@]}" > "$OUT/summary.txt"

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
NAME=${1:-formal-30m}
OUT="$ROOT/results/$NAME"
[[ "$(cat "$OUT/exit-code.txt")" == 0 ]] || { echo 'formal campaign did not exit 0' >&2; exit 1; }
grep -q 'Done 1000 runs' build/smoke.log
grep -q '12 files found' "$OUT/fuzzer.log"
python3 - "$OUT/fuzzer.log" <<'PY'
import re
import sys
from pathlib import Path
text = Path(sys.argv[1]).read_text(errors="replace")
m = re.search(r"^Done [0-9]+ runs in ([0-9]+) second\(s\)$", text, re.M)
if not m or int(m.group(1)) < 1800:
    raise SystemExit("formal engine duration evidence is missing or shorter than 1,800 seconds")
if re.search(r"ERROR: AddressSanitizer|SUMMARY: AddressSanitizer|runtime error:", text):
    raise SystemExit("sanitizer report found; campaign requires triage")
PY
python3 prepare-seeds.py --verify --report "$OUT/seed-corpus-manifest-verified.tsv"
find "$OUT/corpus" -maxdepth 1 -type f -print0 | sort -z | xargs -0 sha256sum > "$OUT/corpus-before-replay.sha256"
mkdir -p "$OUT/corpus-merged"
set +e
build/bin/fuzz_hybi13 -merge=1 "$OUT/corpus-merged" "$OUT/corpus" > "$OUT/merge.log" 2>&1
merge_status=$?
set -e
printf '%s\n' "$merge_status" > "$OUT/merge-exit-code.txt"
[[ "$merge_status" -eq 0 ]] || exit "$merge_status"
printf '%s\n' "$(find "$OUT/corpus-merged" -maxdepth 1 -type f | wc -l)" > "$OUT/merge-output-file-count.txt"
mkdir -p "$OUT/post-smoke-corpus" "$OUT/post-smoke-artifacts"
while IFS= read -r seed; do cp "seeds/$seed" "$OUT/post-smoke-corpus/"; done < <(python3 -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
set +e
build/bin/fuzz_hybi13 -runs=1000 -artifact_prefix="$OUT/post-smoke-artifacts/" "$OUT/post-smoke-corpus" > "$OUT/post-smoke.log" 2>&1
smoke_status=$?
set -e
printf '%s\n' "$smoke_status" > "$OUT/post-smoke-exit-code.txt"
[[ "$smoke_status" -eq 0 ]] || exit "$smoke_status"
grep -q 'Done 1000 runs' "$OUT/post-smoke.log"
find "$OUT/corpus" -maxdepth 1 -type f -print0 | sort -z | xargs -0 sha256sum > "$OUT/corpus-after-replay.sha256"
cmp "$OUT/corpus-before-replay.sha256" "$OUT/corpus-after-replay.sha256"
python3 prepare-seeds.py --verify
printf 'merge inputs=%s outputs=%s; post-smoke=1000 runs; formal corpus unchanged\n' \
  "$(wc -l < "$OUT/corpus-before-replay.sha256")" "$(cat "$OUT/merge-output-file-count.txt")" > "$OUT/post-run-validation-summary.txt"
cat "$OUT/post-run-validation-summary.txt"

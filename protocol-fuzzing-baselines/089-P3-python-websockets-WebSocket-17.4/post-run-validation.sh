#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
NAME=${1:-formal-30m}
OUT="$ROOT/results/$NAME"
[[ "$(cat "$OUT/exit-code.txt")" == 0 ]] || { echo 'formal campaign did not exit 0' >&2; exit 1; }
grep -q '14 files found' "$OUT/fuzzer.log"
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
export PYTHONPATH="$ROOT/build/source/websockets-17.4/src"
export PATH="$ROOT/build/venv/bin:$PATH"
build/venv/bin/python prepare-seeds.py --verify --report "$OUT/seed-corpus-manifest-verified.tsv"
find "$OUT/corpus" -maxdepth 1 -type f -print0 | sort -z | xargs -0 sha256sum > "$OUT/corpus-before-replay.sha256"
mkdir -p "$OUT/corpus-merged"
chmod +x harness/fuzz_frames.py
set +e
build/venv/bin/python harness/fuzz_frames.py -merge=1 "$OUT/corpus-merged" "$OUT/corpus" > "$OUT/merge.log" 2>&1
merge_status=$?
set -e
printf '%s\n' "$merge_status" > "$OUT/merge-exit-code.txt"
[[ "$merge_status" -eq 0 ]] || exit "$merge_status"
if grep -Eq 'Permission denied|ModuleNotFoundError|Traceback \(most recent call last\)' "$OUT/merge.log"; then
  echo 'merge subprocess could not run the harness in its pinned environment' >&2
  exit 73
fi
grep -Eq '^MERGE-OUTER: [0-9]+ new files with [0-9]+ new features added; [0-9]+ new coverage edges$' "$OUT/merge.log"
grep -Eq '^MERGE-OUTER: successful in [1-9][0-9]* attempt\(s\)$' "$OUT/merge.log"
printf '%s\n' "$(find "$OUT/corpus-merged" -maxdepth 1 -type f | wc -l)" > "$OUT/merge-output-file-count.txt"
[[ "$(cat "$OUT/merge-output-file-count.txt")" -gt 0 ]] || { echo 'merge produced no corpus inputs' >&2; exit 74; }
mkdir -p "$OUT/post-smoke-corpus" "$OUT/post-smoke-artifacts"
while IFS= read -r seed; do cp "seeds/$seed" "$OUT/post-smoke-corpus/"; done < <(build/venv/bin/python -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
set +e
build/venv/bin/python harness/fuzz_frames.py -runs=1000 -artifact_prefix="$OUT/post-smoke-artifacts/" "$OUT/post-smoke-corpus" > "$OUT/post-smoke.log" 2>&1
smoke_status=$?
set -e
printf '%s\n' "$smoke_status" > "$OUT/post-smoke-exit-code.txt"
[[ "$smoke_status" -eq 0 ]] || exit "$smoke_status"
grep -q 'Done 1000 runs' "$OUT/post-smoke.log"
find "$OUT/corpus" -maxdepth 1 -type f -print0 | sort -z | xargs -0 sha256sum > "$OUT/corpus-after-replay.sha256"
cmp "$OUT/corpus-before-replay.sha256" "$OUT/corpus-after-replay.sha256"
build/venv/bin/python prepare-seeds.py --verify
printf 'merge inputs=%s outputs=%s; post-smoke=1000 runs; formal corpus unchanged\n' \
  "$(wc -l < "$OUT/corpus-before-replay.sha256")" "$(cat "$OUT/merge-output-file-count.txt")" > "$OUT/post-run-validation-summary.txt"
cat "$OUT/post-run-validation-summary.txt"

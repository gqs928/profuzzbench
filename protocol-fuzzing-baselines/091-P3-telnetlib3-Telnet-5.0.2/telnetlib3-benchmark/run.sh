#!/usr/bin/env bash
set -euo pipefail
OUTDIR="${1:-/work/results/telnetlib3-30m}"
DURATION="${2:-1800}"
[[ "$DURATION" =~ ^[0-9]+$ ]] || { echo 'Duration must be integer seconds.' >&2; exit 2; }
if [[ -e "$OUTDIR" ]] && [[ -n "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null)" ]]; then
  echo "Output directory is not empty: $OUTDIR" >&2; exit 2
fi
mkdir -p "$OUTDIR/preflight" "$OUTDIR/campaign" "$OUTDIR/artifacts" "$OUTDIR/post-smoke"
cp /work/build-lock.txt "$OUTDIR/build-lock.txt"
(cd /work/seeds && sha256sum -c SHA256SUMS) > "$OUTDIR/seed-check.txt"
export PATH="/opt/venv/bin:$PATH"
export PYTHONPATH="/opt/venv/lib/python3.12/site-packages:/opt/telnetlib3${PYTHONPATH:+:$PYTHONPATH}"
export PYTHONHASHSEED=0
/opt/venv/bin/python /work/tests/smoke.py /work/seeds > "$OUTDIR/preflight/smoke.json"
printf 'fork_mode=1\nignore_timeouts=1\nignore_ooms=0\nignore_crashes=0\npythonpath=%s\n' "$PYTHONPATH" > "$OUTDIR/fuzz-settings.txt"
mkdir -p "$OUTDIR/campaign/corpus-start"
while read -r hash name; do cp "/work/seeds/$name" "$OUTDIR/campaign/corpus-start/$name"; done < /work/seeds/SHA256SUMS
find "$OUTDIR/campaign/corpus-start" -type f -printf '%f\n' | sort > "$OUTDIR/campaign/initial-files.txt"
date -u +%s > "$OUTDIR/campaign-start-epoch.txt"
set +e
/opt/venv/bin/python /work/tests/fuzz_target.py \
  -fork=1 -ignore_timeouts=1 -ignore_ooms=0 -ignore_crashes=0 \
  -max_total_time="$DURATION" -print_final_stats=1 -timeout=10 \
  -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/campaign/corpus-start" \
  > "$OUTDIR/campaign/atheris.log" 2>&1
FUZZ_STATUS=$?
set -e
date -u +%s > "$OUTDIR/campaign-end-epoch.txt"
ACTUAL_SECONDS=$(( $(cat "$OUTDIR/campaign-end-epoch.txt") - $(cat "$OUTDIR/campaign-start-epoch.txt") ))
printf '%s\n' "$ACTUAL_SECONDS" > "$OUTDIR/campaign-duration-seconds.txt"
printf '%s\n' "$FUZZ_STATUS" > "$OUTDIR/campaign-exit-code.txt"
if [[ "$FUZZ_STATUS" -ne 0 ]]; then exit "$FUZZ_STATUS"; fi
if (( ACTUAL_SECONDS < DURATION )); then
  echo "campaign ended early: ${ACTUAL_SECONDS}s < ${DURATION}s" >&2; exit 1
fi

mkdir -p "$OUTDIR/campaign/merged-corpus"
set +e
/opt/venv/bin/python /work/tests/fuzz_target.py -merge=1 \
  "$OUTDIR/campaign/merged-corpus" "$OUTDIR/campaign/corpus-start" \
  > "$OUTDIR/campaign/merge.log" 2>&1
MERGE_STATUS=$?
set -e
printf '%s\n' "$MERGE_STATUS" > "$OUTDIR/campaign/merge-exit-code.txt"
if [[ "$MERGE_STATUS" -ne 0 ]] || ! find "$OUTDIR/campaign/merged-corpus" -type f -print -quit | grep -q .; then
  echo 'merge did not produce a nonempty corpus' >&2; exit 1
fi
set +e
/opt/venv/bin/python /work/tests/fuzz_target.py \
  -fork=1 -ignore_timeouts=1 -ignore_ooms=0 -ignore_crashes=0 -runs=1000 \
  "$OUTDIR/campaign/merged-corpus" > "$OUTDIR/post-smoke/atheris-1000.log" 2>&1
POST_STATUS=$?
set -e
printf '%s\n' "$POST_STATUS" > "$OUTDIR/post-smoke/exit-code.txt"
if [[ "$POST_STATUS" -ne 0 ]]; then exit "$POST_STATUS"; fi
/opt/venv/bin/python /work/tests/smoke.py /work/seeds > "$OUTDIR/post-smoke/smoke.json"
(cd /work/seeds && sha256sum -c SHA256SUMS) > "$OUTDIR/post-seed-check.txt"
chmod -R a+rX "$OUTDIR"

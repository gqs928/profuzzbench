#!/usr/bin/env bash
set -euo pipefail
OUTDIR="${1:-/work/results/libvncserver-30m}"
DURATION="${2:-1800}"
[[ "$DURATION" =~ ^[0-9]+$ ]] || { echo 'Duration must be integer seconds.' >&2; exit 2; }
[[ ! -e "$OUTDIR" || -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null)" ]] || { echo "Output directory is not empty: $OUTDIR" >&2; exit 2; }
mkdir -p "$OUTDIR/preflight" "$OUTDIR/campaign/corpus-start" "$OUTDIR/artifacts" "$OUTDIR/post-smoke"
cp /work/build-evidence/build-lock.txt "$OUTDIR/build-lock.txt"
(cd /work/seeds && sha256sum -c SHA256SUMS) > "$OUTDIR/seed-check.txt"
python3 /work/tests/seed-smoke.py /opt/libvncserver/fuzz_server /work/seeds \
  "$OUTDIR/preflight/seed-smoke.json" > "$OUTDIR/preflight/seed-smoke-summary.json"
while read -r seed_sha seed_name; do
  [[ -n "$seed_name" ]] || continue
  cp "/work/seeds/$seed_name" "$OUTDIR/campaign/corpus-start/$seed_name"
done < /work/seeds/SHA256SUMS
find "$OUTDIR/campaign/corpus-start" -maxdepth 1 -type f -printf '%f\n' | sort > "$OUTDIR/campaign/initial-files.txt"
EXPECTED_SEED_COUNT="$(wc -l < /work/seeds/SHA256SUMS)"
ACTUAL_SEED_COUNT="$(find "$OUTDIR/campaign/corpus-start" -maxdepth 1 -type f | wc -l)"
if [[ "$ACTUAL_SEED_COUNT" -ne "$EXPECTED_SEED_COUNT" ]]; then
  echo "initial corpus mismatch: expected $EXPECTED_SEED_COUNT seeds, found $ACTUAL_SEED_COUNT files" >&2
  exit 1
fi
printf 'expected_seed_count=%s\nactual_seed_count=%s\n' "$EXPECTED_SEED_COUNT" "$ACTUAL_SEED_COUNT" > "$OUTDIR/campaign/initial-seed-counts.txt"
date -u +%s > "$OUTDIR/campaign-start-epoch.txt"
set +e
/opt/libvncserver/fuzz_server -max_total_time="$DURATION" -print_final_stats=1 \
  -timeout=10 -rss_limit_mb=2048 -artifact_prefix="$OUTDIR/artifacts/" \
  "$OUTDIR/campaign/corpus-start" > "$OUTDIR/campaign/libfuzzer.log" 2>&1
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
/opt/libvncserver/fuzz_server -merge=1 -timeout=10 -rss_limit_mb=2048 \
  "$OUTDIR/campaign/merged-corpus" "$OUTDIR/campaign/corpus-start" \
  > "$OUTDIR/campaign/merge.log" 2>&1
MERGE_STATUS=$?
set -e
printf '%s\n' "$MERGE_STATUS" > "$OUTDIR/campaign/merge-exit-code.txt"
if [[ "$MERGE_STATUS" -ne 0 ]] || ! find "$OUTDIR/campaign/merged-corpus" -type f -print -quit | grep -q .; then
  echo 'libFuzzer merge did not produce a nonempty corpus' >&2; exit 1
fi
set +e
/opt/libvncserver/fuzz_server -runs=1000 -timeout=10 -rss_limit_mb=2048 \
  "$OUTDIR/campaign/merged-corpus" > "$OUTDIR/post-smoke/libfuzzer-1000.log" 2>&1
POST_STATUS=$?
set -e
printf '%s\n' "$POST_STATUS" > "$OUTDIR/post-smoke/exit-code.txt"
if [[ "$POST_STATUS" -ne 0 ]]; then exit "$POST_STATUS"; fi
(cd /work/seeds && sha256sum -c SHA256SUMS) > "$OUTDIR/post-seed-check.txt"
chmod -R a+rX "$OUTDIR"

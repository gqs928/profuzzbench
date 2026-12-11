#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

duration=${1:-1800}
name=${2:-preflight}
out=${RUN_OUTDIR:-results/$name}
seed=${FUZZ_SEED:-1}
binary=./build/krb5/fuzz_asn
corpus="$out/corpus"
artifacts="$out/artifacts"
[[ "$duration" =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ "$seed" =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
if [[ -n ${RUN_OUTDIR:-} ]]; then
  mkdir -p "$out"
  [[ -z "$(find "$out" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty: $out" >&2; exit 2; }
fi
mkdir -p "$corpus" "$artifacts"
if [ ! -f "$out/seed-copy.done" ]; then
  cp -a seeds/. "$corpus/"
  touch "$out/seed-copy.done"
fi

printf 'requested_duration_seconds=%s\nseed=%s\nsource_sha256=%s\nseed_count=%s\n' \
  "$duration" "$seed" \
  "$(sha256sum source/krb5-1.22.3.tar.gz | awk '{print $1}')" \
  "$(find "$corpus" -maxdepth 1 -type f | wc -l)" \
  > "$out/run-parameters.txt"

set +e
"$binary" "$corpus" -seed="$seed" -max_total_time="$duration" -max_len=2048 \
  -timeout=10 -rss_limit_mb=4096 -print_final_stats=1 \
  -artifact_prefix="$artifacts/" \
  2>&1 | tee "$out/fuzzer.log"
status=${PIPESTATUS[0]}
set -e
printf '%s\n' "$status" > "$out/exit-code.txt"
exit "$status"

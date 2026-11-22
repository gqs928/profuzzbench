#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

duration=${1:-1800}
name=${2:-preflight}
binary=./build/krb5/fuzz_asn
corpus="results/$name/corpus"
artifacts="results/$name/artifacts"
mkdir -p "$corpus" "$artifacts"
if [ ! -f "results/$name/seed-copy.done" ]; then
  cp -a seeds/. "$corpus/"
  touch "results/$name/seed-copy.done"
fi

printf 'requested_duration_seconds=%s\nsource_sha256=%s\nseed_count=%s\n' \
  "$duration" \
  "$(sha256sum source/krb5-1.22.3.tar.gz | awk '{print $1}')" \
  "$(find "$corpus" -maxdepth 1 -type f | wc -l)" \
  > "results/$name/run-parameters.txt"

set +e
"$binary" "$corpus" -max_total_time="$duration" -max_len=2048 \
  -timeout=10 -rss_limit_mb=4096 -print_final_stats=1 \
  -artifact_prefix="$artifacts/" \
  2>&1 | tee "results/$name/fuzzer.log"
status=${PIPESTATUS[0]}
set -e
printf '%s\n' "$status" > "results/$name/exit-code.txt"
exit "$status"

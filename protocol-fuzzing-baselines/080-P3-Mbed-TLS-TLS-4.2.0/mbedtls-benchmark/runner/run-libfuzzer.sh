#!/bin/sh
set -eu

mode=${1:-preflight}
case "$mode" in
  preflight) duration=60; run=preflight-60s ;;
  formal) duration=1800; run=formal-30m ;;
  *) echo "usage: $0 {preflight|formal}" >&2; exit 2 ;;
esac

rm -rf "/results/$run"
mkdir -p "/results/$run/corpus" "/results/$run/artifacts"
cp -a /opt/mbedtls/seeds/. "/results/$run/corpus/"
exec /opt/mbedtls/fuzz_server \
  -max_total_time="$duration" -max_len=1048575 \
  -timeout=1 -rss_limit_mb=2048 -print_final_stats=1 \
  -artifact_prefix="/results/$run/artifacts/" "/results/$run/corpus/"

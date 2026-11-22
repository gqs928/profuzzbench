#!/bin/sh
set -eu

mode=${1:-preflight}
case "$mode" in
  preflight) duration=60; run=preflight-60s ;;
  formal) duration=1800; run=formal-30m ;;
  *) echo "usage: $0 {preflight|formal}" >&2; exit 2 ;;
esac

rm -rf "/results/$run"
mkdir -p "/results/$run"
# Host-side tooling must be able to add container logs and timing metadata here.
chmod 0777 "/results/$run"
mkdir -p "/results/$run/corpus" "/results/$run/artifacts"
cp /opt/benchmark/seeds/cross-implementation/libreswan-header-seeds/*.bin "/results/$run/corpus/"
set +e
/opt/benchmark/fuzz_ike \
  -max_total_time="$duration" -max_len=10000 -timeout=1 \
  -rss_limit_mb=2048 -print_final_stats=1 \
  -artifact_prefix="/results/$run/artifacts/" "/results/$run/corpus/"
engine_rc=$?
set -e
printf 'fuzzer_exit_status=%s\n' "$engine_rc" > "/results/$run/runner-status.txt"
exit "$engine_rc"

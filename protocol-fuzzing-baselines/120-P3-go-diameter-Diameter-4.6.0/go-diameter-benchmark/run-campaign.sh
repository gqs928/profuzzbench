#!/bin/sh
set -eu

if [ "$#" -ne 2 ]; then
    echo "usage: run-campaign.sh SECONDS LABEL" >&2
    exit 2
fi
seconds=$1
label=$2
results_root=${RESULTS_ROOT:-/results}
campaign_dir="$results_root/$label"
source_dir="$campaign_dir/source"
mkdir -p "$campaign_dir"
cp -a /opt/go-diameter-benchmark/source "$source_dir"
mkdir -p "$campaign_dir/seeds/corpus"
cp -a /opt/go-diameter-benchmark/seeds/corpus/. "$campaign_dir/seeds/corpus/"

go version > "$campaign_dir/go-version.txt"
go env GOOS GOARCH GOTOOLCHAIN > "$campaign_dir/go-env.txt"
start_utc=$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')
read start_uptime _ < /proc/uptime
printf 'requested_seconds=%s\nlabel=%s\nstart_utc=%s\nstart_monotonic_uptime_seconds=%s\n' \
    "$seconds" "$label" "$start_utc" "$start_uptime" > "$campaign_dir/host-run-metadata.txt"

set +e
cd "$source_dir"
GOMAXPROCS=1 GOCACHE=/tmp/go-diameter-gocache \
    go test ./benchmarkfuzz -run='^$' -fuzz='^FuzzReadMessage$' \
    -fuzztime="${seconds}s" -parallel=1 -timeout=40m -count=1 \
    > "$campaign_dir/fuzzer.log" 2>&1
exit_code=$?
set -e
printf '%s\n' "$exit_code" > "$campaign_dir/exit-code.txt"

end_utc=$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')
read end_uptime _ < /proc/uptime
elapsed=$(awk -v start="$start_uptime" -v end="$end_uptime" 'BEGIN { printf "%.3f", end-start }')
printf 'end_utc=%s\nend_monotonic_uptime_seconds=%s\nwrapper_elapsed_seconds=%s\ncontainer_exit_code=%s\n' \
    "$end_utc" "$end_uptime" "$elapsed" "$exit_code" \
    >> "$campaign_dir/host-run-metadata.txt"

if [ -d "$source_dir/benchmarkfuzz/testdata/fuzz/FuzzReadMessage" ]; then
    mkdir -p "$campaign_dir/final-corpus"
    cp -a "$source_dir/benchmarkfuzz/testdata/fuzz/FuzzReadMessage/." "$campaign_dir/final-corpus/"
fi
mkdir -p "$campaign_dir/final-corpus"
for seed_file in /opt/go-diameter-benchmark/seeds/corpus/*; do
    [ -f "$seed_file" ] || continue
    seed_name=${seed_file##*/}
    cp "$seed_file" "$campaign_dir/final-corpus/initial-$seed_name"
done
if [ -d /tmp/go-diameter-gocache/fuzz ]; then
    cp -a /tmp/go-diameter-gocache/fuzz "$campaign_dir/fuzz-cache"
    find /tmp/go-diameter-gocache/fuzz -type f | while IFS= read -r fuzz_input; do
        if [ "$(head -n 1 "$fuzz_input" 2>/dev/null || true)" = "go test fuzz v1" ]; then
            fuzz_name=${fuzz_input##*/}
            cp -n "$fuzz_input" "$campaign_dir/final-corpus/queue-$fuzz_name"
        fi
    done
fi
set +e
/opt/go-diameter-benchmark/run-replay.sh "$campaign_dir/final-corpus" > "$campaign_dir/final-replay.log" 2>&1
replay_exit_code=$?
set -e
printf '%s\n' "$replay_exit_code" > "$campaign_dir/final-replay-exit-code.txt"
tail -n 80 "$campaign_dir/fuzzer.log"
tail -n 20 "$campaign_dir/final-replay.log"
if [ "$replay_exit_code" -ne 0 ]; then
    exit "$replay_exit_code"
fi
exit "$exit_code"

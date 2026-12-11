#!/bin/sh
set -eu
if [ "$#" -ne 3 ]; then
    echo 'usage: ./run-direct-network-smoke.sh OUTDIR SECONDS SEED' >&2
    exit 2
fi
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=$1
SECONDS_TO_RUN=$2
SEED=$3
case "$SECONDS_TO_RUN:$SEED" in *[!0-9:]*|:*) echo 'duration and seed must be integers' >&2; exit 2;; esac
case "$OUT" in /*) ;; *) OUT="$ROOT/$OUT";; esac
mkdir -p "$OUT/corpus" "$OUT/artifacts"
if [ -n "$(find "$OUT/corpus" -mindepth 1 -maxdepth 1 -print -quit)" ]; then
    echo "corpus directory must be empty: $OUT/corpus" >&2
    exit 2
fi
cp "$ROOT"/seeds/corpus/* "$OUT/corpus/"
cp "$ROOT"/seeds/SEED-MANIFEST.tsv "$OUT/seed-manifest.tsv"
printf 'target=OpenMUC j60870 1.8.0 IEC-104 server\ntransport=loopback TCP\nrequested_seconds=%s\nseed=%s\n' \
    "$SECONDS_TO_RUN" "$SEED" > "$OUT/run-parameters.txt"
set +e
"$ROOT/tools/jazzer/jazzer" \
    --cp="$ROOT/network-build/fuzzer-classes:$ROOT/source/j60870/build/libs/j60870-1.8.0.jar" \
    --target_class=org.openmuc.j60870.NetworkJ60870Fuzzer \
    -seed="$SEED" -max_total_time="$SECONDS_TO_RUN" -timeout=25 -rss_limit_mb=1536 \
    -print_final_stats=1 -artifact_prefix="$OUT/artifacts/" "$OUT/corpus" \
    > "$OUT/run.log" 2>&1
STATUS=$?
set -e
printf '%s\n' "$STATUS" > "$OUT/exit-code"
if [ "$STATUS" -ne 0 ]; then
    echo "Jazzer exited $STATUS; inspect $OUT/run.log" >&2
    exit "$STATUS"
fi
grep -Eq 'stat::number_of_executed_units: [1-9][0-9]*' "$OUT/run.log" || {
    echo 'fuzzer completed no inputs' >&2
    exit 70
}
grep -Eq '^DIRECT_PROTOCOL_STATS connections=[1-9][0-9]* asdus=[1-9][0-9]*$' "$OUT/run.log" || {
    echo 'server did not report both connections and decoded ASDUs' >&2
    exit 71
}
echo 'loopback TCP connection and IEC-104 ASDU callbacks observed.'

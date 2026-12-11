#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ "$#" -ne 3 ]; then echo 'usage: ./run.sh OUTDIR DURATION_SECONDS SEED' >&2; exit 2; fi
OUT=$1; DURATION=$2; SEED=$3
case "$DURATION:$SEED" in *[!0-9:]*|:*) echo 'duration and seed must be integers' >&2; exit 2;; esac
[ "$DURATION" -gt 0 ] || { echo 'duration must be positive' >&2; exit 2; }
case "$OUT" in /*) ;; *) OUT="$ROOT/$OUT";; esac
[ ! -e "$OUT" ] || { echo "refusing to overwrite: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
if [ ! -d "$ROOT/results/build/classes" ]; then sh "$ROOT/build.sh"; fi
find "$ROOT/seeds" -maxdepth 1 -type f \( -name '[0-9a-f]*' -o -name '*.bin' \) -exec cp -n {} "$OUT/corpus/" \;
printf 'target=BACnet4J BACnet/IP loopback UDP service
requested_seconds=%s
seed=%s
' "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
set +e
"$ROOT/run_fuzz.sh" -seed="$SEED" -max_total_time="$DURATION" -max_len=2048 -artifact_prefix="$OUT/artifacts/" "$OUT/corpus" > "$OUT/fuzz.log" 2>&1
status=$?
set -e
tail -n 1 "$OUT/fuzz.log"
exit "$status"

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
if [ ! -x "$ROOT/results/build/fuzz_dtlsserver_udp" ]; then sh "$ROOT/build.sh"; fi
cp "$ROOT/seeds/dtlsserver" "$OUT/corpus/"
printf 'target=Mbed TLS DTLS server via loopback UDP
requested_seconds=%s
seed=%s
' "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
ASAN_OPTIONS=detect_leaks=0 "$ROOT/results/build/fuzz_dtlsserver_udp" -seed="$SEED" -max_total_time="$DURATION" -max_len=1476 -artifact_prefix="$OUT/artifacts/" "$OUT/corpus" > "$OUT/fuzz.log" 2>&1

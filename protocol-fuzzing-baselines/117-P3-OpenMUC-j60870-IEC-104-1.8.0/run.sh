#!/bin/sh
set -eu
if [ "$#" -ne 3 ]; then echo 'usage: ./run.sh OUTDIR DURATION_SECONDS SEED' >&2; exit 2; fi
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=$1; DURATION=$2; SEED=$3
case "$DURATION:$SEED" in *[!0-9:]*|:*) echo 'duration and seed must be integers' >&2; exit 2;; esac
case "$OUT" in /*) ;; *) OUT="$ROOT/$OUT";; esac
if [ -e "$OUT" ]; then echo "refusing to overwrite: $OUT" >&2; exit 2; fi
mkdir -p "$OUT"
if [ ! -x "$ROOT/tools/jazzer/jazzer" ]; then chmod +x "$ROOT/tools/jazzer/jazzer"; fi
if [ ! -f "$ROOT/network-build/fuzzer-classes/org/openmuc/j60870/NetworkJ60870Fuzzer.class" ]; then
  sh "$ROOT/build-direct-network.sh"
fi
exec sh "$ROOT/run-direct-network-smoke.sh" "$OUT" "$DURATION" "$SEED"

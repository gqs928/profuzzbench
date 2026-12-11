#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: ./run.sh OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUT=$1; DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo 'duration and seed must be nonnegative integers (duration positive)' >&2; exit 2; }
[[ $OUT = /* ]] || OUT="$ROOT/$OUT"
OUT=$(realpath -m -- "$OUT")
[[ ! -e $OUT ]] || { echo "refusing to overwrite: $OUT" >&2; exit 2; }
mkdir -p "$OUT"
printf 'target=gRPC Core HPACK parser via loopback TCP
requested_seconds=%s
requested_seed=%s
seed_control=FuzzTest runtime-managed; requested seed recorded but not forwarded by the upstream binary interface
' "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
if [[ ! -x "$ROOT/results/bin/hpack_parser_tcp_fuzzer" ]]; then bash "$ROOT/build-direct-tcp.sh"; fi
exec "$ROOT/run-direct-tcp.sh" "$OUT/target" "$DURATION"

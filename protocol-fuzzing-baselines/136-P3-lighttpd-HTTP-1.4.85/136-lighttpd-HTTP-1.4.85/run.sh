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
if [[ ! -x "$ROOT/source/lighttpd-1.4.85/build/src/lighttpd" ]]; then
  echo 'direct TCP server binary is missing; see README.md build instructions' >&2; exit 2
fi
printf 'target=lighttpd HTTP/1 loopback TCP service
requested_seconds=%s
seed=%s
' "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
python3 "$ROOT/direct_tcp_fuzz.py" --duration "$DURATION" --seed "$SEED" --log "$OUT/fuzz.log"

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
BUILD="${LIBRESSL_DIRECT_BUILD:-/tmp/libressl-141-direct-20261207}"
SERVER="$BUILD/direct_tls_server"
if [[ ! -x "$SERVER" ]]; then
  [[ ! -e "$BUILD" ]] || { echo "build directory exists without server: $BUILD (set LIBRESSL_DIRECT_BUILD to an empty build path)" >&2; exit 2; }
  bash "${ROOT}/fuzz/build_direct_server.sh" "$BUILD"
fi
export LIBRESSL_DIRECT_BUILD="$BUILD"
exec "$ROOT/fuzz/run_direct_tls.sh" "$OUT" "$DURATION" "$SEED"

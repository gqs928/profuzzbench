#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUT=$(realpath -m -- "$1"); DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration must be positive and seed non-negative" >&2; exit 2; }
[[ ! -e $OUT || -d $OUT ]] || { echo "OUTDIR must be a directory" >&2; exit 2; }
mkdir -p "$OUT"
[[ -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "OUTDIR must be empty" >&2; exit 2; }
BUILD=${WOLFSSL_DIRECT_BUILD:-$(mktemp -d /tmp/direct-drive-142.XXXXXX)}
BUILD_CREATED=0
[[ -n ${WOLFSSL_DIRECT_BUILD:-} ]] || BUILD_CREATED=1
export WOLFSSL_DIRECT_BUILD="$BUILD"
export WOLFSSL_BUILD_LOG_DIR="$OUT/build-logs"
cleanup_build() {
  if [[ $BUILD_CREATED -eq 1 ]]; then python3 - "$BUILD" <<'PY'
from pathlib import Path
import shutil,sys
shutil.rmtree(Path(sys.argv[1]),ignore_errors=True)
PY
  fi
}
trap cleanup_build EXIT
if [[ ! -x "$BUILD/direct_tls_server" || ! -f "$BUILD/server.crt" || ! -f "$BUILD/server.key" ]]; then
  "$ROOT/fuzz/build_direct_server.sh" "$BUILD" >"$OUT/build.log" 2>&1
fi
"$ROOT/fuzz/run_direct_tls.sh" "$OUT/campaign" "$DURATION" "$SEED"

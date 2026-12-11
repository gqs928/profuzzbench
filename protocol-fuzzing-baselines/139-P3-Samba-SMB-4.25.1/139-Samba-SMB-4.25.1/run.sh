#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: SAMBD_BIN=/path/to/smbd $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUT=$(realpath -m -- "$1")
[[ ! -e $OUT || -d $OUT ]] || { echo "OUTDIR must be a directory" >&2; exit 2; }
mkdir -p "$OUT"
[[ -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "OUTDIR must be empty" >&2; exit 2; }
if [[ -z ${SAMBD_BIN:-} ]]; then
  BUILD=${SAMBA_DIRECT_BUILD:-$(mktemp -d /tmp/direct-drive-139.XXXXXX)}
  BUILD_CREATED=0
  [[ -n ${SAMBA_DIRECT_BUILD:-} ]] || BUILD_CREATED=1
  cleanup_build() {
    for log in configure.log build.log; do
      [[ ! -f "$BUILD/$log" ]] || cp "$BUILD/$log" "$OUT/${log%.log}-direct-server.log"
    done
    if [[ ${BUILD_CREATED:-0} -eq 1 ]]; then python3 - "$BUILD" <<'PY'
from pathlib import Path
import shutil,sys
shutil.rmtree(Path(sys.argv[1]),ignore_errors=True)
PY
    fi
  }
  trap cleanup_build EXIT
  SAMBD_BIN="$BUILD/samba-4.25.1/bin/default/source3/smbd/smbd"
  if [[ ! -x "$SAMBD_BIN" ]]; then
    if [[ ! -x "$BUILD/samba-4.25.1/configure" ]]; then
      [[ ! -e $BUILD || -z "$(find "$BUILD" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "build directory is not empty and contains no Samba source: $BUILD" >&2; exit 2; }
      mkdir -p "$BUILD"
    fi
    "$ROOT/fuzz/build_direct_server.sh" "$BUILD" > "$OUT/build.log" 2>&1
  fi
  if ! "$SAMBD_BIN" --version 2>&1 | grep -q 'Version 4.25.1'; then
    echo "built smbd is not Samba 4.25.1" >&2; exit 2
  fi
  export LD_LIBRARY_PATH="$BUILD/samba-4.25.1/bin/shared/private${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  export SAMBD_BIN
fi
set +e
"$ROOT/fuzz/run_direct_smb.sh" "$OUT/campaign" "$2" "$3"
rc=$?
set -e
exit "$rc"

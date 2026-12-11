#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUT=$(realpath -m -- "$1"); DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration must be positive and seed non-negative" >&2; exit 2; }
[[ ! -e $OUT || -d $OUT ]] || { echo "OUTDIR must be a directory" >&2; exit 2; }
mkdir -p "$OUT"
[[ -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "OUTDIR must be empty" >&2; exit 2; }
BUILD=${DROPBEAR_DIRECT_BUILD:-$(mktemp -d /tmp/direct-drive-140.XXXXXX)}
BUILD_CREATED=0
[[ -n ${DROPBEAR_DIRECT_BUILD:-} ]] || BUILD_CREATED=1
SERVER_PID=
cleanup() {
  if [[ -n $SERVER_PID ]] && kill -0 "$SERVER_PID" 2>/dev/null; then kill -TERM "$SERVER_PID" 2>/dev/null || true; fi
  if [[ -n $SERVER_PID ]]; then wait "$SERVER_PID" 2>/dev/null || true; fi
  if [[ $BUILD_CREATED -eq 1 ]]; then python3 - "$BUILD" <<'PY'
from pathlib import Path
import shutil,sys
shutil.rmtree(Path(sys.argv[1]),ignore_errors=True)
PY
  fi
}
trap cleanup EXIT INT TERM
SERVER=${DROPBEAR_BIN:-"$BUILD/dropbear-2026.94/dropbear"}
KEYGEN=${DROPBEARKEY_BIN:-"$BUILD/dropbear-2026.94/dropbearkey"}
if [[ ! -x $SERVER || ! -x $KEYGEN ]]; then
  [[ ! -e $BUILD || -z "$(find "$BUILD" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "build directory is not empty: $BUILD" >&2; exit 2; }
  mkdir -p "$BUILD"
  "$ROOT/fuzz/build_direct_server.sh" "$BUILD" >"$OUT/build.log" 2>&1
fi
[[ -x $SERVER && -x $KEYGEN ]] || { echo "Dropbear direct server binaries missing" >&2; exit 2; }
PORT=${DROPBEAR_DIRECT_PORT:-2222}; KEY="$OUT/hostkey"; PIDFILE="$OUT/dropbear.pid"; SERVER_LOG="$OUT/server.log"
"$KEYGEN" -t ed25519 -f "$KEY" >/dev/null 2>&1
"$SERVER" -F -E -p "127.0.0.1:$PORT" -r "$KEY" -P "$PIDFILE" >"$SERVER_LOG" 2>&1 & SERVER_PID=$!
ready=0
for _ in $(seq 1 100); do
  if python3 - "$PORT" <<'PY' >/dev/null 2>&1
import socket,sys
with socket.create_connection(('127.0.0.1',int(sys.argv[1])),timeout=.1):pass
PY
  then ready=1; break; fi
  sleep .05
done
[[ $ready -eq 1 ]] || { cat "$SERVER_LOG" >&2; echo "Dropbear failed to listen" >&2; exit 1; }
python3 "$ROOT/fuzz/direct_ssh_session_smoke.py" --host 127.0.0.1 --port "$PORT" \
  --seconds "$DURATION" --seed "$SEED" --log "$OUT/events.jsonl" >"$OUT/summary.stdout.json"
cat "$SERVER_LOG" >"$OUT/server.final.log"

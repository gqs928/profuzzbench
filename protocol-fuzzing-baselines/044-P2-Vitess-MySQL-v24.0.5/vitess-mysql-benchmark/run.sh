#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then
  echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2
  exit 2
fi
OUTDIR=$1
DURATION=$2
SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
mkdir -p "$OUTDIR"
OUTDIR=$(CDPATH= cd -- "$OUTDIR" && pwd)
[[ -z $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit) ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
startup_pid=""
startup_log=$(mktemp "${TMPDIR:-/tmp}/vitess-startup.XXXXXX")
source "$ROOT/target.env"
mkdir -p "$ROOT/build"
cc -O2 -Wall -Wextra -Werror -DMYSQL_PORT="$MYSQL_BACKEND_PORT" \
  "$ROOT/mysql-ready-check.c" -o "$ROOT/build/mysql-ready-check"
cleanup() {
  status=$?
  trap - EXIT
  if [[ -n "$startup_pid" ]] && kill -0 "$startup_pid" 2>/dev/null; then
    kill -TERM "$startup_pid" 2>/dev/null || true
    wait "$startup_pid" 2>/dev/null || true
  fi
  if [[ -f "$startup_log" ]]; then mv "$startup_log" "$OUTDIR/service-start.log"; fi
  if [[ -x "$ROOT/stop-server-and-remove-image.sh" ]]; then
    "$ROOT/stop-server-and-remove-image.sh" >"$OUTDIR/cleanup.log" 2>&1 || status=$?
  fi
  printf 'target=Vitess v24.0.5\nrequested_duration_seconds=%s\naflnet_seed=%s\nexit_status=%s\n' \
    "$DURATION" "$SEED" "$status" >"$OUTDIR/run-parameters.txt"
  printf 'exit_status=%s\nrequested_duration_seconds=%s\n' "$status" "$DURATION" >"$OUTDIR/run-status-wrapper.txt"
  exit "$status"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
"$ROOT/start-server.sh" >"$startup_log" 2>&1 &
startup_pid=$!
ready=0
for _ in $(seq 1 360); do
  if   python3 "$ROOT/protocol_smoke.py" --port "$MYSQL_PROXY_PORT" --quiet >/dev/null 2>&1; then ready=1; break; fi
  sleep 1
done
if [[ $ready != 1 ]]; then
  echo "target service did not become ready within 360 seconds" >&2
  cat "$startup_log" >&2 || true
  exit 1
fi
AFLNET_SEED=$SEED "$ROOT/fuzz.sh" "$OUTDIR" "$DURATION"
cp "$ROOT/build/target-version-runtime.txt" "$OUTDIR/target-version-runtime.txt"
python3 "$ROOT/protocol_smoke.py" --port "$MYSQL_PROXY_PORT" >"$OUTDIR/post-run-protocol-smoke.log"

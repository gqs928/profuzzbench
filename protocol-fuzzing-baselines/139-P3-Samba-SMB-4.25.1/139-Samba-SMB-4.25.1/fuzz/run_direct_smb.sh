#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -ne 3 ]]; then
  echo "usage: SAMBD_BIN=/path/to/smbd $0 OUTDIR DURATION_SECONDS SEED" >&2
  exit 2
fi
[[ -n ${SAMBD_BIN:-} && -x $SAMBD_BIN ]] || { echo "set SAMBD_BIN to the built Samba 4.25.1 smbd" >&2; exit 2; }
OUTDIR=$1
DURATION=$2
SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration and seed must be non-negative integers (duration > 0)" >&2; exit 2; }
mkdir -p "$OUTDIR"
OUTDIR=$(CDPATH= cd -- "$OUTDIR" && pwd)
[[ -z $(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit) ]] || { echo "output directory must be empty: $OUTDIR" >&2; exit 2; }
[[ $("$SAMBD_BIN" --version 2>&1) == *"Version 4.25.1"* ]] || { echo "SAMBD_BIN is not Samba 4.25.1" >&2; exit 2; }

RUN=$(mktemp -d /tmp/samba-139-direct.XXXXXX)
mkdir -p "$RUN/share" "$RUN/private" "$RUN/lock" "$RUN/state" "$RUN/cache" "$RUN/ncalrpc" "$RUN/pid"
cat > "$RUN/smb.conf" <<EOF
[global]
workgroup = WORKGROUP
server role = standalone server
security = user
map to guest = Bad User
smb ports = 1445
interfaces = 127.0.0.1
bind interfaces only = yes
pid directory = $RUN/pid
lock directory = $RUN/lock
state directory = $RUN/state
cache directory = $RUN/cache
private dir = $RUN/private
ncalrpc dir = $RUN/ncalrpc
log file = $RUN/log.%m
passdb backend = tdbsam
[share]
path = $RUN/share
read only = no
guest ok = yes
EOF

cleanup() {
  if [[ -s "$RUN/pid/smbd.pid" ]]; then
    kill -TERM "$(cat "$RUN/pid/smbd.pid")" 2>/dev/null || true
  fi
  if [[ -f "$RUN/log.127.0.0.1" ]]; then
    cp "$RUN/log.127.0.0.1" "$OUTDIR/samba-server.log"
    gzip -9 "$OUTDIR/samba-server.log"
  fi
}
trap cleanup EXIT INT TERM

"$SAMBD_BIN" -D -s "$RUN/smb.conf" > "$OUTDIR/server-start.log" 2>&1
python3 - "$OUTDIR" <<'PY'
import socket, sys, time
deadline = time.monotonic() + 10
while time.monotonic() < deadline:
    try:
        with socket.create_connection(("127.0.0.1", 1445), timeout=0.2):
            break
    except OSError:
        time.sleep(0.1)
else:
    raise SystemExit("smbd did not listen on 127.0.0.1:1445")
PY
printf '%s\n' "target=Samba 4.25.1 smbd" "protocol=SMB2 NEGOTIATE over TCP loopback" "duration_seconds=$DURATION" "seed=$SEED" "feedback=black-box request/response; no source coverage claim" > "$OUTDIR/run-parameters.txt"
python3 "$ROOT/fuzz/direct_smb_smoke.py" --host 127.0.0.1 --port 1445 \
  --seconds "$DURATION" --seed "$SEED" --summary-only --log "$OUTDIR/events.jsonl" \
  > "$OUTDIR/summary.stdout.json" 2> "$OUTDIR/driver.stderr.log"

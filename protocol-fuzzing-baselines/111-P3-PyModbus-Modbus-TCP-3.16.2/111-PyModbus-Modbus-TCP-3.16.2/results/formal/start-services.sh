#!/usr/bin/env bash
set -euo pipefail
WORK=${WORKDIR:-/tmp/pymodbus-bench}
LOGS=${TARGET_LOG_DIR:-${WORK}/logs}
mkdir -p "$WORK" "$LOGS"
log="${LOGS}/$(date +%s%N)-pymodbus.log"
ulimit -c 0
PYTHONPATH=/opt/pymodbus python3 /opt/pymodbus-bench/pymodbus_server.py --host 127.0.0.1 --port 1502 >"$log" 2>&1 &
pid=$!
echo "$pid" >"${WORK}/service.pid"
echo "$log" >"${WORK}/active-log.txt"
for _ in $(seq 1 300); do
  if python3 -c 'import socket,sys; s=socket.socket(); s.settimeout(.1); rc=s.connect_ex(("127.0.0.1",int(sys.argv[1]))); s.close(); raise SystemExit(0 if rc==0 else 1)' 1502; then exit 0; fi
  if ! kill -0 "$pid" 2>/dev/null; then cat "$log" >&2; exit 1; fi
  sleep .05
done
echo 'PyModbus did not listen on 127.0.0.1:1502' >&2
cat "$log" >&2
exit 1

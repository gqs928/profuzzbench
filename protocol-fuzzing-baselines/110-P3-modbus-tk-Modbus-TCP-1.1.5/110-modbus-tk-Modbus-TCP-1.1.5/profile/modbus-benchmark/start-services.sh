#!/usr/bin/env bash
set -euo pipefail
WORK=${WORKDIR:-/tmp/modbus-bench}
LOGS=${TARGET_LOG_DIR:-${WORK}/logs}
KIND=${TARGET_KIND:-libmodbus}
mkdir -p "$WORK" "$LOGS"
stamp=$(date +%s%N)
case "$KIND" in
  libmodbus) port=1502; command=(/opt/modbus/libmodbus-server --port "$port"); name=libmodbus ;;
  modbus-tk) port=1503; command=(python3 /opt/modbus/modbus_tk_server.py --port "$port"); name=modbus-tk ;;
  *) echo "unknown TARGET_KIND: $KIND" >&2; exit 2 ;;
esac
log="${LOGS}/${stamp}-${name}.log"
ulimit -c 0
export ASAN_OPTIONS=${ASAN_OPTIONS:-abort_on_error=1:detect_leaks=0:symbolize=1}
"${command[@]}" >"$log" 2>&1 &
echo $! >"${WORK}/service.pid"
echo "$log" >"${WORK}/active-log.txt"
for _ in $(seq 1 300); do
  if python3 -c 'import socket,sys; s=socket.socket(); s.settimeout(.1); ok=s.connect_ex(("127.0.0.1",int(sys.argv[1])))==0; s.close(); raise SystemExit(0 if ok else 1)' "$port"; then exit 0; fi
  if ! kill -0 "$(cat "${WORK}/service.pid")" 2>/dev/null; then cat "$log" >&2; exit 1; fi
  sleep .05
done
echo "${name} did not listen on 127.0.0.1:${port}" >&2
cat "$log" >&2
exit 1

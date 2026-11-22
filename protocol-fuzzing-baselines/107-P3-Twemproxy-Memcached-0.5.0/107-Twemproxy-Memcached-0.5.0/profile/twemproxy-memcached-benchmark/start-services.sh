#!/usr/bin/env bash
set -euo pipefail
BASE=${BASE:-/opt/benchmark}
WORK=${WORKDIR:-/tmp/twemproxy-bench}
LOGS=${TARGET_LOG_DIR:-${WORK}/logs}
mkdir -p "$WORK" "$LOGS"
stamp=$(date +%s%N)
memcached_log="${LOGS}/${stamp}-memcached.log"
nutcracker_log="${LOGS}/${stamp}-nutcracker.log"
memcached -u benchmark -l 127.0.0.1 -p 11212 -U 0 -m 64 -P "${WORK}/memcached.pid" >"$memcached_log" 2>&1 &
echo $! >"${WORK}/memcached.launch-pid"
for _ in $(seq 1 200); do
  if python3 -c 'import socket; s=socket.create_connection(("127.0.0.1",11212),.1); s.close()' 2>/dev/null; then break; fi
  sleep .05
done
python3 -c 'import socket; s=socket.create_connection(("127.0.0.1",11212),1); s.close()'
/opt/twemproxy/nutcracker -c "$BASE/nutcracker.yml" -v 5 >>"$nutcracker_log" 2>&1 &
echo $! >"${WORK}/nutcracker.pid"
for _ in $(seq 1 200); do
  if python3 -c 'import socket; s=socket.create_connection(("127.0.0.1",11211),.1); s.close()' 2>/dev/null; then break; fi
  sleep .05
done
python3 -c 'import socket; s=socket.create_connection(("127.0.0.1",11211),1); s.close()'
printf '%s\n%s\n' "$memcached_log" "$nutcracker_log" >"${WORK}/active-logs.txt"

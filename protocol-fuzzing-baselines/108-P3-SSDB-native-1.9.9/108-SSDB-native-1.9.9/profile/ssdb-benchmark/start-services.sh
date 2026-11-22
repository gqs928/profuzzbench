#!/usr/bin/env bash
set -euo pipefail
WORK=${WORKDIR:-/tmp/ssdb-bench}
LOGS=${TARGET_LOG_DIR:-${WORK}/logs}
mkdir -p "$WORK" "$LOGS" "${WORK}/data"
stamp=$(date +%s%N)
/usr/bin/python3 /opt/ssdb/prepare-conf.py /opt/ssdb/ssdb.conf "${WORK}/ssdb.conf" --work-dir "${WORK}/data" --port 8888
cd /opt/ssdb
./ssdb-server "${WORK}/ssdb.conf" >"${LOGS}/${stamp}-ssdb.log" 2>&1 &
echo $! >"${WORK}/ssdb.pid"
for _ in $(seq 1 200); do
  if python3 -c 'import socket; s=socket.create_connection(("127.0.0.1",8888),.1); s.close()' 2>/dev/null; then break; fi
  sleep .05
done
python3 -c 'import socket; s=socket.create_connection(("127.0.0.1",8888),1); s.close()'

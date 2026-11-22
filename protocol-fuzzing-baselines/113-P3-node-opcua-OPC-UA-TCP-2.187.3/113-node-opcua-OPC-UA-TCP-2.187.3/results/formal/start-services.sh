#!/usr/bin/env bash
set -euo pipefail
WORK=${WORKDIR:-/tmp/node-opcua-bench}
LOGS=${TARGET_LOG_DIR:-${WORK}/logs}
mkdir -p "$WORK" "$LOGS"
log="${LOGS}/$(date +%s%N)-node-opcua.log"
ulimit -c 0
cd "$WORK"
node /opt/node-opcua-bench/server.mjs >"$log" 2>&1 &
pid=$!
echo "$pid" >"${WORK}/service.pid"
echo "$log" >"${WORK}/active-log.txt"
for _ in $(seq 1 300); do
  if node --input-type=commonjs -e 'const net=require("net");const s=net.connect({host:"127.0.0.1",port:4841},()=>{s.end();process.exit(0)});s.on("error",()=>process.exit(1));setTimeout(()=>process.exit(1),250)' ; then exit 0; fi
  if ! kill -0 "$pid" 2>/dev/null; then cat "$log" >&2; exit 1; fi
  sleep .05
done
echo 'node-opcua did not listen on 127.0.0.1:4841' >&2
cat "$log" >&2
exit 1

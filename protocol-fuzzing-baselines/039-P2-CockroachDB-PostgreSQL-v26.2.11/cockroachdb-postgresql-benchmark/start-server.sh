#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(cd "$(dirname "$0")" && pwd)
IMAGE='cockroachdb/cockroach:v26.2.11@sha256:811e5001de2f003ca4539b03853d98e1fd79f70bf929393b17a645673f8d5f47'
docker rm -f cockroachdb-pg-2611 >/dev/null 2>&1 || true
HOST_FLAGS=$(awk '/^flags[[:space:]]*:/ {print; exit}' /proc/cpuinfo 2>/dev/null || true)
QEMU_MODE=0
if [[ $(uname -m) == x86_64 && "$HOST_FLAGS" == *avx2* && "$HOST_FLAGS" == *bmi2* && "$HOST_FLAGS" == *fma* ]]; then
  docker run -d --network host --restart no --name cockroachdb-pg-2611 "$IMAGE" \
    start-single-node --insecure --listen-addr=localhost:26257 --http-addr=localhost:8080 \
    --store=/cockroach/cockroach-data >/dev/null
elif command -v qemu-x86_64 >/dev/null 2>&1; then
  QEMU_MODE=1
  docker run -d --network host --restart no --name cockroachdb-pg-2611 \
    -v "$(command -v qemu-x86_64):/tmp/qemu-x86_64:ro" \
    --entrypoint /tmp/qemu-x86_64 "$IMAGE" \
    -cpu max -L / /cockroach/cockroach start-single-node --insecure \
    --listen-addr=localhost:26257 --http-addr=localhost:8080 \
    --store=/cockroach/cockroach-data >/dev/null
else
  echo 'CockroachDB v26.2.11 requires x86-64-v3; host lacks required CPU features and qemu-x86_64 is unavailable.' >&2
  exit 2
fi
for _ in $(seq 1 120); do
  if "$ROOT/build/pgwire-ready-check" --once; then
    if [[ $QEMU_MODE == 1 ]]; then
      docker exec cockroachdb-pg-2611 /tmp/qemu-x86_64 -cpu max -L / /cockroach/cockroach version | tee "$ROOT/build/target-version-runtime.txt"
    else
      docker exec cockroachdb-pg-2611 /cockroach/cockroach version | tee "$ROOT/build/target-version-runtime.txt"
    fi
    echo 'CockroachDB is responding to PostgreSQL protocol StartupMessage.'
    exit 0
  fi
  sleep .25
done
docker logs --tail 100 cockroachdb-pg-2611 >&2 || true
exit 1

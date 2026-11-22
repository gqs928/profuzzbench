#!/usr/bin/env bash
set -euo pipefail
DATA_DIR=${KEYDB_DATA_DIR:-/tmp/keydb-data}
mkdir -p "${DATA_DIR}"
exec /opt/keydb/keydb-server --bind 127.0.0.1 --protected-mode yes --port 6379 --daemonize no --loglevel warning --server-threads 2 --save "" --appendonly no --dir "${DATA_DIR}"

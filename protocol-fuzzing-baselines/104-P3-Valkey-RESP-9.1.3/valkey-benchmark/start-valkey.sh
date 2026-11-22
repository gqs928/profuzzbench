#!/usr/bin/env bash
set -euo pipefail
DATA_DIR=${VALKEY_DATA_DIR:-/tmp/valkey-data}
mkdir -p "${DATA_DIR}"
exec /opt/valkey/valkey-server --bind 127.0.0.1 --protected-mode yes --port 6379 --daemonize no --loglevel warning --save "" --appendonly no --dir "${DATA_DIR}"

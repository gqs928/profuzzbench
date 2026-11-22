#!/usr/bin/env bash
set -euo pipefail
DATA_DIR=${GARNET_DATA_DIR:-/tmp/garnet-data}
mkdir -p "${DATA_DIR}"
exec dotnet /opt/garnet/publish/GarnetServer.dll --bind 127.0.0.1 --port 6379 -m 256m -i 64m --checkpointdir "${DATA_DIR}"

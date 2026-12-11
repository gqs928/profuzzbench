#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
export RUN_DIR="${RUN_DIR:-$ROOT/run}"
bash "$ROOT/stop-gobgpd.sh"
bash "$ROOT/start-gobgpd.sh"

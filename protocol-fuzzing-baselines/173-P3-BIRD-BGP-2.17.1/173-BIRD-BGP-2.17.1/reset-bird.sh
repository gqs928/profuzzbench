#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
export RUN_DIR="${RUN_DIR:-$ROOT/run}"
bash "$ROOT/stop-bird.sh"
bash "$ROOT/start-bird.sh"

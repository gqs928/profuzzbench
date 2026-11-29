#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
export RUN_DIR=${RUN_DIR:-"$ROOT/results/current"}
bash "$ROOT/stop-bird.sh"
bash "$ROOT/start-bird.sh"

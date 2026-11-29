#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROUNDS=${1:-100}
trap 'bash "$ROOT/stop-bgpd.sh"' EXIT
for ((i = 0; i < ROUNDS; i++)); do
  bash "$ROOT/start-bgpd.sh" >/dev/null
  python3 "$ROOT/protocol-smoke.py" 1
  bash "$ROOT/stop-bgpd.sh"
done

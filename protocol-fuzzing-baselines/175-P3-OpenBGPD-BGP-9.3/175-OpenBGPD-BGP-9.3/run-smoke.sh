#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROUNDS=${1:-100}
exec "$ROOT/run-in-netns.sh" /usr/bin/env bash "$ROOT/run-smoke-inner.sh" "$ROUNDS"
trap 'bash "$ROOT/stop-bgpd.sh"' EXIT
for ((i = 0; i < ROUNDS; i++)); do
  bash "$ROOT/start-bgpd.sh"
  python3 "$ROOT/protocol-smoke.py" 1
  bash "$ROOT/stop-bgpd.sh"
done

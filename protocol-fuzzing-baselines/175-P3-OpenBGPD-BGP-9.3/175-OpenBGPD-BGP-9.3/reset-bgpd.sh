#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
bash "$ROOT/stop-bgpd.sh"
bash "$ROOT/start-bgpd.sh"

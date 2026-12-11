#!/usr/bin/env bash
set -euo pipefail
if ! command -v systemd-run >/dev/null 2>&1; then
  echo "systemd-run is required; refusing to run this baseline without resource limits." >&2
  exit 125
fi
exec systemd-run --user --scope --quiet --nice=19 \
  --property=CPUQuota=60% \
  --property=MemoryHigh=1280M \
  --property=MemoryMax=1600M \
  -- "$@"

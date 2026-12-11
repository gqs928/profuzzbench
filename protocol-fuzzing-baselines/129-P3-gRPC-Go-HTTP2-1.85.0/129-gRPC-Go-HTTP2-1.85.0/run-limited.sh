#!/usr/bin/env bash
set -Eeuo pipefail
if [[ $# -lt 1 ]]; then echo "usage: $0 COMMAND [ARG...]" >&2; exit 2; fi
exec timeout --signal=INT --kill-after=10s 4h "$@"

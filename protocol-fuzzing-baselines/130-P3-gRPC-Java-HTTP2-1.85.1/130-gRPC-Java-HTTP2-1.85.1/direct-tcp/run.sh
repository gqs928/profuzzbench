#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
if [[ $# -ne 3 ]]; then echo 'usage: run.sh OUTDIR DURATION_SECONDS SEED' >&2; exit 2; fi
exec "$ROOT/run-limited.sh" "$ROOT/run-formal.sh" "$1" "$2" "$3"

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec unshare --user --map-root-user --mount --net "$ROOT/namespace-entry.sh" "$@"

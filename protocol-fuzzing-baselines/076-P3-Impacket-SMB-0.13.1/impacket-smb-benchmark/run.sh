#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_ROOT=${IMPACKET_SMB_BUILD_ROOT:-$ROOT/build-direct-smb}
if [[ ! -x "$BUILD_ROOT/venv/bin/python" || ! -d "$BUILD_ROOT/source/impacket-0.13.1" ]]; then
  "$ROOT/build-direct-smb.sh"
fi
exec "$ROOT/run-direct.sh" "$@"

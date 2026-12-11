#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_ROOT=${PJSIP_BUILD_ROOT:-$ROOT/build-direct-sip}
if [[ ! -x "$BUILD_ROOT/pjproject-2.17/tests/fuzz/fuzz-sip-network" ]]; then
  "$ROOT/build-direct-sip.sh"
fi
exec "$ROOT/run-direct.sh" "$@"

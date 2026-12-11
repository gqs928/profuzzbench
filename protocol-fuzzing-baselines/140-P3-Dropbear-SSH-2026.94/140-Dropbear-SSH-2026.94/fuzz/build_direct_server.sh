#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -ne 1 ]]; then
  echo "usage: $0 EMPTY_BUILD_DIRECTORY" >&2
  exit 2
fi

BUILD_ROOT=$1
mkdir -p "$BUILD_ROOT"
[[ -z $(find "$BUILD_ROOT" -mindepth 1 -maxdepth 1 -print -quit) ]] || {
  echo "build directory must be empty: $BUILD_ROOT" >&2
  exit 2
}

tar -xf "$ROOT/upstream/dropbear-2026.94.tar.bz2" -C "$BUILD_ROOT"
SOURCE="$BUILD_ROOT/dropbear-2026.94"
printf '%s\n' '#define DROPBEAR_SVR_PASSWORD_AUTH 0' > "$SOURCE/localoptions.h"
(
  cd "$SOURCE"
  ./configure --disable-zlib
  make -j2 dropbear dropbearkey
)

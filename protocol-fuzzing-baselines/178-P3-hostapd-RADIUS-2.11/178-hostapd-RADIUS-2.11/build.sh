#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
WORK="$ROOT/build/source"
mkdir -p "$WORK" "$ROOT/build/bin"
if [[ ! -f "$WORK/src/radius/radius.c" ]]; then
  tar -xJf "$ROOT/source/wpa_2.11.orig.tar.xz" -C "$WORK" --strip-components=1
fi
clang -O1 -g -fsanitize=fuzzer,address -fno-omit-frame-pointer \
  -DCONFIG_DRIVER_NONE -DCONFIG_NO_STDOUT_DEBUG \
  -I"$WORK/src" -I"$WORK/src/utils" -I"$WORK/src/radius" \
  "$ROOT/harness/hostapd_radius_response_fuzzer.c" \
  "$WORK/src/radius/radius.c" "$WORK/src/utils/wpabuf.c" \
  "$WORK/src/utils/common.c" "$WORK/src/utils/wpa_debug.c" \
  "$WORK/src/utils/os_unix.c" "$WORK/src/crypto/md5-internal.c" \
  "$WORK/src/crypto/md5.c" -o "$ROOT/build/bin/hostapd-radius-fuzzer"
"$ROOT/build/bin/hostapd-radius-fuzzer" -help=1 >/dev/null 2>&1 || true

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DEPS="$ROOT/tools/build-deps/root"
TOOLS="$ROOT/tools/build-tools"
mkdir -p "$DEPS"
for package in nettle-dev.deb libpkgconf7.deb pkgconf.deb pkgconf-bin.deb; do
  dpkg-deb -x "$ROOT/tools/build-deps/$package" "$DEPS"
done
export PATH="$TOOLS/bin:$PATH"
export PYTHONPATH="$TOOLS"
export PKG_CONFIG="$DEPS/usr/bin/pkgconf"
export PKG_CONFIG_PATH="$DEPS/usr/lib/x86_64-linux-gnu/pkgconfig"
export C_INCLUDE_PATH="$DEPS/usr/include"
export LIBRARY_PATH="$DEPS/usr/lib/x86_64-linux-gnu"
export LD_LIBRARY_PATH="$DEPS/usr/lib/x86_64-linux-gnu"
CC=clang \
  "$TOOLS/bin/meson" setup --wipe "$ROOT/build/meson" "$ROOT/build/radcli-2.0.2" \
  -Ddocs=disabled -Dtls=disabled -Dprefix=/usr -Db_lundef=false \
  -Dc_args='-fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer' \
  -Dc_link_args='-fsanitize=fuzzer-no-link,address'
"$TOOLS/bin/ninja" -C "$ROOT/build/meson"
clang -O1 -g -fsanitize=fuzzer,address -fno-omit-frame-pointer \
  -I"$ROOT/build/radcli-2.0.2/include" \
  "$ROOT/harness/radcli_client_fuzzer.c" \
  "$ROOT/build/meson/lib/libradcli.a" \
  -lnettle -lpthread -o "$ROOT/build/radcli-client-fuzzer"

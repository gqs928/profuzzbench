#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -ne 1 ]]; then echo "usage: $0 EMPTY_ASCII_BUILD_DIRECTORY" >&2; exit 2; fi
BUILD_ROOT=$1
mkdir -p "$BUILD_ROOT"
[[ -z $(find "$BUILD_ROOT" -mindepth 1 -maxdepth 1 -print -quit) ]] || { echo "build directory must be empty: $BUILD_ROOT" >&2; exit 2; }
unzip -q "$ROOT/upstream/wolfssl-5.9.4.zip" -d "$BUILD_ROOT"
SOURCE="$BUILD_ROOT/wolfssl-5.9.4"
LOG_DIR=${WOLFSSL_BUILD_LOG_DIR:-"$ROOT/results"}
mkdir -p "$LOG_DIR"
(
  cd "$SOURCE"
  ./configure --disable-shared --enable-tls13 > "$LOG_DIR/direct-server-configure.log" 2>&1
  make -j2 > "$LOG_DIR/direct-server-build.log" 2>&1
)
cc -O2 -I"$SOURCE" -I"$SOURCE/wolfssl" "$ROOT/fuzz/direct_tls_server.c" \
  "$SOURCE/src/.libs/libwolfssl.a" -lm -lpthread -o "$BUILD_ROOT/direct_tls_server" \
  > "$LOG_DIR/direct-server-link.log" 2>&1
openssl req -x509 -newkey rsa:2048 -nodes -keyout "$BUILD_ROOT/server.key" \
  -out "$BUILD_ROOT/server.crt" -subj /CN=localhost -days 1 \
  > "$LOG_DIR/direct-server-cert.log" 2>&1
printf 'server=%s\ncertificate=%s\nprivate_key=%s\n' \
  "$BUILD_ROOT/direct_tls_server" "$BUILD_ROOT/server.crt" "$BUILD_ROOT/server.key"

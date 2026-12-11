#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -ne 1 ]]; then
  echo "usage: $0 EMPTY_ASCII_BUILD_DIRECTORY" >&2
  exit 2
fi
BUILD_ROOT=$1
mkdir -p "$BUILD_ROOT"
[[ -z $(find "$BUILD_ROOT" -mindepth 1 -maxdepth 1 -print -quit) ]] || {
  echo "build directory must be empty: $BUILD_ROOT" >&2
  exit 2
}

tar -xf "$ROOT/upstream/libressl-4.4.1.tar.gz" -C "$BUILD_ROOT"
SOURCE="$BUILD_ROOT/libressl-4.4.1"
(
  cd "$SOURCE"
  ./configure --disable-asm --disable-tests > "$ROOT/results/direct-server-configure.log" 2>&1
  make -j2 > "$ROOT/results/direct-server-build.log" 2>&1
)
cc -O2 -I"$SOURCE/include" "$ROOT/fuzz/direct_tls_server.c" \
  "$SOURCE/ssl/.libs/libssl.a" "$SOURCE/crypto/.libs/libcrypto.a" \
  -ldl -pthread -lz -o "$BUILD_ROOT/direct_tls_server" \
  > "$ROOT/results/direct-server-link.log" 2>&1
"$SOURCE/apps/openssl/openssl" req -config "$SOURCE/openssl.cnf" \
  -x509 -newkey rsa:2048 -nodes -keyout "$BUILD_ROOT/server.key" \
  -out "$BUILD_ROOT/server.crt" -subj /CN=localhost -days 1 \
  > "$ROOT/results/direct-server-cert.log" 2>&1
printf 'server=%s\ncertificate=%s\nprivate_key=%s\n' \
  "$BUILD_ROOT/direct_tls_server" "$BUILD_ROOT/server.crt" "$BUILD_ROOT/server.key"

#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -ne 1 ]]; then echo "usage: $0 EMPTY_ASCII_BUILD_DIRECTORY" >&2; exit 2; fi
BUILD_ROOT=$1; mkdir -p "$BUILD_ROOT"
[[ -z $(find "$BUILD_ROOT" -mindepth 1 -maxdepth 1 -print -quit) ]] || { echo "build directory must be empty: $BUILD_ROOT" >&2; exit 2; }
unpack=$BUILD_ROOT/source; mkdir -p "$unpack"
tar -xJf "$ROOT/upstream/gnutls-3.8.13.tar.xz" -C "$unpack" --strip-components=1
tar -xzf "$ROOT/upstream/nettle-3.10.2.tar.gz" -C "$unpack"
NETTLE="$unpack/nettle-3.10.2"; PREFIX="$BUILD_ROOT/prefix"
(
  cd "$NETTLE"
  ./configure --prefix="$PREFIX" --libdir="$PREFIX/lib" --disable-openssl --disable-assembler --disable-fat > "$ROOT/results/direct-server-nettle-configure.log" 2>&1
  make -j2 libnettle.a libhogweed.a > "$ROOT/results/direct-server-nettle-build.log" 2>&1
  make install-here install-shared-nettle install-shared-hogweed >> "$ROOT/results/direct-server-nettle-build.log" 2>&1
)
GNUTLS="$unpack"
(
  cd "$GNUTLS"
  PKG_CONFIG_PATH="$PREFIX/lib/pkgconfig" CPPFLAGS="-I$PREFIX/include" LDFLAGS="-L$PREFIX/lib" \
    ./configure --disable-doc --disable-guile --disable-tests --without-p11-kit --without-idn \
      --with-included-libtasn1 --with-included-unistring --disable-hardware-acceleration \
      --without-brotli --without-zstd --with-zlib=no --enable-static --disable-shared \
      --enable-fuzzer-target > "$ROOT/results/direct-server-gnutls-configure.log" 2>&1
  make -C gl -j2 > "$ROOT/results/direct-server-gnutls-build.log" 2>&1
  make -C lib -j2 >> "$ROOT/results/direct-server-gnutls-build.log" 2>&1
)
cc -O2 -I"$GNUTLS" -I"$GNUTLS/lib/includes" -I"$GNUTLS/lib" \
  "$ROOT/fuzz/direct_tls_server.c" "$GNUTLS/gl/.libs/libgnu.a" "$GNUTLS/lib/.libs/libgnutls.a" \
  -L"$PREFIX/lib" -Wl,--start-group "$PREFIX/lib/libhogweed.a" "$PREFIX/lib/libnettle.a" \
  -Wl,--end-group -lgmp -ldl -pthread -Wl,-z,muldefs -o "$BUILD_ROOT/direct_tls_server" \
  > "$ROOT/results/direct-server-link.log" 2>&1
openssl req -x509 -newkey rsa:2048 -nodes -keyout "$BUILD_ROOT/server.key" \
  -out "$BUILD_ROOT/server.crt" -subj /CN=localhost -days 1 > "$ROOT/results/direct-server-cert.log" 2>&1
printf 'server=%s\ncertificate=%s\nprivate_key=%s\n' "$BUILD_ROOT/direct_tls_server" "$BUILD_ROOT/server.crt" "$BUILD_ROOT/server.key"

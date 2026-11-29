#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source"
OUT="$ROOT/fuzz/ssh2_client_fuzzer"
DEPSRC="$ROOT/deps/source/libressl"
DEPPREFIX="$ROOT/deps/libressl"
FUZZ_CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined'
tar -xzf "$ROOT/upstream/libressl-4.4.1.tar.gz" -C "$DEPSRC" --strip-components=1
(
  cd "$DEPSRC"
  CC=clang-21 CFLAGS='-O2 -g' \
  ./configure --prefix="$DEPPREFIX" --disable-asm --disable-tests --disable-shared
  make -C crypto -j2
  make -C ssl -j2
)
mkdir -p "$DEPPREFIX/include" "$DEPPREFIX/lib"
cp -a "$DEPSRC/include/openssl" "$DEPPREFIX/include/"
cp "$DEPSRC/crypto/.libs/libcrypto.a" "$DEPPREFIX/lib/"
cp "$DEPSRC/ssl/.libs/libssl.a" "$DEPPREFIX/lib/"

(
  cd "$SRC"
  CC=clang-21 CXX=clang++-21 \
  CFLAGS="$FUZZ_CFLAGS" CXXFLAGS="$FUZZ_CFLAGS" \
  CPPFLAGS="-I$DEPPREFIX/include" LDFLAGS="-L$DEPPREFIX/lib -fsanitize=address,undefined" \
  LIB_FUZZING_ENGINE='-fsanitize=fuzzer' \
  ./configure --disable-shared --enable-static --with-crypto=openssl \
    --with-libssl-prefix="$DEPPREFIX" --without-libz \
    --enable-ossfuzzers --disable-examples-build --enable-debug
  make -C src -j2
  make -C tests/ossfuzz -j2 ssh2_client_fuzzer
)
cp "$SRC/tests/ossfuzz/ssh2_client_fuzzer" "$OUT"

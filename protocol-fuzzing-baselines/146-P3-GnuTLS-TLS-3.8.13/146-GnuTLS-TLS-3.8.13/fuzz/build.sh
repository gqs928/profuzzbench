#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source/gnutls"
OUT="$ROOT/fuzz/gnutls_handshake_server_fuzzer"
SYSROOT="$ROOT/deps/sysroot"
PREFIX="$ROOT/deps/opt"
mkdir -p "$SYSROOT" "$PREFIX"
export PATH="$ROOT/fuzz:$PATH"

rm -rf "$ROOT/source/nettle"
mkdir -p "$ROOT/source/nettle"
tar -xzf "$ROOT/upstream/nettle-3.10.2.tar.gz" -C "$ROOT/source/nettle" --strip-components=1
(
	cd "$ROOT/source/nettle"
	PKG_CONFIG=true CC=clang-21 CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined' \
	./configure --prefix="$PREFIX" --libdir="$PREFIX/lib" --disable-openssl \
		--disable-assembler --disable-fat
	make -j2 libnettle.a libhogweed.a
	make install-here install-shared-nettle install-shared-hogweed
)

(
	cd "$SRC"
	CPPFLAGS="-I$PREFIX/include" \
	LDFLAGS="-L$PREFIX/lib" \
	PKG_CONFIG_PATH="$PREFIX/lib/pkgconfig" \
	LD_LIBRARY_PATH="$PREFIX/lib" \
	CC=clang-21 CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined' \
	./configure --disable-doc --disable-guile --disable-tests --without-p11-kit --without-idn \
		--with-included-libtasn1 --with-included-unistring --disable-hardware-acceleration \
		--without-brotli --without-zstd --with-zlib=no --enable-static --disable-shared \
		--enable-fuzzer-target
	make -C gl -j2
	make -C lib -j2
)

clang-21 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
	-I"$SRC" -I"$SRC/lib/includes" -I"$SRC/lib" -I"$SRC/fuzz" \
	"$SRC/fuzz/gnutls_handshake_server_fuzzer.c" \
	"$SRC/gl/.libs/libgnu.a" \
	"$SRC/lib/.libs/libgnutls.a" \
	-L"$PREFIX/lib" \
	-Wl,--start-group "$PREFIX/lib/libhogweed.a" "$PREFIX/lib/libnettle.a" -Wl,--end-group \
	-lgmp -ldl -pthread -Wl,-z,muldefs -o "$OUT"

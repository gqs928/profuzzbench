#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source/wolfssl"
OUT="$ROOT/fuzz/tls_server_fuzzer"
CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined'

(
	cd "$SRC"
	CC=clang-21 CFLAGS="$CFLAGS" ./configure --disable-shared --enable-tls13
	make -j2
)

clang-21 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
	-DUSE_CERT_BUFFERS_2048 \
	-I"$SRC" -I"$SRC/wolfssl" "$ROOT/fuzz/tls_server_fuzzer.c" \
	"$SRC/src/.libs/libwolfssl.a" -lm -lpthread -o "$OUT"

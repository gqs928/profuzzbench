#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source"
OUT="$ROOT/fuzz/tls_server_fuzzer"
CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined'
LDFLAGS='-fsanitize=fuzzer-no-link,address,undefined'

(
	cd "$SRC"
	CC=clang-21 CFLAGS="$CFLAGS" LDFLAGS="$LDFLAGS" \
		./configure --disable-asm --disable-tests
	make -C crypto -j2
	make -C ssl -j2
)

clang-21 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
	-I"$SRC/include" "$ROOT/fuzz/tls_server_fuzzer.c" \
	"$SRC/ssl/.libs/libssl.a" "$SRC/crypto/.libs/libcrypto.a" \
	-ldl -pthread -o "$OUT"

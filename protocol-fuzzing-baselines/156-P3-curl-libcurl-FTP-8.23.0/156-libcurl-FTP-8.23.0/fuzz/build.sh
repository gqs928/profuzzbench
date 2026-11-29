#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/source"
OUT="$ROOT/fuzz/curl_client_fuzzer"
NAME="$(basename "$ROOT")"
case "$NAME" in
  *-FTP-*) PROTO=FTP ;;
  *-HTTP-*) PROTO=HTTP ;;
  *-SMTP-*) PROTO=SMTP ;;
  *) echo "unknown curl profile: $NAME" >&2; exit 2 ;;
esac

FUZZ_CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined'
(
  cd "$SRC"
  CC=clang-21 CFLAGS="$FUZZ_CFLAGS" \
  ./configure --disable-shared --enable-static --without-ssl --without-zlib \
    --without-brotli --without-zstd --without-nghttp2 --without-libidn2 \
    --without-libpsl --without-libssh2 --disable-dict --disable-file \
    --disable-gopher --disable-imap --disable-ldap --disable-ldaps \
    --disable-mqtt --disable-pop3 --disable-rtsp --disable-smb \
    --disable-telnet --disable-tftp --disable-ws
  make -C lib -j2
)

clang-21 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
  -DCURL_FUZZ_$PROTO -I"$SRC/include" -I"$SRC/lib" \
  "$ROOT/fuzz/curl_client_fuzzer.c" "$SRC/lib/.libs/libcurl.a" \
  -pthread -ldl -o "$OUT"

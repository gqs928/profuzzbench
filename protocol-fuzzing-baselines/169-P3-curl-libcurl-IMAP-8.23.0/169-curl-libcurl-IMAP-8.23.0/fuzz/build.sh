#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
SRC="$ROOT/source"
OUT="$ROOT/fuzz/curl_client_fuzzer"
NAME=$(basename "$ROOT")
case "$NAME" in
  *-POP3-*) PROTO=POP3; EXTRA='--enable-pop3' ;;
  *-IMAP-*) PROTO=IMAP; EXTRA='--enable-imap' ;;
  *-LDAP-*) PROTO=LDAP; EXTRA='--enable-ldap --with-ldap=/usr' ;;
  *) echo "unknown curl profile: $NAME" >&2; exit 2 ;;
esac

cd "$SRC"
if [ "$PROTO" = LDAP ]; then
  export CPPFLAGS="-I$ROOT/work/sysroot/usr/include"
  export LDFLAGS="-L$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu"
fi
CC=clang-21 CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined' \
  ./configure --disable-shared --enable-static --without-ssl --without-zlib \
  --without-brotli --without-zstd --without-nghttp2 --without-libidn2 \
  --without-libpsl --without-libssh2 --disable-dict --disable-file \
  --disable-ftp --disable-gopher --disable-ldaps \
  --disable-imap --disable-ldap --disable-pop3 --disable-mqtt --disable-rtsp \
  --disable-smb --disable-smtp --disable-telnet --disable-tftp --disable-ws $EXTRA
make -C lib -j2
clang-21 -O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer,address,undefined \
  -DCURL_FUZZ_$PROTO -I"$SRC/include" -I"$SRC/lib" \
  "$ROOT/fuzz/curl_client_fuzzer.c" "$SRC/lib/.libs/libcurl.a" \
  -pthread -ldl $([ "$PROTO" = LDAP ] && printf '%s' '-L'"$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu"' -lldap -llber') -o "$OUT"

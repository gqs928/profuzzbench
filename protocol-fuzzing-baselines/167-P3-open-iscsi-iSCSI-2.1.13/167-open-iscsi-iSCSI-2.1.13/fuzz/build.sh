#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
SRC=$ROOT/source/open-iscsi
OUT=$ROOT/fuzz
CC=${CC:-clang}
COMMON="-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined,fuzzer-no-link -ffunction-sections -fdata-sections -D_GNU_SOURCE -DNO_SYSTEMD -I$SRC/include -I$SRC/usr -I$SRC/libopeniscsiusr -I$SRC/sysdeps"

mkdir -p "$OUT/build"
"$CC" $COMMON -c "$SRC/usr/io.c" -o "$OUT/build/io.o"
"$CC" $COMMON -c "$OUT/link_stubs.c" -o "$OUT/build/stubs.o"
"$CC" $COMMON -c "$OUT/login_rsp_fuzzer.c" -o "$OUT/build/harness.o"
"$CC" -fsanitize=address,undefined,fuzzer -Wl,--gc-sections \
	"$OUT/build/harness.o" "$OUT/build/io.o" \
	"$OUT/build/stubs.o" \
	-o "$OUT/open_iscsi_login_fuzzer"

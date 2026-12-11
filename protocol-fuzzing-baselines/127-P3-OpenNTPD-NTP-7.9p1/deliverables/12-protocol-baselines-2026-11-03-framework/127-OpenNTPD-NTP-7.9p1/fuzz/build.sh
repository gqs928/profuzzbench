#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "$0")/.." && pwd)"
SRC="$ROOT/source/openntpd-7.9p1"
BIN="$ROOT/results/bin"
mkdir -p "$BIN"

COMMON=(
  -I"$SRC/src" -I"$SRC/include"
  -D_GNU_SOURCE -DHAVE_CLOSEFROM -DHAVE_SETGROUPS -DHAVE_GETENTROPY
  -DLOCALSTATEDIR='"/var/empty"' -DRUNSTATEDIR='"/var/run"'
  -std=gnu99 -O1 -g -fno-omit-frame-pointer
  -fprofile-instr-generate -fcoverage-mapping
  -fsanitize=address,undefined -ffunction-sections -fdata-sections
  -Wl,--gc-sections
)

"${CLANG:-clang}" "${COMMON[@]}" -fsanitize=fuzzer \
  "$SRC/src/ntp_msg.c" "$ROOT/fuzz/ntp_msg_fuzzer.c" \
  -o "$BIN/openntpd-ntp-getmsg-fuzzer"
"${CLANG:-clang}" "${COMMON[@]}" -DOPENNTPD_REPLAY \
  "$SRC/src/ntp_msg.c" "$ROOT/fuzz/ntp_msg_fuzzer.c" \
  -o "$BIN/openntpd-ntp-getmsg-replay"
"${CLANG:-clang}" "${COMMON[@]}" -fsanitize=fuzzer \
  "$SRC/src/ntp_msg.c" "$ROOT/fuzz/ntp_msg_udp_harness.c" \
  "$ROOT/fuzz/ntp_msg_udp_fuzzer.c" \
  -o "$BIN/openntpd-ntp-getmsg-udp-fuzzer"
"${CLANG:-clang}" "${COMMON[@]}" \
  "$SRC/src/ntp_msg.c" "$ROOT/fuzz/ntp_msg_udp_harness.c" \
  "$ROOT/fuzz/ntp_msg_udp_replay.c" \
  -o "$BIN/openntpd-ntp-getmsg-udp-replay"
printf 'Built OpenNTPD ntp_getmsg fuzz and replay binaries in %s\n' "$BIN"

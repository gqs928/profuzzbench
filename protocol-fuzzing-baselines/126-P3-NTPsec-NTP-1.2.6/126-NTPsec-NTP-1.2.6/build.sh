#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
SOURCE="$ROOT/source/ntpsec-1.2.6"
if [[ ! -f "$SOURCE/ntpd/ntp_proto.c" ]]; then
    tar -xzf "$ROOT/source/ntpsec-1.2.6.tar.gz" -C "$ROOT/source"
fi
if ! grep -q 'NTPSEC_FUZZ_PARSE_PACKET_ONLY' "$SOURCE/ntpd/ntp_proto.c"; then
    patch -d "$SOURCE" -p1 < "$ROOT/patches/ntpsec-parse-only-guards.patch"
fi
(cd "$SOURCE" && ./waf configure --disable-doc --disable-manpage --disable-nts --enable-pylib=none)
mkdir -p "$ROOT/build"
CC=${CC:-clang}
COMMON=(-I"$SOURCE" -I"$SOURCE/include" -I"$SOURCE/ntpd" -I"$SOURCE/build" -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined)
"$CC" "${COMMON[@]}" -fsanitize=fuzzer \
    "$ROOT/fuzz/ntpsec_udp_harness.c" "$ROOT/fuzz/ntpsec_udp_fuzzer.c" \
    -o "$ROOT/build/ntpsec_udp_fuzz"
"$CC" "${COMMON[@]}" \
    "$ROOT/fuzz/ntpsec_udp_harness.c" "$ROOT/fuzz/ntpsec_udp_replay.c" \
    -o "$ROOT/build/ntpsec_udp_replay"
"$CC" --version > "$ROOT/build/clang-version.txt"
sha256sum "$ROOT/source/ntpsec-1.2.6.tar.gz" > "$ROOT/build/source-sha256.txt"
printf 'built_fuzzer=%s\nbuilt_replay=%s\n' "$ROOT/build/ntpsec_udp_fuzz" "$ROOT/build/ntpsec_udp_replay"

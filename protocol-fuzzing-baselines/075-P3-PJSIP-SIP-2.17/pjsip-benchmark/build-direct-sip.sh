#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_ROOT=${PJSIP_BUILD_ROOT:-$ROOT/build-direct-sip}
PJ_DIR=$BUILD_ROOT/pjproject-2.17
ARCHIVE=$ROOT/source/pjproject-2.17.tar.bz2
EXPECTED=04b2eb1f0f01aa0ad1945b167171843448a51aa6b7c3e806496d434f13a112b7

mkdir -p "$BUILD_ROOT"
echo "$EXPECTED  $ARCHIVE" | sha256sum -c -
if [[ ! -d "$PJ_DIR" ]]; then
  tar -xjf "$ARCHIVE" -C "$BUILD_ROOT"
fi
cp "$ROOT/network_fuzz_sip.c" "$PJ_DIR/tests/fuzz/"
cp "$ROOT/Makefile.network" "$PJ_DIR/tests/fuzz/"

cd "$PJ_DIR"
export CC=${CC:-clang} CXX=${CXX:-clang++}
export CFLAGS="${CFLAGS:--O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address}"
export CXXFLAGS="${CXXFLAGS:--O1 -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address}"
export LDFLAGS="${LDFLAGS:--fsanitize=address}"
if [[ ! -f build.mak ]]; then
  ./configure --disable-sound --disable-video
fi
make dep -j2
make -j2
make -C tests/fuzz -f Makefile.network CC="$CC" CXX="$CXX" fuzz-sip-network
if [[ ! -d "$BUILD_ROOT/seeds" || -z "$(find "$BUILD_ROOT/seeds" -type f -print -quit)" ]]; then
  mkdir -p "$BUILD_ROOT/seeds"
  unzip -q -j tests/fuzz/seed/fuzz-sip_seed_corpus.zip '*.sip' -d "$BUILD_ROOT/seeds"
fi
cp "$ROOT/direct-driver-smoke.sip" "$BUILD_ROOT/seeds/"
(
  cd "$ROOT"
  find . -type f ! -path './results/*' ! -path './build-direct-sip/*' \
    ! -path './build-logs/*' -print0 | sort -z | xargs -0 sha256sum \
    > build-logs/direct-sip-build-inputs.sha256
)
printf 'binary=%s\nsource=%s\n' "$PJ_DIR/tests/fuzz/fuzz-sip-network" "$EXPECTED"

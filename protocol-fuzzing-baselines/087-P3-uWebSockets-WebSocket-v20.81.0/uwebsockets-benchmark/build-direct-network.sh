#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
BUILD="$ROOT/network-build"
check() { [[ "$(sha256sum "$1" | awk '{print $1}')" == "$2" ]] || { echo "SHA-256 mismatch: $1" >&2; exit 1; }; }
check source/uWebSockets-v20.81.0.tar.gz 1f33f5d633a912e8c819925ca949d78723c65c66bd82a1214a273bc721a2d7ba
check source/uSockets-86097c490263ab662d62e8e7b541390bdec7d149.tar.gz 0d341b94157720d9081d47348a8cba87ae350b6607c2f7d2ccf102353cbda553
mkdir -p "$BUILD/source" "$BUILD/bin"
if [[ ! -f "$BUILD/source/src/App.h" ]]; then
  tar -xzf source/uWebSockets-v20.81.0.tar.gz -C "$BUILD/source" --strip-components=1
  mkdir -p "$BUILD/source/uSockets"
  tar -xzf source/uSockets-86097c490263ab662d62e8e7b541390bdec7d149.tar.gz \
    -C "$BUILD/source/uSockets" --strip-components=1
fi
make -C "$BUILD/source/uSockets" WITH_LTO=0 CC=clang-21 AR=ar \
  CFLAGS='-O1 -g -fsanitize=address -DLIBUS_NO_SSL' > "$BUILD/usockets-build.log" 2>&1
clang++-21 -std=c++20 -O1 -g -fno-omit-frame-pointer -fsanitize=address,fuzzer \
  -include cstdint -DLIBUS_NO_SSL -I"$BUILD/source/src" -I"$BUILD/source/uSockets/src" \
  network-harness/fuzz_websocket_network.cpp "$BUILD/source/uSockets/uSockets.a" \
  -pthread -lz -o "$BUILD/bin/fuzz_websocket_network" > "$BUILD/harness-build.log" 2>&1
printf 'uWebSockets=v20.81.0\nuSockets=86097c490263ab662d62e8e7b541390bdec7d149\n' > "$BUILD/build-lock.txt"
sha256sum network-harness/fuzz_websocket_network.cpp "$BUILD/bin/fuzz_websocket_network" \
  > "$BUILD/binaries.sha256"
echo 'uWebSockets loopback TCP server fuzzer built.'

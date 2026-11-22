#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
check() { [[ "$(sha256sum "$1" | awk '{print $1}')" == "$2" ]] || { echo "SHA-256 mismatch: $1" >&2; exit 1; }; }
check source/uWebSockets-v20.81.0.tar.gz 1f33f5d633a912e8c819925ca949d78723c65c66bd82a1214a273bc721a2d7ba
check source/uSockets-86097c490263ab662d62e8e7b541390bdec7d149.tar.gz 0d341b94157720d9081d47348a8cba87ae350b6607c2f7d2ccf102353cbda553
check seeds/upstream-regression-03de74339212500483cafd447bd8f4fa6d9212ed 70966c97f30c95675b2311d54899950e1825768448f6944046d3f04831d8f670
rm -rf build
mkdir -p build/source build/bin harness
tar -xzf source/uWebSockets-v20.81.0.tar.gz -C build/source --strip-components=1
mkdir -p build/source/uSockets
tar -xzf source/uSockets-86097c490263ab662d62e8e7b541390bdec7d149.tar.gz -C build/source/uSockets --strip-components=1
mkdir -p build/source/fuzzing/seed-corpus/WebSocket/regressions
cp seeds/upstream-regression-03de74339212500483cafd447bd8f4fa6d9212ed build/source/fuzzing/seed-corpus/WebSocket/regressions/03de74339212500483cafd447bd8f4fa6d9212ed
cp build/source/fuzzing/WebSocket.cpp harness/WebSocket.cpp
(
  cd build/source/fuzzing
  clang++ -std=c++17 -O1 -g -fno-omit-frame-pointer \
    -fsanitize=address,fuzzer -include cstdint -DLIBUS_NO_SSL -I../uSockets/src \
    WebSocket.cpp -o "$ROOT/build/bin/WebSocket" \
    > "$ROOT/build/fuzz-target-build.log" 2>&1
)
python3 prepare-seeds.py
mkdir -p build/smoke-corpus
cp -R seeds/. build/smoke-corpus/
build/bin/WebSocket -runs=1000 build/smoke-corpus > build/smoke.log 2>&1
grep -q 'Done 1000 runs' build/smoke.log
printf 'uWebSockets=v20.81.0\nuSockets=86097c490263ab662d62e8e7b541390bdec7d149\n' > build/build-lock.txt
sha256sum harness/WebSocket.cpp build/bin/WebSocket > build/binaries.sha256
echo 'uWebSockets WebSocket parser harness built and 1,000-input smoke PASS.'

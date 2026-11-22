#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
actual=$(sha256sum source/websocketpp-0.8.2.tar.gz | awk '{print $1}')
[[ "$actual" == 6ce889d85ecdc2d8fa07408d6787e7352510750daa66b5ad44aacb47bea76755 ]] || { echo 'WebSocket++ source SHA-256 mismatch' >&2; exit 1; }
rm -rf build
mkdir -p build/source build/bin
tar -xzf source/websocketpp-0.8.2.tar.gz -C build/source --strip-components=1
cp build/source/test/processors/hybi13.cpp harness/upstream-hybi13-test.cpp
clang++ -std=c++11 -O1 -g -fno-omit-frame-pointer -fsanitize=address,fuzzer \
  -Ibuild/source harness/fuzz_hybi13.cpp -o build/bin/fuzz_hybi13 \
  > build/fuzz-target-build.log 2>&1
python3 prepare-seeds.py
python3 prepare-seeds.py --verify
mkdir -p build/smoke-corpus
mkdir -p build/smoke-artifacts
while IFS= read -r seed; do cp "seeds/$seed" build/smoke-corpus/; done < <(python3 -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
build/bin/fuzz_hybi13 -runs=1000 -artifact_prefix=build/smoke-artifacts/ build/smoke-corpus > build/smoke.log 2>&1
grep -q 'Done 1000 runs' build/smoke.log
python3 prepare-seeds.py --verify
{
  printf 'WebSocket++=0.8.2\n'
  . /etc/os-release
  printf 'os=%s version=%s architecture=%s\n' "$NAME" "$VERSION_ID" "$(dpkg --print-architecture)"
  clang++ --version | head -n 1
  dpkg-query -W -f='${binary:Package}\t${Version}\n' build-essential clang libboost-dev libclang-rt-21-dev python3
} > build/build-lock.txt
sha256sum harness/fuzz_hybi13.cpp harness/upstream-hybi13-test.cpp build/bin/fuzz_hybi13 > build/binaries.sha256
echo 'WebSocket++ hybi13 harness built and 1,000-input smoke PASS.'

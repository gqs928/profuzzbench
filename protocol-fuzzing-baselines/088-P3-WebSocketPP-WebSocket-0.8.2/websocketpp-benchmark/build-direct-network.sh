#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
BOOST_INCLUDE_DIR=${BOOST_INCLUDE_DIR:-/usr/include}
expected=6ce889d85ecdc2d8fa07408d6787e7352510750daa66b5ad44aacb47bea76755
actual=$(sha256sum source/websocketpp-0.8.2.tar.gz | awk '{print $1}')
[[ "$actual" == "$expected" ]] || { echo 'WebSocket++ source SHA-256 mismatch' >&2; exit 1; }
source_dir="$ROOT/build/source"
if [[ ! -f "$source_dir/websocketpp/server.hpp" ]]; then
  mkdir -p "$source_dir"
  tar -xzf source/websocketpp-0.8.2.tar.gz -C "$source_dir" --strip-components=1
fi
mkdir -p build/direct-network
clang++ -std=c++11 -O1 -g -fno-omit-frame-pointer -fsanitize=address,fuzzer \
  -pthread -I"$BOOST_INCLUDE_DIR" -I"$source_dir" harness/fuzz_hybi13_network.cpp \
  -o build/direct-network/fuzz_hybi13_network \
  > build/direct-network/build.log 2>&1
echo 'Built WebSocket++ loopback TCP direct-drive fuzzer.'

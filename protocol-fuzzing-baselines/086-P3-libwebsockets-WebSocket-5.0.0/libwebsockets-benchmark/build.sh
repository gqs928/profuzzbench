#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"

verify() {
  local file="$1" expected="$2" actual
  actual=$(sha256sum "$file" | awk '{print $1}')
  [[ "$actual" == "$expected" ]] || { echo "SHA-256 mismatch: $file" >&2; exit 1; }
}
verify source/libwebsockets-v5.0.0.tar.gz f853c6582101cfcee3a5a9e28ae92ab19d9735c5f31f0bb2e9794b5106123962
verify source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz 251f24bf2dddb8118eab56ef2b90c92b06f67c096c62543659eaaf31a31d955d

rm -rf build
mkdir -p build/lws-src build/aflnet-src build/bin
tar -xzf source/libwebsockets-v5.0.0.tar.gz -C build/lws-src --strip-components=1
cmake -S build/lws-src -B build/lws-cmake \
  -DCMAKE_C_COMPILER=clang \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo \
  -DCMAKE_C_FLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=address' \
  -DCMAKE_EXE_LINKER_FLAGS='-fsanitize=address' \
  -DLWS_WITH_SSL=OFF -DLWS_WITH_STATIC=ON -DLWS_WITH_SHARED=OFF \
  -DLWS_WITH_HTTP2=OFF -DLWS_ROLE_H1=ON -DLWS_ROLE_WS=ON \
  -DLWS_WITHOUT_CLIENT=ON -DLWS_WITHOUT_TESTAPPS=OFF \
  -DLWS_WITHOUT_TEST_SERVER=OFF -DLWS_WITHOUT_EXTENSIONS=ON \
  -DLWS_WITH_PLUGINS=OFF -DLWS_WITH_PLUGINS_BUILTIN=OFF \
  > build/lws-configure.log 2>&1
cmake --build build/lws-cmake --target test-server -j"${JOBS:-2}" \
  > build/lws-build.log 2>&1
install -m 0755 build/lws-cmake/bin/libwebsockets-test-server build/bin/libwebsockets-test-server

tar -xzf source/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz -C build/aflnet-src
sed -i 's/\r$//' build/aflnet-src/Makefile build/aflnet-src/afl-fuzz.c build/aflnet-src/aflnet.c build/aflnet-src/aflnet.h
patch --batch -p1 -d build/aflnet-src < harness/aflnet-dumb-mode-network.patch
patch --batch -p1 -d build/aflnet-src < harness/aflnet-dumb-mode-state-feedback.patch
cp harness/graphviz_stub.c harness/graphviz_stub.h build/aflnet-src/
python3 harness/prepare-headless-aflnet.py build/aflnet-src
AFL_NO_X86=1 make -C build/aflnet-src -j"${JOBS:-2}" afl-fuzz \
  > build/aflnet-build.log 2>&1
install -m 0755 build/aflnet-src/afl-fuzz build/bin/afl-fuzz
cc -O2 -Wall -Wextra harness/tcp-ready.c -o build/bin/tcp-ready
python3 prepare-seeds.py
build/bin/afl-fuzz -h > build/aflnet-help.txt 2>&1 || true
grep -q 'Settings for network protocol fuzzing' build/aflnet-help.txt
printf 'libwebsockets=5.0.0\naflnet=0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732\n' > build/build-lock.txt
sha256sum build/bin/libwebsockets-test-server build/bin/afl-fuzz build/bin/tcp-ready > build/binaries.sha256
echo 'LWS 5.0.0 test-server and AFLNet HTTP parser built; reproducible WebSocket corpus generated.'

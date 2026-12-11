#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
ARCHIVE="$ROOT/upstream/nats.c-3.15.0.tar.gz"
EXPECTED="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1]))["target"]["archive_sha256"])' "$ROOT/source-lock.json")"
ACTUAL="$(sha256sum "$ARCHIVE" | awk '{print $1}')"
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo "nats.c source archive SHA-256 mismatch" >&2; exit 65; }

SRC="$ROOT/build/source"
BUILD="$ROOT/build/fuzzer-build"
mkdir -p "$SRC" "$ROOT/build/logs"
if [[ ! -f "$SRC/CMakeLists.txt" ]]; then
  tar -xzf "$ARCHIVE" -C "$SRC" --strip-components=1
fi

CMAKE_BIN="${CMAKE:-cmake}"
CLANG_BIN="${CC:-clang}"
"$CMAKE_BIN" -S "$SRC" -B "$BUILD" \
  -DCMAKE_C_COMPILER="$CLANG_BIN" \
  -DCMAKE_C_FLAGS='-O1 -g -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer' \
  -DNATS_BUILD_WITH_TLS=OFF \
  -DNATS_BUILD_EXAMPLES=OFF \
  -DNATS_BUILD_LIB_SHARED=OFF \
  -DNATS_BUILD_LIB_STATIC=ON \
  -DNATS_BUILD_STREAMING=OFF \
  > "$ROOT/build/logs/cmake-configure.log" 2>&1
"$CMAKE_BIN" --build "$BUILD" --target nats_static --parallel "${JOBS:-2}" \
  > "$ROOT/build/logs/cmake-build.log" 2>&1

"$CLANG_BIN" -O1 -g -fsanitize=fuzzer,address -fno-omit-frame-pointer \
  -I "$SRC/src" -I "$SRC/src/include" -I "$SRC/src/unix" -I "$SRC/src/glib" \
  "$ROOT/harness/natsc_parser_fuzz.c" "$BUILD/lib/libnats_static.a" \
  -pthread -lrt -o "$ROOT/build/natsc-parser-fuzz"
printf 'source_sha256=%s\n' "$ACTUAL" > "$ROOT/build/source-verified.txt"
echo "Built nats.c 3.15.0 parser fuzzer: $ROOT/build/natsc-parser-fuzz"

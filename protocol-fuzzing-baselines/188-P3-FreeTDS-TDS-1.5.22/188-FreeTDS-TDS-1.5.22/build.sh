#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
ARCHIVE="$ROOT/upstream/freetds-1.5.22.tar.gz"
EXPECTED="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1]))["target"]["archive_sha256"])' "$ROOT/source-lock.json")"
ACTUAL="$(sha256sum "$ARCHIVE" | awk '{print $1}')"
[[ "$ACTUAL" == "$EXPECTED" ]] || { echo "FreeTDS source archive SHA-256 mismatch" >&2; exit 65; }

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
  -DCMAKE_C_FLAGS='-O1 -g -ffunction-sections -fdata-sections -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer' \
  -DWITH_OPENSSL=OFF \
  -DENABLE_KRB5=OFF \
  > "$ROOT/build/logs/cmake-configure.log" 2>&1
"$CMAKE_BIN" --build "$BUILD" --target tds replacements tdsutils db-lib --parallel "${JOBS:-2}" \
  > "$ROOT/build/logs/cmake-build.log" 2>&1

"$CLANG_BIN" -O1 -g -ffunction-sections -fdata-sections -fsanitize=fuzzer,address -fno-omit-frame-pointer \
  -D_REENTRANT -D_THREAD_SAFE \
  -I "$BUILD/include" -I "$BUILD/src/tds" -I "$BUILD/src/replacements" \
  -I "$SRC/include" -I "$SRC/src/tds" \
  "$ROOT/harness/freetds_tokens_fuzz.c" \
  -Wl,--start-group "$BUILD/src/tds/libtds.a" "$BUILD/src/replacements/libreplacements.a" "$BUILD/src/utils/libtdsutils.a" "$BUILD/src/dblib/libdb-lib.a" -Wl,--end-group \
  -pthread -lrt -Wl,--gc-sections -o "$ROOT/build/freetds-tokens-fuzz"
printf 'source_sha256=%s\n' "$ACTUAL" > "$ROOT/build/source-verified.txt"
echo "Built FreeTDS 1.5.22 TDS token fuzzer: $ROOT/build/freetds-tokens-fuzz"

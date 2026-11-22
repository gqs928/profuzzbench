#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

archive=source/krb5-1.22.3.tar.gz
expected=fe90af8441ad9fa9b064b8e53077cefb782a96f8a68276b031dc54af1789ff0b
actual=$(sha256sum "$archive" | awk '{print $1}')
test "$actual" = "$expected"

build_root=build/krb5
rm -rf "$build_root"
mkdir -p "$build_root"
tar -xzf "$archive" -C "$build_root"
src="$build_root/krb5-1.22.3/src"

export CC="${CC:-clang}"
export CXX="${CXX:-clang++}"
export CFLAGS="${CFLAGS:--g -fcommon -DFUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION -fsanitize=address -fsanitize=fuzzer-no-link}"
export CXXFLAGS="${CXXFLAGS:--g -fcommon -DFUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION -fsanitize=address -fsanitize=fuzzer-no-link}"
export LIB_FUZZING_ENGINE="${LIB_FUZZING_ENGINE:--fsanitize=fuzzer}"

cd "$src"
./configure --enable-static --disable-shared --enable-ossfuzz > ../../../configure.log 2>&1
make -j"${JOBS:-2}" > ../../../make.log 2>&1
make -C tests/fuzzing -j"${JOBS:-2}" fuzz_asn > ../../../fuzz-target-build.log 2>&1
install -m 0755 tests/fuzzing/fuzz_asn ../../fuzz_asn
"../../fuzz_asn" -runs=1 ../../../../seeds >/dev/null 2>&1
printf '%s fuzz_asn build and one-input smoke PASS\n' "$(cat ../../../../target-version.txt | head -n1)"

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
WORK="$ROOT/build/source"
[[ ! -e "$WORK" ]] || { echo "build source already exists: $WORK" >&2; exit 2; }
mkdir -p "$WORK" "$ROOT/build/bin"
tar -xzf "$ROOT/source/snmp++-4.0.2.tar.gz" -C "$WORK" --strip-components=1
cd "$WORK"
CC=${CC:-clang} CXX=${CXX:-clang++} \
  CFLAGS="${CFLAGS:--O1 -g -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer}" \
  CXXFLAGS="${CXXFLAGS:--O1 -g -fsanitize=fuzzer-no-link,address -fno-omit-frame-pointer}" \
  ./configure --disable-snmpv3 --prefix="$ROOT/build/install"
make -j"${JOBS:-2}"
"${CXX:-clang++}" -O1 -g -fsanitize=fuzzer,address -fno-omit-frame-pointer \
  -I"$WORK/include" -I"$WORK" -I"$WORK/include/snmp_pp" \
  "$ROOT/snmp_client_fuzzer.cpp" -L"$WORK/src/.libs" \
  -Wl,-rpath,"$WORK/src/.libs" -lsnmp++ -pthread \
  -o "$ROOT/build/bin/snmp-client-fuzzer"

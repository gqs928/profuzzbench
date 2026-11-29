#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GRAPHVIZ_INCLUDE_ROOT=${GRAPHVIZ_INCLUDE_ROOT:-/usr/include}
GRAPHVIZ_LIBS=${GRAPHVIZ_LIBS:--ldl -lgvc -lcgraph -lm}
CFLAGS="-O3 -funroll-loops -Wall -D_FORTIFY_SOURCE=2 -g -Wno-pointer-sign -Wno-unused-result -DAFL_PATH=\\\"/usr/local/lib/afl\\\" -DDOC_PATH=\\\"/usr/local/share/doc/afl\\\" -DBIN_PATH=\\\"/usr/local/bin\\\" -I$GRAPHVIZ_INCLUDE_ROOT"
make -C "$ROOT/tools/aflnet" AFL_NO_X86=1 CFLAGS="$CFLAGS" \
  LDFLAGS="$GRAPHVIZ_LIBS" afl-fuzz

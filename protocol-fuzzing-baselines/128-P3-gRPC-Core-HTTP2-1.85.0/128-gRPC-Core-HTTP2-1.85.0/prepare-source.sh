#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
SRC="$ROOT/source/grpc-1.85.0"
if [[ ! -f "$SRC/WORKSPACE" ]]; then
  mkdir -p "$ROOT/source"
  tar -xzf "$ROOT/upstream/grpc-v1.85.0.tar.gz" -C "$ROOT/source"
fi
if ! grep -q 'ReadFilesFromDirectory' "$SRC/test/core/transport/chttp2/hpack_parser_fuzzer.cc"; then
  (cd "$SRC" && patch -p1 < "$ROOT/patches/hpack-parser-seed-corpus.patch")
fi
if ! grep -q 'Domain<grpc::testing::FuzzConfigVars>' "$SRC/test/core/transport/chttp2/hpack_parser_fuzzer.cc"; then
  (cd "$SRC" && patch -p1 < "$ROOT/patches/parser-config-domain.patch")
fi
python3 "$ROOT/seeds/build_seed_corpus.py"
mkdir -p "$SRC/test/core/transport/chttp2/corpus"
cp -f "$ROOT"/seeds/corpus/*.pb "$SRC/test/core/transport/chttp2/corpus/"
printf 'Prepared gRPC Core 1.85.0 with %s deterministic HPACK message seeds.\n' \
  "$(find "$SRC/test/core/transport/chttp2/corpus" -maxdepth 1 -type f | wc -l)"

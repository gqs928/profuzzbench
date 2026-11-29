#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
SRC="$ROOT/source/grpc-go-1.85.0"
if [[ ! -f "$SRC/go.mod" ]]; then
  mkdir -p "$SRC"
  tar -xzf "$ROOT/upstream/grpc-go-v1.85.0.tar.gz" -C "$SRC" --strip-components=1
fi
test -f "$SRC/go.mod"
cp "$ROOT/fuzz/grpc_metadata_fuzz_test.go" "$SRC/internal/transport/grpc_metadata_fuzz_test.go"
CORPUS="$SRC/internal/transport/testdata/fuzz/FuzzGrpcMetadataAndTimeoutParser"
mkdir -p "$CORPUS"
python3 "$ROOT/seeds/build_seed_corpus.py" "$CORPUS"
printf 'Prepared gRPC-Go v1.85.0 source at %s\n' "$SRC"

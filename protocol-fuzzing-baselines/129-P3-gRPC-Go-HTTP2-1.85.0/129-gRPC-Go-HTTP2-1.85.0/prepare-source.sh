#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
SOURCE_DIR=${GRPC_GO_SOURCE:-$ROOT/source/grpc-go-1.85.0}
[[ -f "$SOURCE_DIR/go.mod" ]] || { echo "gRPC-Go source missing: $SOURCE_DIR" >&2; exit 2; }
[[ -f "$SOURCE_DIR/internal/transport/http_util.go" ]] || { echo "unexpected gRPC-Go source tree: $SOURCE_DIR" >&2; exit 2; }
install -m 0644 "$ROOT/grpc_metadata_fuzz_test.go" "$SOURCE_DIR/internal/transport/grpc_metadata_fuzz_test.go"
CORPUS_DIR="$SOURCE_DIR/internal/transport/testdata/fuzz/FuzzGrpcMetadataAndTimeoutParser"
mkdir -p "$CORPUS_DIR"
cp -a "$ROOT/seeds/corpus/." "$CORPUS_DIR/"
echo "$SOURCE_DIR"

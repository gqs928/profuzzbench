#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
SRC="$ROOT/source/grpc-1.85.0"
if [[ ! -f "$SRC/WORKSPACE" ]]; then
  "$ROOT/prepare-source.sh"
fi
BAZEL_OUTPUT_BASE="${BAZEL_OUTPUT_BASE:-/tmp/grpc-core-direct-tcp-bazel}"
export BAZELISK_HOME="${BAZELISK_HOME:-$ROOT/results/bazelisk-home}"
export CC=clang CXX=clang++
export PATH="$ROOT/tools:$PATH"
cd "$SRC"
bash "$ROOT/run-limited.sh" "$ROOT/tools/bazelisk" \
  --output_base="$BAZEL_OUTPUT_BASE" \
  --host_jvm_args=-Xmx256m build --jobs=1 --local_cpu_resources=1 \
  --local_ram_resources=768 --config=fuzztest \
  --per_file_copt=fuzztest/.*@-O2 \
  --host_linkopt=-fuse-ld=lld --linkopt=-fuse-ld=lld \
  //test/core/transport/chttp2:hpack_parser_tcp_fuzzer
mkdir -p "$ROOT/results/bin"
install -m 755 \
  "$BAZEL_OUTPUT_BASE/execroot/_main/bazel-out/k8-fastbuild/bin/test/core/transport/chttp2/hpack_parser_tcp_fuzzer" \
  "$ROOT/results/bin/hpack_parser_tcp_fuzzer"
sha256sum "$ROOT/results/bin/hpack_parser_tcp_fuzzer" \
  > "$ROOT/results/bin/hpack_parser_tcp_fuzzer.sha256"

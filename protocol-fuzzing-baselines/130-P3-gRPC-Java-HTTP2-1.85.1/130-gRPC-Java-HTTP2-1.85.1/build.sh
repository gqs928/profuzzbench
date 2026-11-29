#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
JAVA="${JAVA:-java}"
ECJ="$ROOT/lib/ecj-3.46.100.jar"
mkdir -p "$ROOT/results/classes"
CP="$(printf '%s:' "$ROOT"/lib/*.jar)"
"$ROOT/run-limited.sh" "$JAVA" -jar "$ECJ" -source 8 -target 8 -encoding UTF-8 \
  -classpath "$CP" -d "$ROOT/results/classes" \
  "$ROOT/fuzz/src/io/grpc/GrpcJavaMetadataFuzzer.java" \
  "$ROOT/fuzz/src/io/grpc/GrpcJavaMetadataReplay.java"
"$JAVA" -version 2> "$ROOT/results/java-version.txt"
printf 'Compiled gRPC-Java 1.85.1 metadata target into %s\n' "$ROOT/results/classes"

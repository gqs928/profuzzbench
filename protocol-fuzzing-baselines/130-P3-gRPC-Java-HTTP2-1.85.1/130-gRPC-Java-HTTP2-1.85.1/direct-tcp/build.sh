#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
JAVA_HOME="${JAVA_HOME:-}"
if [[ -n "$JAVA_HOME" ]]; then JAVAC="$JAVA_HOME/bin/javac"; JAVA="$JAVA_HOME/bin/java";
else JAVAC="$(command -v javac || true)"; JAVA="$(command -v java || true)"; fi
[[ -x "$JAVA" ]] || { echo 'A Java runtime is required' >&2; exit 2; }
if [[ -x "$JAVAC" ]]; then
  JAVAC_COMMAND=("$JAVAC")
  JAVAC_RELEASE_FLAGS=(--release 11)
elif "$JAVA" --list-modules 2>/dev/null | grep -q '^jdk.compiler@'; then
  JAVAC_COMMAND=("$JAVA" -m jdk.compiler/com.sun.tools.javac.Main)
  # Some runtime-only distributions retain the compiler module but omit ct.sym,
  # making --release unavailable. Source/target still pins bytecode to Java 11.
  JAVAC_RELEASE_FLAGS=(-source 11 -target 11)
else
  echo 'A JDK compiler (javac executable or jdk.compiler module) is required' >&2
  exit 2
fi
python3 "$ROOT/fetch_deps.py"
mkdir -p "$ROOT/classes"
CP="$(printf '%s:' "$ROOT"/lib/*.jar)"
CP="${CP%:}"
"${JAVAC_COMMAND[@]}" -encoding UTF-8 "${JAVAC_RELEASE_FLAGS[@]}" -cp "$CP" -d "$ROOT/classes" \
  "$ROOT/../fuzz/src/io/grpc/GrpcJavaMetadataFuzzer.java" \
  "$ROOT/../fuzz/src/io/grpc/GrpcJavaHttp2DirectFuzzer.java"
printf '%s\n' "$ROOT/classes:$CP" > "$ROOT/classpath.txt"
"$JAVA" -cp "$(cat "$ROOT/classpath.txt")" io.grpc.GrpcJavaHttp2DirectFuzzer "$ROOT/../seeds/corpus"

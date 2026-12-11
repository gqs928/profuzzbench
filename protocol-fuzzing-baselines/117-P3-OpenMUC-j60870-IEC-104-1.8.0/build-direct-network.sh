#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$ROOT"
OUT="$ROOT/network-build/fuzzer-classes"
TARGET="$ROOT/source/j60870/build/libs/j60870-1.8.0.jar"
JAZZER="$ROOT/tools/jazzer/jazzer_standalone.jar"
mkdir -p "$OUT"
if command -v javac >/dev/null 2>&1; then
    javac --release 11 -cp "$TARGET:$JAZZER" -d "$OUT" fuzzer/NetworkJ60870Fuzzer.java
else
    BATCH="$ROOT/network-build/compiler-deps/extracted/usr/share/java/eclipse-jdt-core-compiler-batch-3.39.0.jar"
    CORE="$ROOT/network-build/compiler-deps/extracted/usr/share/java/eclipse-jdt-core-3.39.0.jar"
    if [ ! -f "$BATCH" ] || [ ! -f "$CORE" ]; then
        echo 'Install a JDK or extract the pinned ECJ compiler packages from network-build/compiler-deps.' >&2
        exit 2
    fi
    java -cp "$BATCH:$CORE" org.eclipse.jdt.internal.compiler.batch.Main -11 \
        -classpath "$TARGET:$JAZZER" -d "$OUT" fuzzer/NetworkJ60870Fuzzer.java
fi
sha256sum "$TARGET" "$JAZZER" "$OUT/org/openmuc/j60870/NetworkJ60870Fuzzer.class" \
    > "$ROOT/network-build/direct-network-build.sha256"
echo 'IEC-104 loopback network fuzzer compiled.'

#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SRC="$ROOT/source/netconf-v12.0.2"
if [[ ! -d "$SRC/protocol/netconf-codec" ]]; then mkdir -p "$ROOT/source"; tar -xzf "$ROOT/upstream/netconf-v12.0.2.tar.gz" --strip-components=1 -C "$SRC"; fi
command -v mvn >/dev/null || { echo "Maven is required" >&2; exit 69; }
command -v java >/dev/null || { echo "Java runtime is required for Eclipse compiler" >&2; exit 69; }
(cd "$SRC" && mvn -pl protocol/netconf-codec -am package -DskipTests)
mkdir -p "$ROOT/results/build/classes"
mvn -f "$SRC/protocol/netconf-codec/pom.xml" dependency:build-classpath -Dmdep.outputFile="$ROOT/results/build/dependencies.classpath"
CP="$SRC/protocol/netconf-codec/target/classes:$SRC/protocol/netconf-api/target/classes:$(cat "$ROOT/results/build/dependencies.classpath"):$(find "$ROOT/tools" -maxdepth 1 -name 'jazzer_standalone.jar')"
java -jar "$ROOT/tools/ecj.jar" -17 -cp "$CP" -d "$ROOT/results/build/classes" "$ROOT/fuzz/NetconfCodecFuzzer.java"

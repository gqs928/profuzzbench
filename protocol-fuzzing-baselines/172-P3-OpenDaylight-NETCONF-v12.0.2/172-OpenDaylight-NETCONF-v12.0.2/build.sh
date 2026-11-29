#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
SOURCE="$ROOT/source/netconf-v12.0.2"
MVN=${MVN:-mvn}
JAVA=${JAVA:-java}
mkdir -p "$ROOT/results/build/classes"
cd "$SOURCE"
"$MVN" -B -ntp -pl protocol/netconf-codec -am -DskipTests -Dmaven.gitcommitid.skip=true \
  -Dspotbugs.skip=true -Dcheckstyle.skip=true -Dspotless.check.skip=true \
  install 2>&1 | tee "$ROOT/results/build.log"
"$MVN" -B -ntp -f protocol/netconf-codec/pom.xml dependency:build-classpath \
  -Dmdep.outputFile="$ROOT/results/build/dependencies.classpath"
CP="$SOURCE/protocol/netconf-codec/target/classes:$(cat "$ROOT/results/build/dependencies.classpath")"
"$JAVA" -m jdk.compiler/com.sun.tools.javac.Main --release 21 -encoding UTF-8 \
  -cp "$CP" -d "$ROOT/results/build/classes" "$ROOT/fuzz/NetconfCodecFuzzer.java"
printf '%s\n' "$CP:$ROOT/results/build/classes" > "$ROOT/results/build/runtime-classpath.txt"
"$JAVA" -cp "$CP:$ROOT/results/build/classes" NetconfCodecFuzzer "$ROOT"/seeds/*.bin

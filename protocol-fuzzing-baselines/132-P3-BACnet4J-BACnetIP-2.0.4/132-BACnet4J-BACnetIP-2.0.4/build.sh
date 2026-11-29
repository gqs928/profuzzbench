#!/bin/sh
set -eu

cd "$(dirname "$0")"
mkdir -p results/build/classes
CLASSPATH="deps/commons-lang3-3.0.jar:deps/log4j-1.2.17.jar:deps/rxtx-2.1.7.jar"
find source/src -name '*.java' -print0 | xargs -0 java -jar deps/ecj-3.39.0.jar \
    -source 8 -target 8 -encoding UTF-8 -cp "$CLASSPATH" \
    -d results/build/classes
java -jar deps/ecj-3.39.0.jar -source 8 -target 8 -encoding UTF-8 \
    -cp "results/build/classes:$CLASSPATH" -d results/build/classes \
    fuzz/BACnet4JFuzzer.java
java -jar deps/ecj-3.39.0.jar -source 8 -target 8 -encoding UTF-8 \
    -cp "results/build/classes:$CLASSPATH" -d results/build/classes \
    fuzz/BACnet4JReplay.java

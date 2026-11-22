#!/usr/bin/env bash
set -euo pipefail
CP=/opt/californium-benchmark/classes
for JAR in /opt/californium-benchmark/dependency/*.jar; do CP="$CP:$JAR"; done
exec java -cp "$CP" benchmark.ReplayMain "$1"

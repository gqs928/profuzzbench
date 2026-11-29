#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
mkdir -p "$ROOT/build/classes"
java -jar "$ROOT/tools/ecj-3.46.100.jar" -11 \
  -cp "$ROOT/source/snmp4j-3.13.2.jar" \
  -d "$ROOT/build/classes" "$ROOT/harness/Snmp4jClientHarness.java"

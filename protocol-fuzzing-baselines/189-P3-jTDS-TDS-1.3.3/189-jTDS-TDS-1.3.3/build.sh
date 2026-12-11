#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
WORK="$ROOT/build/source"
OUT="$ROOT/build/classes"
(cd "$ROOT/tools" && sha256sum --check <(printf '%s  %s\n' \
  74c93172475fee0cd4e6eefb44233516dd40525642da35d009146d97ea598229 ecj-3.46.100.jar \
  471991886a89a004ab84c7a0c1e8debc55459e0832072c33c29dd9f723cf2a98 jazzer_standalone-0.30.0.jar \
  12603c9dfe7a3d16b2d7f1df8bf5b0168728b15be441382cb1a2b209fde0c553 jcifs-1.3.17.jar))
if [[ ! -f "$WORK/src/main/net/sourceforge/jtds/jdbc/SharedSocket.java" ]]; then
  mkdir -p "$WORK"
  tar -xzf "$ROOT/upstream/jtds-1.3.3.tar.gz" -C "$WORK" --strip-components=1
fi
mkdir -p "$OUT" "$ROOT/build-logs"
find "$WORK/src/main" -name '*.java' -type f -print > "$ROOT/build-logs/java-sources.txt"
printf '%s\n' "$ROOT/harness/JtdsResponseFuzz.java" >> "$ROOT/build-logs/java-sources.txt"
java -jar "$ROOT/tools/ecj-3.46.100.jar" -11 -proc:none \
  -cp "$ROOT/tools/jcifs-1.3.17.jar" -d "$OUT" @"$ROOT/build-logs/java-sources.txt" \
  > "$ROOT/build-logs/ecj.log" 2>&1
if grep -Eq '[0-9]+ problems \([1-9][0-9]* errors?' "$ROOT/build-logs/ecj.log"; then
  echo "jTDS compile reported errors; see build-logs/ecj.log" >&2
  exit 1
fi

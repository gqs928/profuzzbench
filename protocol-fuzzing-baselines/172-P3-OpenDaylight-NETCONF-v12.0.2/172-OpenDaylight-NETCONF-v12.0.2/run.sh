#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
HERE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"; ROOT="${RUN_ENTRY_TARGET_ROOT:-$HERE}"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
[[ -d "$ROOT/source/netconf-v12.0.2" && -f "$ROOT/fuzz/NetconfCodecFuzzer.java" ]] || { echo "set RUN_ENTRY_TARGET_ROOT to the extracted 172 package directory" >&2; exit 66; }
JAZZER="${JAZZER:-$ROOT/tools/jazzer}"; [[ -x "$JAZZER" ]] || { echo "Jazzer is missing; prepare it using the package build steps" >&2; exit 66; }
DEP_CP="$ROOT/results/build/dependencies.classpath"; CODEC_CLASSES="$ROOT/source/netconf-v12.0.2/protocol/netconf-codec/target/classes"; FUZZER_CLASSES="$ROOT/results/build/classes"
[[ -s "$DEP_CP" && -d "$CODEC_CLASSES" && -d "$FUZZER_CLASSES" ]] || { echo "build output is missing; run ./build.sh first" >&2; exit 66; }
if [[ -e "$OUTDIR" ]]; then echo "output path must not already exist: $OUTDIR" >&2; exit 73; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73; cp "$ROOT"/seeds/*.bin "$OUTDIR/corpus/" || exit 66
CP="$CODEC_CLASSES:$(cat "$DEP_CP"):$FUZZER_CLASSES"
printf 'target=172\nmode=OpenDaylight NETCONF codec framing/XML decoder; no SSH/device session\nduration_seconds=%s\nseed=%s\nseed_forwarding=Jazzer -seed\nstarted_utc=%s\n' "$DURATION" "$SEED" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
set +e
"$JAZZER" --cp="$CP" --target_class=NetconfCodecFuzzer --instrumentation_includes='org.opendaylight.netconf.codec.**:org.opendaylight.netconf.api.xml.**:org.opendaylight.netconf.api.messages.**' \
  --jvm_args=-Dio.netty.noUnsafe=true:-Dorg.slf4j.simpleLogger.defaultLogLevel=off "$OUTDIR/corpus" -max_total_time="$DURATION" -seed="$SEED" \
  -timeout=5 -rss_limit_mb=2048 -max_len=65536 -artifact_prefix="$OUTDIR/artifacts/" -print_final_stats=1 2>&1 \
  | awk -v count_file="$OUTDIR/filtered-xml-diagnostics.count" '/^\[Fatal Error\]/{n++;next} {print; fflush()} END {print n+0 > count_file}' | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"

#!/bin/sh
set -eu
if [ "$#" -ne 2 ]; then
  echo "usage: replay-jazzer.sh CORPUS_DIR RESULTS_DIR" >&2
  exit 2
fi
source_corpus=$1
results=$2
mkdir -p "$results/corpus" "$results/artifacts"
cp -a "$source_corpus"/. "$results/corpus"/
cd /opt/src/kerby-all-2.1.2
classpath="/opt/benchmark/classes:$(cat /opt/benchmark/kerby-classes.cp):$(cat /opt/benchmark/kerby-deps.cp)"
set +e
/opt/benchmark/jazzer/jazzer \
  --jvm_args=-Xmx512m --cp="$classpath" --target_class=baseline.KerbyKdcUdpFuzzer \
  -seed=1 -max_len=65507 -timeout=5 -runs=1 \
  -artifact_prefix="$results/artifacts/" "$results/corpus"
rc=$?
set -e
printf 'fuzzer_exit_status=%s\n' "$rc" > "$results/runner-status.txt"
exit "$rc"

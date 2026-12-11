#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then
    echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2
    exit 2
fi
OUTDIR=$1
DURATION=$2
SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo "duration must be positive seconds" >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
OUTDIR=$(realpath -m -- "$OUTDIR")
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path is not a directory: $OUTDIR" >&2; exit 2; }
if [[ -d $OUTDIR ]] && [[ -n "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]]; then
    echo "output directory must be empty: $OUTDIR" >&2
    exit 2
fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts"
CORPUS_SOURCE=${CORPUS_SOURCE:-"$ROOT/seeds/corpus"}
[[ -d $CORPUS_SOURCE ]] || { echo "missing corpus directory: $CORPUS_SOURCE" >&2; exit 2; }
cp --update=none "$CORPUS_SOURCE"/* "$OUTDIR/corpus/"
IMAGE_TAG=${IMAGE_TAG:-codex-open5gs-diameter-libfuzzer:2.8.0}
docker image inspect "$IMAGE_TAG" >/dev/null 2>&1 || { echo "missing image $IMAGE_TAG; run $ROOT/build.sh first" >&2; exit 2; }
RESULTS_ROOT=$(dirname -- "$OUTDIR")
LABEL=$(basename -- "$OUTDIR")
[[ $LABEL =~ ^[[:alnum:]_.-]+$ ]] || { echo "output label contains unsupported characters" >&2; exit 2; }
IMAGE_ID=$(docker image inspect "$IMAGE_TAG" --format '{{.Id}}')
DOCKER_VERSION=$(docker version --format '{{.Client.Version}} / {{.Server.Version}}')
printf 'target=open5gs_s6a_diameter_tcp_fuzz\nrequested_seconds=%s\nseed=%s\nimage_tag=%s\nimage_id=%s\nignore_known_crashes=%s\nstart_utc=%s\n' \
    "$DURATION" "$SEED" "$IMAGE_TAG" "$IMAGE_ID" "${IGNORE_KNOWN_CRASHES:-0}" "$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')" \
    > "$OUTDIR/host-run-metadata.txt"
printf 'docker_version=%s\n' "$DOCKER_VERSION" >> "$OUTDIR/host-run-metadata.txt"

set +e
docker run --rm --network=none --security-opt=no-new-privileges \
    --memory=3072m --memory-swap=3072m --cpus=1 \
    -e "IGNORE_KNOWN_CRASHES=${IGNORE_KNOWN_CRASHES:-0}" \
    -e "CAMPAIGN_LABEL=$LABEL" -e "RUN_SECONDS=$DURATION" -e "FUZZ_SEED=$SEED" \
    --user "$(id -u):$(id -g)" \
    --mount "type=bind,src=$RESULTS_ROOT,dst=/results" \
    --entrypoint /bin/sh "$IMAGE_TAG" -ec '
        campaign="/results/$CAMPAIGN_LABEL"
        source=/opt/open5gs-benchmark/source/build/lib/diameter/s6a/open5gs_s6a_diameter_tcp_fuzz
        corpus="$campaign/corpus"
        artifacts="$campaign/artifacts/"
        flags=
        if [ "$IGNORE_KNOWN_CRASHES" = 1 ]; then flags="-fork=1 -ignore_crashes=1"; fi
        set +e
        LD_PRELOAD=/usr/lib/llvm-18/lib/clang/18/lib/linux/libclang_rt.asan-x86_64.so \
        ASAN_OPTIONS=detect_leaks=1:abort_on_error=1:strict_string_checks=1 \
        UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=0 \
        "$source" -max_total_time="$RUN_SECONDS" -seed="$FUZZ_SEED" -max_len=65535 \
            -timeout=25 -rss_limit_mb=2048 -print_final_stats=1 $flags \
            -artifact_prefix="$artifacts" "$corpus" > "$campaign/fuzzer.log" 2>&1
        code=$?
        printf "%s\n" "$code" > "$campaign/exit-code.txt"
        tail -n 100 "$campaign/fuzzer.log"
        exit "$code"
    '
exit_code=$?
set -e
printf 'container_exit_code=%s\nend_utc=%s\n' "$exit_code" "$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')" \
    >> "$OUTDIR/host-run-metadata.txt"
exit "$exit_code"

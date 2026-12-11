#!/bin/sh
set -eu

if [ "$#" -ne 3 ]; then
    echo "usage: run-host-campaign.sh SECONDS SEED LABEL" >&2
    exit 2
fi
seconds=$1
seed=$2
label=$3
repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
results_root=${RESULTS_ROOT:-"$repo_dir/results"}
campaign_dir="$results_root/$label"
metadata_dir="$results_root/build-metadata"
mkdir -p "$campaign_dir"
mkdir -p "$metadata_dir"
image_tag=${IMAGE_TAG:-codex-open5gs-diameter-libfuzzer:2.8.0}
image_id=$(docker image inspect "$image_tag" --format '{{.Id}}')
host_uid=$(id -u)
host_gid=$(id -g)
docker_version=$(docker version --format '{{.Client.Version}} / {{.Server.Version}}')
printf 'requested_seconds=%s\nseed=%s\nlabel=%s\nimage_tag=%s\nimage_id=%s\nignore_known_crashes=%s\ndocker_version=%s\nstart_utc=%s\n' \
    "$seconds" "$seed" "$label" "$image_tag" "$image_id" "${IGNORE_KNOWN_CRASHES:-0}" "$docker_version" "$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')" \
    > "$campaign_dir/host-run-metadata.txt"

docker run --rm --network=none --user "$host_uid:$host_gid" \
    --mount "type=bind,src=$metadata_dir,dst=/metadata" \
    --entrypoint /bin/sh "$image_tag" -ec \
    'cp /opt/open5gs-benchmark/clang-version.txt /metadata/; \
     cp /opt/open5gs-benchmark/meson-version.txt /metadata/; \
     cp /opt/open5gs-benchmark/toolchain-lock.txt /metadata/; \
     cp /opt/open5gs-benchmark/diameter-fuzz.conf /metadata/'

set +e
docker run --rm --network=none --security-opt=no-new-privileges \
    --memory=3072m --memory-swap=3072m --cpus=1 \
    -e "IGNORE_KNOWN_CRASHES=${IGNORE_KNOWN_CRASHES:-0}" \
    --user "$host_uid:$host_gid" \
    --workdir "/results/$label" \
    --mount "type=bind,src=$results_root,dst=/results" \
    "$image_tag" "$seconds" "$seed" "$label"
exit_code=$?
set -e
printf 'container_exit_code=%s\nend_utc=%s\n' "$exit_code" "$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')" \
    >> "$campaign_dir/host-run-metadata.txt"
exit "$exit_code"

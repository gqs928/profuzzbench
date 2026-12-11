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
image_tag=${IMAGE_TAG:-chrony-ntp-packet-benchmark:4.9}
mkdir -p "$campaign_dir" "$metadata_dir"
image_id=$(docker image inspect "$image_tag" --format '{{.Id}}')
host_uid=$(id -u)
host_gid=$(id -g)
docker_version=$(docker version --format '{{.Client.Version}} / {{.Server.Version}}')
printf 'requested_seconds=%s\nseed=%s\nlabel=%s\nimage_tag=%s\nimage_id=%s\nsource_version=chrony-4.9\nsource_sha256=4924c6f530105bcd5b9e9e33c48a2ae1bfd889222c8480bc41601110efc864d0\ndocker_version=%s\nstart_utc=%s\n' \
    "$seconds" "$seed" "$label" "$image_tag" "$image_id" "$docker_version" "$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')" \
    > "$campaign_dir/host-run-metadata.txt"

docker run --rm --network=none --user "$host_uid:$host_gid" \
    --mount "type=bind,src=$metadata_dir,dst=/metadata" \
    --entrypoint /bin/sh "$image_tag" -ec \
    'cp /opt/chrony-benchmark/clang-version.txt /metadata/; \
     cp /opt/chrony-benchmark/toolchain-lock.txt /metadata/'

set +e
docker run --rm --network=none --security-opt=no-new-privileges \
    --memory=3072m --memory-swap=3072m --cpus=1 \
    --user "$host_uid:$host_gid" \
    --mount "type=bind,src=$results_root,dst=/results" \
    "$image_tag" "$seconds" "$seed" "$label"
exit_code=$?
set -e
printf 'container_exit_code=%s\nend_utc=%s\n' "$exit_code" "$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')" >> "$campaign_dir/host-run-metadata.txt"
exit "$exit_code"

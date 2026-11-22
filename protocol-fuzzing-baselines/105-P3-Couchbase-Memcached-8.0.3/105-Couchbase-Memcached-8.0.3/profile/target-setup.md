# Couchbase target setup and reset contract

The official Couchbase image runs a multi-service server under its own entrypoint. Do not use AFLNet `-K` to restart that service for each packet sequence. Create a Docker network with `--internal`, start one isolated target container on that network, initialize one single-node cluster with only the Data Service, and create an ephemeral bucket named `default` with bucket flush enabled. Run the AFLNet profile container with `--network container:<target-name>` so it shares the target's loopback interface. The internal network has no external route.

The fuzz target remains one persistent Couchbase process. AFLNet starts and stops a harmless `sleep` child for its own per-test lifecycle; the `-c clean.sh` hook authenticates to the Couchbase management API and POSTs `/pools/default/buckets/default/controller/doFlush` before every testcase. Couchbase Server 8.0.3 returns `NOT_SUPPORTED` for the binary-protocol FLUSH opcode, so the reset uses the documented REST management endpoint while all fuzz inputs and queue samples still use the Memcached binary KV protocol. Queue replay uses the same reset contract and opens a new TCP client connection for each sample. This resets bucket data and connection state without claiming that the Couchbase process itself was restarted.

The cluster admin credentials in the deterministic seeds default to `Administrator` / `password`. They are disposable local test credentials. Override `COUCHBASE_USER`, `COUCHBASE_PASSWORD`, `COUCHBASE_BUCKET`, and `COUCHBASE_HOST` together if a different isolated test cluster is used.

For this profile, the target is provisioned with the official 8.0.3 image and only the Data Service:

```sh
docker network create --internal couchbase105-internal
docker run -d --name couchbase-105-target --network couchbase105-internal \
  --memory=1536m --memory-swap=1536m --ulimit nofile=200000:200000 couchbase/server:8.0.3
docker exec couchbase-105-target /opt/couchbase/bin/couchbase-cli cluster-init \
  -c 127.0.0.1 --cluster-username Administrator --cluster-password password \
  --cluster-name fuzzbench --services data --cluster-ramsize 512
docker exec couchbase-105-target /opt/couchbase/bin/couchbase-cli bucket-create \
  -c 127.0.0.1 -u Administrator -p password --bucket default \
  --bucket-type ephemeral --bucket-ramsize 256 --bucket-replica 0 --wait
docker exec couchbase-105-target /opt/couchbase/bin/couchbase-cli bucket-edit \
  -c 127.0.0.1 -u Administrator -p password --bucket default --enable-flush 1
docker image inspect --format '{{.Id}}' couchbase/server:8.0.3 > evidence/couchbase-105/target-image-id.txt
docker run --rm --network container:couchbase-105-target --memory=512m --memory-swap=512m \
  -v "$PWD/evidence/couchbase-105:/results" couchbase-memcached-benchmark:8.0.3 \
  /results/couchbase-105-preflight 30
```

The formal run uses the same two-container arrangement with a 1,800-second duration. Record the exact container image ID and target logs. After ZIP verification, remove the target and fuzzer containers, the dedicated image, and the temporary internal network.

Use the exact commands and memory limits recorded in the delivered acceptance record. Official Couchbase guidance supports a single-node Docker deployment; its current development/testing requirements allow one CPU core with 1 GiB of free RAM beyond the operating system. The target setup deliberately enables only Data Service and uses an ephemeral bucket. See the official [Docker deployment guide](https://docs.couchbase.com/server/current/install/getting-started-docker.html), [resource requirements](https://docs.couchbase.com/server/current/install/pre-install.html), and [bucket-create reference](https://docs.couchbase.com/server/current/cli/cbcli/couchbase-cli-bucket-create.html).

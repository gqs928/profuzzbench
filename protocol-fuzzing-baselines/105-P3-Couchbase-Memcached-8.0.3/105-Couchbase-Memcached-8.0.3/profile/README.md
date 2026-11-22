# #105 Couchbase Server Memcached binary KV profile

This profile targets the Couchbase Data Service's classic Memcached binary protocol (`0x80` requests and `0x81` responses) over TCP/11210. The locked target is Couchbase Server 8.0.3, official image digest `couchbase/server@sha256:448f1f837f7fea6a3815c85d2f428768b913046cb8026f73d1a0ae81dd8d1d97`. The official Docker Hub `latest` tag and Couchbase 8.0 release notes identified 8.0.3 as the current release on 2026-11-18.

The single-node cluster uses an ephemeral default bucket. Each testcase resets the bucket through Couchbase's authenticated management REST endpoint and opens a fresh binary-protocol TCP connection. AFLNet uses black-box response-state feedback; this profile does not claim source-code coverage. Since Couchbase is a multi-service database, the server remains running in its isolated container while AFLNet uses a sleeping child process as its per-testcase target placeholder. The fuzzer shares only the Couchbase network namespace; no host ports or external network are exposed.

Five deterministic sessions cover SASL PLAIN authentication, bucket selection, SET/GET/DELETE, ADD/REPLACE/APPEND, counter operations, TOUCH, STAT, missing keys and flush behavior. They are protocol-derived inputs, not packet captures. The parser test checks 24-byte headers, body boundaries, response status/opcode state and truncated tails.

The profile completed the 30-minute AFLNet run and all post-run acceptance checks. See `ACCEPTANCE.md` for measured duration, queue replay classifications and limitations. `seeds/SHA256SUMS` verifies the seed files. Build identity and run evidence are included in the delivered package. The aggregate automation lessons are maintained in the central `基准化经验库.md`, not copied into this protocol package.

Official references: [Couchbase Server 8.0 release notes](https://docs.couchbase.com/server/current/release-notes/relnotes.html), [Couchbase Server ports](https://docs.couchbase.com/server/current/install/install-ports.html), [Couchbase Server Docker tags](https://hub.docker.com/r/couchbase/server/tags/), and [Memcached binary protocol](https://docs.memcached.org/protocols/binary/).

# Acceptance record: #105 Couchbase Server Memcached binary KV

## Target and scope

- Couchbase Server 8.0.3, official image digest `sha256:448f1f837f7fea6a3815c85d2f428768b913046cb8026f73d1a0ae81dd8d1d97`; official local image ID `sha256:a217c104763b6135f5020fb661ce8a9155abd8b24ab2b7c63d92627dfcec6655`.
- Scope: classic Memcached binary KV request/response framing (`0x80`/`0x81`) on TCP/11210. Couchbase Server 8.0 removed legacy Memcached buckets; this profile uses the Couchbase Data Service and an initialized ephemeral bucket. Flexible framing, DCP, TLS and cluster management protocols are out of scope.
- Fuzzer feedback: AFLNet black-box response-state parsing by opcode/status. No source-code coverage is reported.
- Isolation: the Couchbase target and fuzzer had no published host ports and no external network route. The fuzzer shared only the target container network namespace.

## Seeds and reset

Five deterministic protocol sessions were generated from the binary header layout and documented Couchbase/Memcached operations. Seed hashes passed before and after the formal run. The smoke test authenticated with SASL PLAIN, selected the bucket, performed SET/GET/DELETE and checked missing-key and REST-flush behavior.

Each testcase used a new TCP connection and reset the ephemeral bucket through the authenticated Couchbase management REST bucket-flush endpoint. The server is multi-service and stayed alive across testcases; AFLNet's sleeping child process is only a lifecycle placeholder. All 420 reset-hook calls in the formal run succeeded. Reset latency was 0.695 s median, 4.601 s p95, and 43.446 s maximum, below the 90-second AFLNet testcase timeout. This tail latency materially limits throughput.

## Formal run

- Requested mutation time: 1,800 s.
- Measured mutation time from the AFLNet state-aware loop marker: 1,800.249 s.
- AFLNet exit code: 0. Stop-handler shutdown: 7.489 s. The timed wrapper repeated SIGINT while AFLNet completed its testcase cleanup; the first stop request remained the mutation cutoff.
- 420 executions; 48 total response-state paths, of which 43 were newly found; `cycles_done=0`.
- Reported stability: 100.00%; AFLNet feedback bitmap: 0.00%. The latter is a black-box feedback statistic, not source coverage.
- Unique crashes: 0. Unique hangs: 0.

The low execution count and unfinished first cycle are retained as limitations, not hidden by the nominal 30-minute duration. No crash or hang was confirmed during the run.

## Queue replay and post-run checks

The post-run replay accounted for all 144 discovered items: 48 from each of `queue`, `replayable-queue`, and `replayable-new-ipsm-paths`. It sent 559 requests and received 2,257 responses. Of these, 250 responses carried nonzero Memcached status codes. Seventy-two samples had a transport event: 61 closed before a response header and 11 timed out within the six-second replay window. The Couchbase target remained alive after all 144 samples. These protocol errors, closes and timeouts are kept distinct from target-process crashes.

Three independent post-run protocol smoke runs passed. All five seed hashes passed the post-run integrity check.

## Evidence

The package includes the profile source, AFLNet adapter and patches, build/runtime locks, deterministic seeds, successful 30-second preflight, full 30-minute run output, reset-hook log, queue replay rows, post-run smoke and seed integrity checks. Earlier failed diagnostic attempts are retained in the workspace evidence directory but are not mixed into the accepted run.

## Docker cleanup

After packaging and verifying the evidence, the following #105-only runtime objects were removed: containers `couchbase-105-target` (`27bd87c2ac23a98eb983a663fb658f89d310d251b716befcd4dbe6c7afa7d32c`), `couchbase-105-preflight-v3` (`53bf2bf0905f06334cc1b558c39c794259108df4e601b5d4f675541ba0f4c823`) and `couchbase-105-preflight-v4` (`5f6ae4c1181f9544d56eb954697aeb4c639d56d422d5a103087dd102faa1e9f9`); internal network `couchbase105-internal` (`ec8dfe9753f18b0763c1643d2b9de0ecc4b249a61cd4499884461f9d5061aa49`); anonymous volumes `77bda57d927637780a574c35415ab7887ec45bfc5561027fd536bf7487ad1fd1` and `4467fb454c0813e1011112caeb43f707b5726d2e2143d9d0ed37c58c1276336c`; target image `sha256:a217c104763b6135f5020fb661ce8a9155abd8b24ab2b7c63d92627dfcec6655`; profile images `sha256:7a7944d2aceb3a1f13e4c911a818f082a61010f5d2bcbc87011a69687e7bb8aa` and `sha256:58860f07eca41813cd4bfc314b4becbe51cb8c532c5700faee311dff708f69af`; and four untagged build images `sha256:64a25b32ca46ae93bc42d3339316409b3c8b66354be85829ec8fadd4c9c1bbdf`, `sha256:224585eef115082f479830c29639ad0ff990bbfe9212e891a613afb4e5c463a4`, `sha256:a5245fa6f39de9877e10ea61cab936e4b3499458b757812f3accc602ceac25f6`, and `sha256:54537687bf79d0cc1b63eaae6261dd92b6799332fb433a102d91f9bbe891a81b`.

The user had also asked to free disk space. Docker reported 9.978 GB of reclaimable BuildKit cache and two unused anonymous volumes, so the current builder's reclaimable cache was cleared with `docker buildx prune --force`, and the two #105 volumes were removed. This cache cleanup covered completed local builds beyond #105 as well; their sources and delivered ZIPs remain available. No `docker system prune` was run. After cleanup, Docker reported zero containers, zero volumes, and zero build-cache bytes; Couchbase images, volumes, and the internal network were absent. Host free space increased from 8.3 GB to 22 GB.

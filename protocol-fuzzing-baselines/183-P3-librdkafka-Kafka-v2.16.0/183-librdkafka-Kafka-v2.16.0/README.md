# librdkafka v2.16.0 Kafka client baseline

This package builds the official librdkafka v2.16.0 source with Clang coverage and AddressSanitizer instrumentation. Its harness uses librdkafka's in-process mock cluster and exercises real producer and consumer client APIs, including Kafka request encoding, broker responses, metadata, group coordination, and message handling.

The profile excludes TLS/SASL, transactions, and external broker deployment. Campaign and acceptance results are recorded in `ACCEPTANCE.md` after the formal run, corpus replay, and post-run smoke complete.

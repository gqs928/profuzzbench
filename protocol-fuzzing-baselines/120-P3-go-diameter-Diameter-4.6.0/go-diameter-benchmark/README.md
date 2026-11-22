# go-diameter 4.6.0 Diameter parser benchmark

This package benchmarks the upstream `diam.ReadMessage` Diameter stream decoder and its Base Protocol/Credit-Control dictionary decoding. Each input may contain up to eight concatenated Diameter messages; individual messages are bounded by the 16-bit Diameter length field. The harness does not start a peer or exercise TCP, TLS, SCTP, connection negotiation, or application callbacks.

The source is the official v4.6.0 release archive listed in `UPSTREAM.txt`. `seeds/SEED-MANIFEST.tsv` identifies the 26 deterministic RFC-shaped initial inputs by category, length, SHA-256, and construction basis. The seeds are synthetic parser fixtures, not packet captures.

The Docker image pins the Go toolchain and base-image digest. `run-host-campaign.sh SECONDS LABEL` runs one isolated fuzz campaign with one worker, one CPU, and a 2 GiB memory limit. The Go-native coverage-guided fuzz engine is used; its “new interesting” count is corpus novelty, not line coverage, and Go does not expose a user-controlled fuzz PRNG seed. The campaign script collects its final Go fuzz cache entries and replays the resulting corpus in a fresh test process.

See `ACCEPTANCE.md` and `results/` for build, preflight, formal-run, final replay, and cleanup evidence. The central framework experience library and coverage workbook are maintained outside this protocol ZIP.

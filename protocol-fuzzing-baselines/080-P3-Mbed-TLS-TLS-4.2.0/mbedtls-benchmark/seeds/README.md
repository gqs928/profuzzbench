# Seed provenance

- Origin: Mbed TLS 4.2.0 official source archive, `programs/fuzz/corpuses/server`.
- Copied to: `upstream/server` without edits.
- SHA-256: `5ab7cce2bcdd5db1f4a67383ca1c3c3afb4d1f465641be8e046ab0c689bb8d32`.
- Size: 675 bytes.
- Target: upstream `programs/fuzz/fuzz_server.c`, an in-process TLS server-handshake/state-machine target.

No packet was manually fabricated for this corpus. During each run libFuzzer mutates a run-local copy; the original seed remains unchanged in this directory. The formal run's evolved corpus is stored separately under `results/formal-30m/corpus/`.

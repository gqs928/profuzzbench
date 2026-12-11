# strongSwan 6.1.0 IKEv2 parser benchmark

This profile builds strongSwan's upstream `fuzz_ike` target for the in-process IKE packet/header/body parser. The official 6.1.0 release archive omits the `fuzz_ike.c` file referenced by its build metadata, so the exact upstream file from the official 6.1.0 tag is included and hash-locked as a source supplement.

The inputs include a 28-byte minimum-header boundary case (the upstream harness rejects shorter data) and deterministic IKEv2 scanner-template packets whose body is intentionally malformed. These are parser probes, not complete IKE negotiations. The target does not start a daemon or listen on a socket. Results report libFuzzer counters and sanitizer output only; AFLNet stability/bitmap and network replay are not applicable.

The runner loads only the four `.bin` protocol seeds and keeps their documentation/checksum files out of the fuzzer corpus. Formal metrics, replay results, environment limits, and diagnostic caveats are in [`ACCEPTANCE.md`](ACCEPTANCE.md). A metadata-contaminated test attempt is retained under `results/diagnostics/` and explicitly excluded from accepted results.

## Standard run entry

Build the image with `./build.sh` and run `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to libFuzzer; this remains an in-process IKE parser target with no listener.

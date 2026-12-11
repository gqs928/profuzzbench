# MIT Kerberos 1.22.3 baseline acceptance

## Target and sources

- Upstream release: MIT Kerberos 1.22.3, source archive SHA-256 `fe90af8441ad9fa9b064b8e53077cefb782a96f8a68276b031dc54af1789ff0b`.
- The detached signature verified against MIT's published key fingerprint `C4493CB739F4A89F9852CBC20CBA08575F8372DF`.
- The target is the upstream `fuzz_asn.c` in-process ASN.1 encoder/decoder harness. It calls the ASN.1 routines directly; no KDC or network listener is started.
- The initial corpus contains 72 original upstream seed files, copied byte-for-byte from the release's `src/tests/fuzzing/fuzz_asn_seed_corpus/`.

## Formal run

The first 30-minute attempt ended with exit code 70 after one libFuzzer timeout artifact was saved. That attempt is retained as diagnostic evidence and excluded from the accepted campaign. The artifact was replayed five times in fresh runs with the same per-input timeout; each replay completed in 1–2 ms. This did not reproduce the timeout, so the evidence is insufficient to report a confirmed target defect. The logs retain the original event and its triage.

A fresh 30-minute retry was then run without another build or fuzz task running concurrently. It completed 1,801 engine seconds and 1,801 wall-clock seconds, with exit code 0:

| Metric | Result |
|---|---:|
| Executions | 42,065,947 |
| Average throughput | 23,356 executions/s |
| libFuzzer `cov` / `ft` | 1,328 / 2,790 |
| New units | 1,685 |
| Peak RSS | 528 MiB |
| Initial seeds | 72 |
| Final on-disk run corpus | 401 files |
| Sanitizer/crash artifacts in accepted retry | 0 |

The counters are libFuzzer feedback counters and features, not source-line coverage or network-service metrics.

## Corpus validation

An independent read-only libFuzzer merge/replay processed all 401 final run-corpus inputs and exited 0. It retained 318 coverage-interesting files (`cov=1328`, `ft=2789`). The merged corpus is preserved as evidence; it does not replace the original seed directory or change the campaign counters.

## Limits and disposition

The result covers the upstream in-process ASN.1 routines only. It does not measure KDC readiness, Kerberos exchanges over a socket, AFLNet stability/bitmap, or service-level replay. The earlier timeout remains an unconfirmed, non-reproducing diagnostic event; the accepted no-contention retry is the formal result.



## Unified-entry direct-drive check (2026-12-09)

The newly added unified `run.sh OUTDIR DURATION_SECONDS SEED` entry was exercised with a requested duration of 3 seconds and seed 85. The locked upstream `fuzz_asn` binary completed 74,950 libFuzzer executions in 4 seconds (`cov=1306`, `ft=2640`, 532 new units, 495 MiB peak RSS), wrapper exit 0. No crash, timeout, sanitizer, or runtime-error diagnostic was emitted. Full output corpus and log are in `results/direct-drive-entry-check-20261209/`.

The accepted 1,801-second campaign in `results/formal-30m-retry-no-contention/` uses this same `fuzz_asn` production ASN.1 entry path and is reused. This is an in-process ASN.1 protocol-format component profile; it does not claim a KDC listener, wire-level Kerberos exchange, or service-level coverage. Build outputs are omitted from this package; `build.sh` recreates the locked target.

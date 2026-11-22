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


# Heimdal 7.8.0 Kerberos KDC request parser benchmark

This profile fuzzes Heimdal's in-process ASN.1 decoders for AS-REQ and TGS-REQ messages. The harness directly exercises `decode_AS_REQ` and `decode_TGS_REQ` as called by the KDC, using four request-only DER seeds from Apache Kerby 2.1.2's official codec tests. It does not start a live KDC or test network readiness. Seed provenance, source hash, build attempts, accepted results, and corpus manifests are included in this profile.

The accepted target is built with Clang 17, libFuzzer, and AddressSanitizer. Heimdal's full top-level build has an unrelated `libkrb5` link failure, so the container builds the dependency closure actually required by these decoder entry points (`roken`, `vers`, `com_err`, and generated `asn1`). Build-time leak suppression is scoped to code-generation/build commands; runtime ASan remains enabled.

The 60-second preflight passed. The accepted 30-minute formal run completed in 1,801 engine seconds with 230,773,685 executions, 1,714 new units, `cov=663`, `ft=1127`, 612 MiB peak RSS, exit 0, and no ASan/crash artifact. A separate merge/replay pass processed 361 formal corpus files and retained 291, with exit 0 and no artifact. See [`ACCEPTANCE.md`](ACCEPTANCE.md) for scope, timing, excluded partial attempts, and evidence paths.

The central automation experience remains in the aggregate experience library; this per-protocol package contains no experience-library entry.

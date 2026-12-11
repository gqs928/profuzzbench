# Heimdal 7.8.0 Kerberos KDC dispatcher benchmark

The primary profile passes each fuzz input to Heimdal's production `krb5_kdc_process_request` dispatcher with loopback peer metadata. Four request-only DER seeds come from Apache Kerby 2.1.2's official codec tests. It does not open a UDP/TCP listener and does not perform an authenticated Kerberos exchange. Seed provenance, source hash, build attempts, findings, results, and corpus manifests are included in this profile.

The target is built with Clang 17, libFuzzer, and AddressSanitizer. Heimdal's full top-level build has an unrelated `libkrb5` link failure, so the container builds the dispatcher dependency closure. Build-time leak suppression is scoped to code-generation/build commands. The dispatcher short check found a 7-byte LeakSanitizer issue in FAST request decoding; this finding is documented and retained.

The earlier accepted 30-minute ASN.1 decoder run and its corpus merge/replay remain historical component evidence; they do not cover this dispatcher path. The new 30-minute dispatcher run and final corpus replay are recorded separately in [`ACCEPTANCE.md`](ACCEPTANCE.md), including the LeakSanitizer finding and the sanitizer settings used for continued exploration.

The central automation experience remains in the aggregate experience library; this per-protocol package contains no experience-library entry.

## Standard run entry

Build the image with `./build.sh` and run `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to libFuzzer; this calls the KDC dispatcher in-process with no network listener.

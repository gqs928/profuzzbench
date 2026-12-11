# Acceptance: OpenDaylight NETCONF codec v12.0.2

## Target and scope

NETCONF base:1.0 EOM and base:1.1 chunk framing plus XML decode in `netconf-codec`. Each fuzz input uses a fresh Netty `EmbeddedChannel`; bytes are fragmented in 17-byte pieces. SSH transport, device negotiation, and session lifecycle are out of scope.

## Surviving recorded evidence

The existing batch and experience-library records report a successful Maven reactor build, a 1,801-second Jazzer campaign with 4,465,836 executions, 571 new corpus units, `cov=153` / `ft=751`, full replay of 685 physical corpus files, four framing seeds passing preflight, and a 100-run smoke. These metrics are reused from those records; the original detailed formal log and frozen corpus were not recovered into the local package.

The preserved 2026-12-05 unified-entry check ran 3 seconds: 67,400 executions, exit 0, 59,169 expected malformed-XML diagnostics filtered and counted, 949 MiB peak RSS. This confirms wrapper execution and fuzzer activity but does not replace the historical formal/replay logs.

A second recovery-harness short check on 2026-12-08 compiled the recovered fuzzer with Eclipse Compiler and ran the native Jazzer launcher for 3 seconds: 11622 executions, `cov=131` / `ft=316`, 196 new units, 1173 MiB peak RSS, exit 0, no artifact. XML parser rejection diagnostics were emitted for malformed mutations and retained in the raw log. This verifies the reconstructed harness and classpath, not the lost historical campaign corpus.

The reconstructed unified `run.sh` entry was then short-checked for 3 seconds on 2026-12-09 UTC: 13,073 executions, final `cov=131` / `ft=337`, 213 new units, 1,156 MiB peak RSS, exit 0, no artifact. The wrapper filtered and counted 3,667 malformed-XML diagnostic lines while preserving fuzzer output. Raw output and parameters are in `results/recovered-unified-entry-short-20261208/`. This is the current direct-entry short-check evidence; it does not replace the lost historical formal/replay logs.

A prior preflight found Jazzer UnsafeSanitizer conflicting with Netty shaded JCTools before decoder execution. The accepted profile sets `-Dio.netty.noUnsafe=true`; the initialization failure is not classified as a target finding.

## Package provenance

The earlier indexed archive SHA was `df4c1507fdcb30baaf759db37829c7de5cb38d0ba74ab678619df3be0e405d97`, but that ZIP, its formal run log, and 685-file frozen corpus were not found in supplied/local/GitHub sources. This is a reconstructed package from the pinned upstream source and surviving run-entry/evidence records; the new package digest replaces the unavailable archive digest in the index. See `RECOVERY-NOTE.md`.

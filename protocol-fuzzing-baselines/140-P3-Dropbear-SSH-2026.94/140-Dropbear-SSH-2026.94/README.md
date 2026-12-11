# Dropbear SSH 2026.94 Fuzz Baseline

This package records recommended-order item 140, using the official Dropbear 2026.94 source archive (`upstream/dropbear-2026.94.tar.bz2`). The archive SHA-256 is `e098034a843699200c8c977a991fff73159735bf795d5f72ef672c41a6b1ae81`.

The formal target is the upstream pre-authentication SSH fuzzer built as `fuzzer-preauth_nomaths`, with Clang 21, libFuzzer, ASan, and UBSan. Password authentication support could not be built because the environment lacks the required crypt development interface. This target covers pre-authentication packet and key-exchange paths, not a complete SSH server session. See `ACCEPTANCE.md` for findings and evidence.

No Docker image was created for this item because the Docker daemon was unavailable. The package-level `./run.sh OUTDIR DURATION_SECONDS SEED` builds a separate ordinary server if needed and runs the loopback protocol-aware SSH peer. The detached archive signature is included, but its signing key was not present locally, so signature verification could not be completed.

The package-level `./run.sh OUTDIR DURATION_SECONDS SEED` builds a separate ordinary Dropbear 2026.94 server if needed, binds it to loopback, and runs the protocol-aware SSH identification/key-exchange mutator. It does not replace the pre-authentication libFuzzer profile or its four UBSan findings.

# lighttpd HTTP/1.4.85 Fuzz Baseline

This package records recommended-order item 136, using the official lighttpd 1.4.85 release archive (`upstream/lighttpd-1.4.85.tar.xz`). The archive SHA-256 is `18de51b393bac4a6827879e1a7ff377c169e414bae92cd245091d80fc2601d13`.

The baseline uses the upstream in-process HTTP request parser fuzz target with Clang 21, libFuzzer, ASan, and UBSan. It does not start a network listener or measure full server sessions. See `ACCEPTANCE.md` for run evidence and limits. The source archive, extracted source, seeds, adapter, build logs, replay logs, seed-only 100-run smoke, and formal run log are included.

No Docker image was created for this item because the Docker daemon was unavailable.


## Standard direct-drive entry

`./run.sh OUTDIR DURATION_SECONDS SEED` starts the packaged server on loopback TCP, runs the existing deterministic mutational HTTP client for the requested time, and records request/response evidence. The seed is passed to the mutator so runs are reproducible.

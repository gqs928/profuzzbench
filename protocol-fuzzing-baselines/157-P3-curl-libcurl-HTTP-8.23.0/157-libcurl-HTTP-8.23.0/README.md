# libcurl HTTP 8.23.0 Fuzz Baseline

Recommended-order item 157. The source archive hash and verified signing-key fingerprint are recorded in `source-lock.json`; initial seed hashes are in `seeds-manifest.json`.

The harness uses a per-input loopback peer to feed HTTP response streams to libcurl's cleartext HTTP client. It does not cover TLS or multi-session state. Build with `bash fuzz/build.sh`; formal, replay, smoke, and preflight evidence is under `results/`. See `ACCEPTANCE.md` for the recorded run.

No Docker image or container was created; the Docker daemon was unavailable.

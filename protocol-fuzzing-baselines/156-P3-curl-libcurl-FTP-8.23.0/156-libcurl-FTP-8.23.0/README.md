# libcurl FTP 8.23.0 Fuzz Baseline

Recommended-order item 156. The source archive hash and verified signing-key fingerprint are recorded in `source-lock.json`; initial seed hashes are in `seeds-manifest.json`.

The harness uses a per-input loopback FTP peer to exercise libcurl's control and passive-data paths. It does not represent an external FTP server or TLS session. Build with `bash fuzz/build.sh`; formal, replay, smoke, and preflight evidence is under `results/`. See `ACCEPTANCE.md` for the recorded run.

No Docker image or container was created; the Docker daemon was unavailable.

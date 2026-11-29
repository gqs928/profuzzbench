# libcurl SMTP 8.23.0 Fuzz Baseline

Recommended-order item 159. The source archive hash and verified signing-key fingerprint are recorded in `source-lock.json`; initial seed hashes are in `seeds-manifest.json`.

The harness uses a per-input scripted ESMTP loopback peer to exercise greeting, envelope, DATA, and reply handling. It does not represent an external SMTP service, TLS session, or multi-session state. Build with `bash fuzz/build.sh`; formal, replay, smoke, and preflight evidence is under `results/`. See `ACCEPTANCE.md` for the recorded run.

No Docker image or container was created; the Docker daemon was unavailable.

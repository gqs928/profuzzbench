# Open5GS Diameter/S6a direct TCP drive acceptance

## Target and relation to the existing baseline

- Target: Open5GS v2.8.0 Diameter/S6a parser and dictionary integration, with the pinned freeDiameter r1.5.0 dependency.
- Existing parser-only formal acceptance remains at `results/formal-30m/`; it ran 1,805 engine seconds, recorded 517 crash events from the reproducible UBSan null-dictionary finding, and exited 77. It did not include a TCP peer path.
- The new harness sends every fuzzer input over a loopback TCP connection to an in-process Diameter peer thread. The server thread passes the received frame into the existing Open5GS/freeDiameter `fd_msg_parse_buffer` and `fd_msg_parse_dict` path and returns its parser result to the client.
- This profile tests Diameter/TCP ingress to the parser. It does not claim peer CER/CEA negotiation, TLS/SCTP, MME/HSS application transactions, or full 5G attachment.

## Build provenance

- Base image: Ubuntu 24.04 OCI index `sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289`, fetched from `dockerproxy.net` after Docker Hub refused connections. The digest was verified from the registry response before build; the Dockerfile locks this same digest.
- Open5GS and freeDiameter source versions/commits remain those in `UPSTREAM.txt`.
- Build-only Prometheus subproject at the pinned current `open5gs` branch commit is vendored to make the Meson build independent of transient GitHub clone failures; it is outside the target parser path and its archive hash is recorded in `UPSTREAM.txt`.
- Build attempts and the final image build are recorded under `results/build-attempt-21.log` through `results/build-attempt-27.log`.

## Short drive check

- Evidence: `results/tcp-preflight-5s-recover-20261206/`.
- Fuzzer requested 5 seconds and completed 6 seconds, exit code 0. It processed 76,693 inputs at about 12,782 executions/second; reached `cov=1122`, `ft=3593`, and added 156 corpus inputs.
- TCP peer counters: 76,693 accepted connections and 76,693 parsed frames; 68,689 framing rejects, 761 dictionary accepts, and 7,243 dictionary rejects. Representative CER, ULR, and ULA seeds were delivered through TCP and received parser responses.
- UBSan reported the existing null `dict_object` access at `freeDiameter/libfdproto/dictionary.c:685`; `halt_on_error=0` allowed this short check to continue and report its actual outcome. It is not a crash-free pass.
- The initial halt-on-error short attempt and incompatible fork-mode attempt are retained separately as diagnostics; neither is counted as a pass.

## Formal direct-drive campaign

- Evidence: `results/tcp-formal-30m-rerun-20261206/`; the earlier run in `results/tcp-formal-30m-20261206/` ended early after the driver treated an interrupted `connect()` as fatal and is retained as a failed attempt.
- Requested duration: 1,800 seconds; libFuzzer recorded 1,801 seconds. Host wrapper elapsed 1,801.893 seconds, from 2026-12-06 10:24:48.246378944 UTC to 10:54:50.139037398 UTC.
- Result: 8,951,283 executions (about 4,970 exec/s), `cov=1142`, `ft=5394`, 535 new corpus units, peak RSS 583 MiB; fuzzer/container exit code 0.
- TCP peer counters: 8,951,283 accepted connections and 8,951,283 frames parsed; 7,625,203 framing rejects, 385,632 dictionary accepts, 940,448 dictionary rejects. There were no client connection errors.
- One UBSan report identifies the existing null `dict_object` access at freeDiameter `libfdproto/dictionary.c:685`; UBSan recovery was enabled so the fixed-duration campaign could continue. The finding and reproducer remain intact. This is a completed direct-drive campaign with a known finding, not a clean or crash-free pass.
- This run is needed because the earlier 1,805-second parser-only result did not exercise TCP ingress. It supplements rather than replaces that result.

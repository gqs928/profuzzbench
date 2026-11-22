# Acceptance and evidence

## Build and preflight

The pinned build used `ubuntu:24.04@sha256:9c7f200c07e3d4a03e7249d2c16bf66a51120fb876aa2242cf31451412543289`, Ubuntu Clang 18.1.3, and the package lock under `results/build-metadata/`. The daemon itself and the libFuzzer/replay harness both built. Build attempts 2–4 are retained to show the build corrections and final successful image.

The 5-second preflight requested 5 seconds and executed 375,915 cases in 6 engine seconds (host wrapper 6.386 seconds), `cov=209`, `ft=1053`, 278 MB peak RSS, and exit 0. The fresh-process preflight replay checked 47 inputs: 33 accepted, 14 rejected, and zero infrastructure errors.

## Formal campaign

- Requested: 1,800 seconds; measured host wrapper: 1,801.456542 seconds.
- Seed: `20261121`; one CPU, 3 GB memory, network disabled; crash-ignore disabled.
- libFuzzer: 118,994,251 executions in 1,801 engine seconds; average 66,071 executions/s; `cov=212`, `ft=1209`, 175 new units, peak RSS 356 MB; fuzzer exit 0.
- No ASan/UBSan diagnostic and no crash artifact.
- The final corpus was replayed in a fresh process: 61/61 inputs completed, 40 packet-accepted, 21 packet-rejected, zero infrastructure errors, replay exit 0.

`cov`/`ft` are libFuzzer feedback counters, not source line coverage. “Accepted” means `read_packet()` returned a packet at this harness seam; it does not mean a complete TACACS+ request or authentication exchange succeeded.

## Seed and harness boundaries

Input is one complete TACACS+ wire frame per testcase. The harness writes the bytes to a local Unix stream socket and invokes the exact upstream `read_packet()` function. The source read timeout is changed only for harness execution so an incomplete header/body does not hold a worker for the daemon's 180-second timeout.

The harness does not run a network listener, TLS, configuration parsing, host-key lookup beyond the deterministic synthetic key, response generation, or auth/authz/acct state machines. It is a packet framing and decrypt benchmark, not an end-to-end server benchmark.

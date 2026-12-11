# Direct-drive acceptance: gRPC-Java 1.85.1

Date: 2026-12-07.

## Gate and formal run

- Baseline corpus: 35 seed files. The 2026-12-07 short gate completed 357 fuzz executions in 11 seconds; final counters showed 357 HTTP/2 TCP connections, 357 service calls, 357 target parser calls, and 0 socket errors.
- Formal direct-drive run: requested 1,800 seconds; observed 1,801 seconds; Jazzer exit code 0; 63,539 executions; `cov=6640`, `ft=11993`; in-memory corpus 318 entries / 10,103 bytes; peak Jazzer RSS 749 MiB.
- Formal final counters: 63,539 connections, 63,539 service calls, 63,539 target parser calls, 0 socket errors.
- Persisted corpus fresh-process replay: 316 files, 316 connections, 316 service calls, 316 target parser calls, 0 socket errors.
- Crash/artifact directory is empty. No sanitizer finding or timeout finding was produced.

## Diagnostics

The target logs expected warnings when mutated metadata contains the HTTP/1 hop-by-hop `Connection` name. gRPC-Java prints `RuntimeException: exception to show backtrace` from `Metadata.Key.validateName`; this is a warning stack trace, not an uncaught fuzz failure. The run also emits JDK native-access warnings from shaded Netty. Neither generated a Jazzer artifact or a nonzero exit.

## Existing evidence relationship

The pre-existing 1,801-second in-process parser run remains valid evidence for that parser profile. It did not include the new TCP/HTTP/2 path, so it does not replace this formal direct-drive run. Both evidence sets are retained separately.


## Package-level entry check (2026-12-11)

`./run.sh OUTDIR DURATION_SECONDS SEED` delegates to the existing direct HTTP/2 runner. The 2-second wrapper check completed in 5 seconds: 36 HTTP/2 TCP connections, 36 service calls, 36 target metadata parser calls, and 0 socket errors. Fresh-process replay completed 35 corpus inputs with 35 parser calls and 0 socket errors. This run used Java 25's `jdk.compiler` module because this image has no `javac` executable; `direct-tcp/build.sh` supports that compiler-module path. The earlier 1,801-second direct formal remains the applicable formal evidence.

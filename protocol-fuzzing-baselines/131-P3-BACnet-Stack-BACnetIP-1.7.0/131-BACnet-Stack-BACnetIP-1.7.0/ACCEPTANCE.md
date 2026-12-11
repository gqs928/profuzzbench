# BACnet Stack 1.7.0 acceptance

## Source and build

The locked source is the complete official 1.7.0 release archive with SHA-256
`9ebd5db0f1850be575849011e50c8a9750d2827a1e40cba89836c006d12e2629`. The
older archive with SHA-256 `f333c6e18a742fd981566b8cf8d4c99c2458ff4d78e4ca1f3e415bcddd91c251`
is truncated and was not used. The upstream libFuzzer target was built with
Clang 21 and AddressSanitizer; a narrow Device-hook compatibility patch is
included. See `source/PROVENANCE.txt`, `results/BUILD-LOCK.txt`, and
`patches/fuzz-libfuzzer-device-stubs.patch`.

## Runs and replay

The 60-second preflight completed 3,693,356 executions in 61 seconds at
60,546 exec/s, added 3,885 corpus units, and peaked at 522 MiB RSS. The formal
run completed 56,230,681 executions in 1,801 seconds at 31,221 exec/s, added
5,832 corpus units, and peaked at 549 MiB RSS. Both logs ended normally and
contain no AddressSanitizer finding. LeakSanitizer was disabled with
`ASAN_OPTIONS=detect_leaks=0` because the first 100-iteration diagnostic
finished fuzzing but failed during LSan shutdown in this runner. That
diagnostic and its artifact are retained under
`results/diagnostic-100-runs/`.

The final formal corpus contains 935 files. `results/replay-final-corpus.log`
records successful execution of 939 corpus units with no crash and no new
units. LibFuzzer's function coverage report records 234 covered functions and
2,010 uncovered functions; the detailed report is retained in that log. The
post-run 25-iteration smoke completed without a sanitizer finding and peaked
at 36 MiB RSS.

## Scope and limitations

The upstream harness directly invokes NPDU/APDU processing in process. It
does not start a UDP listener and does not include BVLC/IP framing or network
readiness. The upstream documentation also warns that target state is not
reinitialized between libFuzzer inputs. These results therefore measure the
in-process parser and service-handler path only; they are not comparable to a
network-server or state-resetting process benchmark. Function coverage is
reported as libFuzzer harness coverage, with uncovered functions listed in
the replay log. No network-state coverage claim is made.

The initial corpus is three locally authored probes, not an upstream corpus;
hashes are in `seeds/SHA256SUMS.txt`. The formal run's mutated corpus and crash
directory are under `results/formal-30m/`.


## Direct UDP supplement

The original results above remain the in-process NPDU/APDU profile. A separate loopback BACnet/IP UDP formal campaign and full final-corpus replay are recorded in `ACCEPTANCE-DIRECT-UDP.md`; this new evidence covers the production BIP receive/BVLC decode ingress and router/service-handler path. The historical LeakSanitizer shutdown diagnostic remains separately retained and is not an AddressSanitizer finding from the direct run.

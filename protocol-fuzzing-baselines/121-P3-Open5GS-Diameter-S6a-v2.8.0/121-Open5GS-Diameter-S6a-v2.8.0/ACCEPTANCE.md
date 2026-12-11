# Open5GS Diameter/S6a fuzz baseline acceptance

## Target and scope

- Recommendation order: 121.
- Target: Open5GS v2.8.0 S6a Diameter parser and dictionary integration, using the release-pinned freeDiameter r1.5.0 dependency.
- Source commits: Open5GS `157f611a530e292e40ec50f9d23f0ef5d4fcd6a6`; freeDiameter `539ca5f2ded19413b756544ef8538755e9792877`. Archive hashes are in `UPSTREAM.txt`.
- The harness initializes Open5GS core support and freeDiameter, loads the pinned Diameter dictionary extensions and Open5GS S6a dictionary, then parses one Diameter frame per input (maximum 65,535 bytes).
- Included: Diameter framing and S6a command/AVP dictionary decoding. Excluded: listener, peer negotiation, TCP/TLS/SCTP transport, MME/HSS callbacks, session/routing state, and other 5G network functions.
- Seeds: 21 synthetic RFC 6733 / 3GPP TS 29.272-shaped messages and explicit framing/AVP-boundary negatives. They are not packet captures; `seeds/SEED-MANIFEST.tsv` records each construction basis and hash.

## Formal campaign

- Requested duration: 1,800 seconds. libFuzzer recorded 1,805 seconds; host wrapper elapsed 1,806.283 seconds (2026-11-21 12:19:59.862337505–12:50:06.145607171 UTC).
- Engine: LLVM libFuzzer with ASan and UBSan, fixed seed 121, one serial fork worker (`-fork=1`) and `-ignore_crashes=1` so the campaign could continue after the independently reproduced known finding.
- Result: 33,740,823 executions (about 18,693 exec/s), `cov=3327`, `ft=5252`, and 192 final corpus files. `cov`/`ft` are libFuzzer feedback counters, not source line coverage.
- The engine recorded 517 crash events and saved 484 distinct input artifacts. All formal-log UBSan diagnostics name the same null `dict_object` access at `libfdproto/dictionary.c:685`; no timeout or OOM event was reported. Because the known sanitizer finding was ignored only to continue the fixed-duration run, the fuzzer and container returned 77. This is not a crash-free pass.
- Final-corpus replay completed with exit code 0 for all 192 inputs: 24 framing rejects, 52 dictionary-accepted messages, and 116 dictionary rejects. The standalone reproducer is separately confirmed in `findings/CRASH-001.md` and `results/crash-reproduction.log`.

## Conclusion and evidence

The requested-duration baseline is complete and contains a reproducible UBSan finding in the parser dependency. It does not establish security severity or remote exploitability. Preserve the upstream behavior and report the finding; do not apply an unrecorded target patch.

The source archive, instrumented source tree, Dockerfile, campaign scripts, initial seeds, formal logs, final corpus, crash artifacts, reproduction evidence, and toolchain lock are included in the delivery archive. Central automation-framework lessons are maintained in the parent `基准化经验库.md`, not duplicated inside this protocol package.

## Direct TCP entry supplement

The parser-only profile above is supplemented by `TCP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md` and `run-tcp-campaign.sh`. That profile sends fuzzer inputs over loopback TCP into the same Open5GS/freeDiameter parser and dictionary implementation. Its 1,801-second direct-drive campaign completed with exit code 0 and one reported instance of the known UBSan null-dictionary finding; it does not claim peer CER/CEA negotiation or application-level MME/HSS transactions. Keep its evidence separate from the parser-only formal campaign.


## Unified package entry (2026-12-11)

The package-root `./run.sh OUTDIR DURATION_SECONDS SEED` now delegates to the real loopback TCP profile in `run-tcp-campaign.sh`; it no longer selects the parser-only campaign as the default package entry. The parser-only runner remains available as `run-parser-only.sh`. Its two-second short check completed in three seconds with exit code 0: 34,044 executions, `cov=1125`, `ft=3590`, 77 new units, and peak RSS 128 MiB. The TCP peer accepted and parsed all 34,044 frames; 30,344 were framing rejects, 746 dictionary accepts, and 2,954 dictionary rejects. UBSan reported the known null `dict_object` access at freeDiameter `dictionary.c:685` once; the run is therefore not a clean/no-finding pass. The log also reports an external-symbolizer path warning, with no ASan crash marker and no artifact. Evidence is in `results/unified-entry-short-20261211-root/`. The existing 1,801-second direct TCP formal campaign applies to this same path and remains reused.

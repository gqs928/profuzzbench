# #108 SSDB native protocol acceptance

- Official source lock: release tag `1.9.9`, commit `3e556e4bf4cee96d2577e3c3002f00c540e4ba10`, source archive hash, build lock, and runtime libraries are recorded. The upstream runtime version string remains `1.9.8`; it is disclosed rather than treated as the release identity.
- AFLNet's patch stack applied with zero fuzz. The parser test covers length-delimited blocks, embedded LF bytes, blank/empty input, and response states.
- The passing 60-second preflight measured 60.059 seconds, with 118 executions, 12 paths, 100% reported stability, zero crash/hang, all 12 seed and queue samples replayed without failures, smoke passed, and the listener closed.
- The formal AFLNet timer measured 1,800.228 seconds; shutdown took 0.258 seconds and AFLNet exited 0. The final statistics were 2,229 executions, 12 response-state paths, 9 cycles, 100% stability, zero variable paths, zero unique crashes, and zero unique hangs.
- The 2,255 reset-hook events all succeeded (median 181 ms, p95 259 ms, max 359 ms). All 12 initial seeds and all 12 final queue items replayed without tool failures. Replay outcomes were 10 responses and 2 timeouts; the target remained alive after every sample.
- Version, SET/GET, embedded-LF, delete/missing-key smoke checks passed both before and after the campaign. Seed hashes passed and `listener-shutdown.txt` confirms the listener closed.
- `bitmap_cvg=0%` is AFLNet engine feedback for this black-box profile; it is not a source-coverage measurement.
- Diagnostic history is preserved: earlier config/seed preflight failures, one patch-registration preflight failure, and formal attempt 1 (51.799 seconds, AFLNet exit 1 after a zero-request-region parser abort) are not counted as campaign results. Formal attempt 2 is the accepted run.
- Final ZIP CRC, internal SHA-256 manifest, and external SHA-256 sidecar passed after adding `CLEANUP.txt` and removing the exact SSDB image IDs plus inactive build cache.

# Diagnostic monitor run r1

This was a diagnostic run stopped before its requested 1,800 seconds because monitor SIGSEGV candidates appeared early. It is not a formal acceptance result.

- fuzzer_exit_status=0; active_seconds=180
- AFLNet: 254 executions, 12 paths, 4 monitor crash candidates, 0 hangs.
- Recovery script restarted the local server 4 times.
- Replayed 4 candidates three times each (12 trials): 0 connection failures, 0 post-test SSH outages, 0 reproduced candidates. All remained unconfirmed.
- The current check window was shorter than the configured AFLNet testcase timeout (`-t 15000+`), so the following formal run aligns the health check window to that existing timeout. The target version, input corpus, fuzz settings, 1,800-second duration, and crash/hang acceptance counts remain unchanged.

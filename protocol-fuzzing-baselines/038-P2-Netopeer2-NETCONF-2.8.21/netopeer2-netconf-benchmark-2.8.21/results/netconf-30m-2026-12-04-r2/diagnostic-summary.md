# Diagnostic monitor run r2

This was a diagnostic run stopped before its requested 1,800 seconds because monitor SIGSEGV candidates appeared early. It is not a formal acceptance result.

- fuzzer_exit_status=0; active_seconds=120
- AFLNet: 189 executions, 7 paths, 3 monitor crash candidates, 0 hangs.
- Recovery script restarted the local server 3 times.
- Replayed 3 candidates three times each (9 trials): 0 connection failures, 0 post-test SSH outages, 0 reproduced candidates. All remained unconfirmed.
- The current check window was shorter than the configured AFLNet testcase timeout (`-t 15000+`), so the following formal run aligns the health check window to that existing timeout. The target version, input corpus, fuzz settings, 1,800-second duration, and crash/hang acceptance counts remain unchanged.

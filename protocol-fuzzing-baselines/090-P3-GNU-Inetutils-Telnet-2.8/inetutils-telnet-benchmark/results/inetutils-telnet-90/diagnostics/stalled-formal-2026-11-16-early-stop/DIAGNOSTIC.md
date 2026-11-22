# Excluded formal attempt — 2026-11-16

This attempt is retained for diagnosis and excluded from baseline metrics. It
started at 2026-11-16T14:01:38Z. AFLNet stopped refreshing `fuzzer_stats` after
about 6 minutes (`execs_done=1753`, `paths_total=108`, `paths_found=100`) and no
new queue entries appeared after 14:08Z, while the AFLNet process remained
CPU-bound until the container was stopped at 14:22:54Z. Docker exited it with
137 after graceful termination did not complete; this is not a target crash.

The Telnet response-state parser in the original patch was independently
reproduced to loop forever on a one-byte response containing only `0xff`
(IAC). This is consistent with the observed fuzzer hot loop, but the exact
response bytes from the stalled AFLNet testcase were not captured, so the
causal link is not claimed as proven. The reproducer source, original patch,
test, Dockerfile, runner, fuzzer stats, current input, queue inventory, process
snapshot, container inspection and output are preserved here and in the parent
diagnostics directory.

The parser now assigns a state to a final isolated IAC and advances one byte;
the regression test runs with a five-second timeout during the rebuilt image.
Only the separate `inetutils-telnet-90-fixed` campaign can qualify as formal
results.

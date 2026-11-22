# Attempt 2: default libFuzzer RSS limit stopped the campaign early

- Requested campaign duration: 1,800 seconds; measured elapsed: 1,130.862 seconds.
- Atheris/libFuzzer exited 71 with `libFuzzer: out-of-memory (used: 2049Mb; limit: 2048Mb)`. The process did not reach the configured Docker cgroup limit of 4 GiB.
- The single `oom-*` artifact replayed in-process with no exception; all 133 saved corpus inputs also replayed with zero failures.
- This is an incomplete attempt, not a 30-minute completed baseline. It is retained as evidence of the upstream libFuzzer default RSS watchdog; the next attempt will set an explicit 3,500 MiB libFuzzer limit within the existing 4 GiB container limit.

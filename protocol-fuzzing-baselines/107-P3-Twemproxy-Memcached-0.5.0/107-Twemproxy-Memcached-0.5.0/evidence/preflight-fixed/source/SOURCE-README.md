# Locked sources for Twemproxy #107

Target release: official Twitter Twemproxy tag 0.5.0. The container fetches the tag, checks out its exact commit, archives those exact Git objects, and records the source commit and build inputs in `BUILD-LOCK.txt`.

AFLNet base: ProFuzzBench snapshot commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`. The profile includes the Memcached ASCII parser, parser test, and small lifecycle/timer patches. `SHA256SUMS` covers all adapter source files and patches.

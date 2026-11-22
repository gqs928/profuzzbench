# #108 SSDB native protocol baseline

Target: the official SSDB 1.9.9 release tag (commit `3e556e4bf4cee96d2577e3c3002f00c540e4ba10`, latest on the upstream Releases page checked 2026-11-18). Upstream's `src/version.h` and top-level `version` file still contain `1.9.8`, so the built binary's `--help` output reports `ssdb-server 1.9.8`; the benchmark identifies the source by the verified 1.9.9 release tag and records both values. The service listens only on loopback TCP/8888. Its native request protocol is a sequence of length-prefixed blocks ending with a blank line. Values are length-delimited and may contain LF bytes; packet boundaries therefore cannot be found by splitting on newline alone.

The deterministic corpus covers version/info, key-value set/get/delete/increment, hash and sorted-set operations, queue operations, a value containing an embedded newline, malformed length, and a truncated block. Each testcase starts SSDB with a fresh isolated data directory. AFLNet uses the custom SSDB block parser and black-box response-state feedback; no SSDB source coverage is claimed.

SSDB mutations can reduce to only a blank-line separator, which is not a complete request region. The AFLNet integration now skips message-history updates for zero-region inputs and still submits the testcase to the server; a parser regression test covers both a blank line and an empty buffer.

The profile is loopback-only inside a network-isolated Docker container. The formal run defaults to 1,800 seconds, then replays every queue and crash sample against fresh service state, repeats the protocol smoke checks, validates the seed hashes, and confirms shutdown. Per-protocol evidence is packaged independently; framework lessons remain in the central experience library.

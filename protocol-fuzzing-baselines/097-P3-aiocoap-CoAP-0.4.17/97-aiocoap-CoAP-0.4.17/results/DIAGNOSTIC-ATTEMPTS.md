# aiocoap diagnostic attempts (not formal baseline results)

- `aiocoap-97-preflight/` exited 77 when an invalid UTF-8 sequence in a text-valued CoAP option escaped from `Message.decode` as `UnicodeDecodeError`. The fuzz target was narrowed to treat this exact built-in decoding error as a rejected wire-format input, while preserving fail-fast behavior for unrelated exceptions.
- `aiocoap-97-preflight-fixed/` completed its short run with 531,469 executions and 741 MiB peak RSS. Eight seeds passed, and its 99-input corpus replay had zero failures. Its earlier per-file subprocess replay mode took 174.162 seconds; the final single-interpreter replay mode reduced later corpus replay to milliseconds.
- `aiocoap-97-smoke-final/` and `aiocoap-97-smoke-rss3500/` passed final-image smoke runs with zero seed, corpus, or artifact replay failures.
- `aiocoap-97-interrupted-attempt-1/` and `aiocoap-97-attempt-2-default-rss-limit/` are described in `ACCEPTANCE.md`; neither is counted as a completed baseline.

These records are retained to show harness corrections and excluded rounds; they are separate from the accepted formal campaign in `aiocoap-97-formal/`.

# Initial queue replay attempt (diagnostic only)

This first replay used the initial helper and did not pass its own acceptance check: it reported 350/357 connected even though inetd stayed alive. The helper used a short connection timeout and a single nonblocking `send`, and it grouped connect/send/receive errors together, so this output cannot distinguish a target rejection from replay-helper transport behavior or prove that each payload was fully transmitted. It is retained for traceability only.

The corrected helper is `../../../../replay.py`; the authoritative replay is `../../queue-replay-final.json` with its server log. It records connection, full-send, target-liveness, and errors separately and retries transient connection failures. All 357 queued samples connected, were fully sent, and left inetd alive in that run.

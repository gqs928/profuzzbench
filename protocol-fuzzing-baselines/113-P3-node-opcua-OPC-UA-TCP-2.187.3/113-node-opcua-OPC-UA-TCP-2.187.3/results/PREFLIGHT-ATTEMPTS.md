# Preflight attempt record

- The first replay found 33 service streams using stale upstream SecureChannel sequence numbers; the generator was corrected to reset OPN/MSG sequence numbers to 1→2.
- The next replay exposed a target-specific ChannelId mismatch (source corpus 1; pinned server OPN response 2). The seed generator now uses the observed target ChannelId=2 and TokenId=1.
- An all-at-once socket replay still produced ERR because it did not match AFLNet's per-UACP-frame send/response loop. The final replay helper follows AFLNet's `send_over_network`: send one frame, collect its response, then send the next. The official preflight at `preflight-60s/` passed all 38 seeds and its 60-second mutation check exited normally.
- An intermediate helper syntax error was caught before any campaign; it was fixed and no result from that attempt was used.

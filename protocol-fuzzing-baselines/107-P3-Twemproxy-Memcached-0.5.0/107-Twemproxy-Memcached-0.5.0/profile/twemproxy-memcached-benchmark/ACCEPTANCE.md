# #107 Twemproxy Memcached ASCII baseline acceptance

## Required evidence

- Verify the official `0.5.0` tag and source commit; record compiler/package locks and all runtime dependencies.
- Compile and run the AFLNet Memcached parser test; regenerate deterministic seeds and verify their SHA-256 manifest.
- Pass pre-campaign proxy/backend startup, protocol smoke, and fresh-process seed replay.
- Complete one 1,800-second response-state AFLNet campaign; retain the mutation timer anchor, stop reason, shutdown time, and engine exit code.
- Replay every final queue and crash input in fresh proxy/backend processes; distinguish responses, EOF, timeout, and process/sanitizer failures.
- Pass post-campaign smoke, confirm listeners close, verify ZIP CRC and SHA-256, update the matrix and central experience library, then remove only this campaign's Docker image and containers.

## Interpretation and limits

The feedback is black-box Memcached response-state feedback. It does not report Twemproxy source coverage. A proxy response error, backend EOF, timeout, or fuzzer hang candidate is not by itself a confirmed proxy crash. The profile measures one proxy pool and one Memcached backend; it does not test sharding or failover.

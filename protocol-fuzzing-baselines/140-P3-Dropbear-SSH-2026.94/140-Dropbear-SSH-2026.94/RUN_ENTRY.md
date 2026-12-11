# Direct SSH service path

`fuzz/direct_ssh_session_smoke.py` uses Paramiko as the client peer and opens real TCP sessions to Dropbear 2026.94. It varies supported key-exchange, host-key, and cipher preferences, then completes SSH identification and key exchange. It requires Python Paramiko 4.x (available in this environment).

The official server source is built separately from the sanitizer/libFuzzer target. Run `fuzz/build_direct_server.sh EMPTY_BUILD_DIRECTORY`; password authentication is disabled because `crypt()` development support is unavailable, while the short check completes key exchange before authentication. The server should listen only on loopback, for example:

```sh
dropbear -E -p 127.0.0.1:2222 -r HOST_KEY -P PID_FILE
python3 fuzz/direct_ssh_session_smoke.py \
  --host 127.0.0.1 --port 2222 --seconds 5 --seed 123 \
  --log results/direct-ssh-preflight/events.jsonl
```

Short-check evidence (2026-12-07): 98/98 TCP connections completed SSH identification and key exchange in five seconds; 0 timeout, socket, or handshake errors. The SSH CLI also reached the expected public-key authentication rejection after key exchange. Evidence: `results/direct-ssh-preflight-5s-20261207/paramiko-r2.jsonl.summary.json`, `results/direct-server-configure.log`, and `results/direct-server-build.log`.

The prior in-process pre-authentication libFuzzer run remains a separate result and retains its four documented UBSan findings. It does not represent network server throughput. A new 30-minute service-path run is required because the old formal target did not use a TCP peer.

## Completed service-path formal run

2026-12-07 loopback run: 1,800 seconds, 34,712 connections, 34,711 completed identification and KEX, 0 timeouts, 0 socket errors, and one recorded SSH protocol banner exception. See `results/direct-ssh-formal-30m-20261207/`. The server was stopped after the run. Keep the one error visible in reports.

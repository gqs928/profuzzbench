# Direct SSH server protocol-input path

The upstream `tests/fuzz/ssh_server_fuzzer` harness acts as an SSH peer. For each input it writes raw SSH peer bytes to one end of a UNIX `socketpair`, passes the opposite fd to `ssh_bind_accept_fd`, and exercises libssh server key exchange, packet handling, authentication callbacks, and session-channel state through the production event loop. This satisfies parser/state-machine direct-input scope without claiming an external TCP daemon path.

The existing 60-second short run and 1,801-second formal run use this exact upstream target and socketpair path. Results, source identity, logs, and corpora are in `results/libssh-server-preflight-60s/` and `results/libssh-server-30m/`. The formal result is reusable for this same implementation path; no duplicate formal campaign is needed.

## Scope boundary

The target processes SSH wire-format input through libssh's server code, but does not bind a TCP listener, perform an end-to-end external client handshake, or test OS daemon configuration. Coverage values are libFuzzer counters, not source line coverage.

# Direct TLS service entry

Build a separate ordinary wolfSSL server from the official 5.9.4 source archive in an empty ASCII directory:

```sh
./fuzz/build_direct_server.sh /tmp/wolfssl-142-direct-build
```

Run a short check or a 30-minute service-path campaign:

```sh
./fuzz/run_direct_tls.sh "$PWD/results/direct-tls-preflight" 5
./fuzz/run_direct_tls.sh "$PWD/results/direct-tls-formal" 1800
```

The service binds only to `127.0.0.1`. The wrapper first verifies a real TLS 1.2 handshake, then sends mutated captured ClientHello records over TCP into wolfSSL's `wolfSSL_accept()` implementation. It records client response/error counts and server connection/handshake/rejection counts, then stops the server. `SIGPIPE` is ignored so a peer closing during a malformed handshake does not terminate the server.

Set `WOLFSSL_DIRECT_BUILD` to use another built server directory and `WOLFSSL_DIRECT_PORT` to select a free loopback port. This service binary is not coverage or sanitizer instrumented; the existing in-process memory callback fuzzer remains a separate evidence profile.

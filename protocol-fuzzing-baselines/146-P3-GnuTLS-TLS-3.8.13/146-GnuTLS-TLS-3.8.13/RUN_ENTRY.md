# Direct TLS service entry

Build an ordinary GnuTLS 3.8.13 TLS server from the preserved official GnuTLS and Nettle archives:

```sh
./fuzz/build_direct_server.sh /tmp/gnutls-146-direct-build
```

Run a short check or the service-path formal campaign:

```sh
./fuzz/run_direct_tls.sh "$PWD/results/direct-tls-preflight" 5
./fuzz/run_direct_tls.sh "$PWD/results/direct-tls-formal" 1800
```

The wrapper binds only to `127.0.0.1`, completes a valid TLS 1.3 handshake, captures TLS 1.3 ClientHello records, mutates their body bytes, and sends them to GnuTLS over TCP. It saves request/response/error counts and server connection/handshake counts, then validates server exit and evidence before succeeding.

Set `GNUTLS_DIRECT_BUILD` to use a different build directory and `GNUTLS_DIRECT_PORT` to select a free loopback port. The ordinary service has no sanitizer or source coverage feedback. Existing in-process libFuzzer and Nettle UBSan results remain separate.

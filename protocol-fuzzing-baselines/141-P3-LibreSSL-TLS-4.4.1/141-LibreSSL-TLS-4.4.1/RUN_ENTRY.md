# Direct TLS service entry

Build LibreSSL 4.4.1 as a standalone loopback TLS server in an empty ASCII path:

```sh
./fuzz/build_direct_server.sh /tmp/libressl-141-direct-build
```

Run a five-second short check or a longer service-path campaign:

```sh
./fuzz/run_direct_tls.sh "$PWD/results/direct-tls-preflight" 5
./fuzz/run_direct_tls.sh "$PWD/results/direct-tls-formal" 1800
```

The server binds only to `127.0.0.1`. The entry first confirms a real TLS 1.2 handshake, then mutates captured ClientHello records and sends each over TCP to LibreSSL's server-side `SSL_accept()` implementation. It saves the TLS handshake result, per-run fuzz summary, and server counters in the requested output directory, and terminates the child server on completion or interruption.

Set `LIBRESSL_DIRECT_BUILD` to reuse another build directory and `LIBRESSL_DIRECT_PORT` to select a free loopback port. The service binary is a separate ordinary build without ASan/UBSan or coverage instrumentation; retain the existing instrumented memory-BIO result as a separate profile.

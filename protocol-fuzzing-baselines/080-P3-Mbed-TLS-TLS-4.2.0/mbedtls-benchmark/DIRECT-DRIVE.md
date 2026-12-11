# Direct TLS server protocol-input path

The upstream `programs/fuzz/fuzz_server.c` target receives each mutated TLS peer byte sequence through its fuzz BIO and calls `mbedtls_ssl_handshake` on the server-side context. Successful handshakes proceed through `mbedtls_ssl_read`. The saved 60-second preflight and 1,801-second formal campaign exercise this same production parser/state-machine path.

This component profile does not start a TCP listener or claim an external client/server exchange. Retain the symbolizer warning in the acceptance record; the run had no ASan report or crash artifact.

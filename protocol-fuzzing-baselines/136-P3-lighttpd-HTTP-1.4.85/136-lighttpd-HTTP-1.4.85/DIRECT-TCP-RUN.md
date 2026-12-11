# lighttpd loopback TCP direct-drive entry

`direct_tcp_fuzz.py` sends mutated HTTP/1 request bytes from the existing seed corpus to the packaged lighttpd 1.4.85 server over `127.0.0.1`. The first byte in each parser seed is the in-process parser's options byte; the network driver strips it and sends only the remaining request bytes. The server listens on port 18080 by default, serves the package's temporary `results/direct-tcp-runtime/www`, and is terminated by the driver on exit.

Short check:

```sh
python3 direct_tcp_fuzz.py --duration 10 --max-inputs 100 --log results/direct-tcp-short.log
```

Thirty-minute campaign:

```sh
python3 direct_tcp_fuzz.py --duration 1800 --log results/direct-tcp-formal.log
```

The driver reports request count, request bytes, HTTP responses, and client I/O errors. Server startup, protocol rejects, and shutdown are kept in `results/direct-tcp-runtime/server-error.log`. This is a loopback TCP HTTP/1 service-path baseline using a deterministic mutational client. It does not claim internet-facing listener coverage, concurrency, TLS, or libFuzzer coverage-guided feedback through the separate process.

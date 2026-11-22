# Preflight diagnostics — libwebsockets 5.0.0

## Numeric-address bind path

The first startup used the test-server option `-i 127.0.0.1` and failed before any fuzz input was sent. ASan reported a 28-byte stack write in `lws_sa46_parse_numeric_address()` (`lib/core-net/network.c:947`), called by `lws_interface_to_sa()` (`lib/plat/unix/unix-sockets.c:451`) while creating the vhost. The writable object at the call site was a 16-byte IPv4 `sockaddr_in`. The same startup was replayed five times in fresh processes; all five ended with the same ASan stack-buffer-overflow report. Logs and exit codes are kept in `results/preflight/diagnostics-numeric-bind/`.

This is a server configuration path, not a fuzz-input finding. The benchmark does not patch upstream code; it binds the isolated container's loopback interface by name (`-i lo`), which avoids the numeric-address conversion path and passes the protocol smoke.

## Smoke response framing

The first `-i lo` smoke reached the server and received an HTTP 101 handshake, but the verifier incorrectly assumed the first WebSocket frame would be a Close frame. The upstream `dumb-increment-protocol` legitimately sends a text response before its 1001 Close frame. The verifier was corrected to parse complete WebSocket frames and validate the Close code independently of frame order. This checker correction is not a server finding; the failed attempt is retained in `results/preflight-loopback-interface/`.

## Accepted short preflight

The corrected 60-second preflight passed before and after WebSocket smoke, reached the requested active duration, and kept the server alive throughout. AFLNet recorded 509 executions, 13 paths, 100.00% stability, 0.00% bitmap, 0 unique crashes, and 0 unique hangs. The bitmap is unavailable in the dumb-mode build and is not a target-code coverage measure.


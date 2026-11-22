# aiocoap CoAP parser seeds

"
        "Eight compact UDP/datagram messages built with a small RFC 7252 option encoder. The set covers empty request framing, tokens, repeated Uri-Path, Uri-Host/Uri-Port/Uri-Query, Observe, ETag, Content-Format and payload, Block1, extended option length and a token at the eight-byte datagram boundary. These are parser inputs, not captured traffic.

"
        "Regenerate with `python3 make-seeds.py`; verify using `sha256sum -c SHA256SUMS`. CoAP-over-TCP/TLS framing is outside this target because the selected upstream entry point is `Message.decode`, which consumes a datagram message.

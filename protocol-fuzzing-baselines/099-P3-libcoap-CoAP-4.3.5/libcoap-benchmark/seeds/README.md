# libcoap CoAP parser seeds

Eight compact CoAP UDP messages built from RFC 7252 header and option rules, with Observe (RFC 7641) and Block1 (RFC 7959) options, shared with the Californium comparison profile. They cover empty requests, tokens, path/host/port/query options, payloads, extended option lengths, and an eight-byte token. These are generated parser inputs, not captured traffic.

Regenerate with `python3 make-seeds.py`; verify with `sha256sum -c SHA256SUMS`. The target is libcoap's UDP PDU parser, so CoAP-over-TCP/TLS is outside this profile.

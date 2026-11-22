# LibVNCServer RFB seeds

These files are client-to-server RFB byte streams for the project's own `test/fuzz_server.c` entry point, which creates a LibVNCServer client and drives `rfbProcessClientMessage` using the supplied bytes. Seeds begin with the protocol version and no-authentication handshake, then encode real RFB client messages from RFC 6143: SetPixelFormat, SetEncodings, FramebufferUpdateRequest, KeyEvent, PointerEvent, and ClientCutText. The set also includes RFB 3.3/3.7 handshake variants and truncations at protocol boundaries. They are generated deterministically by `tests/make_seeds.py`; `SHA256SUMS` records each binary seed.

The fuzzing target is the official upstream in-process server harness, not a separately written protocol parser or a network listener. The campaign therefore exercises the exact target code path shipped in LibVNCServer 0.9.15.

For RFB 3.3, the server sends the 32-bit security type, so that server-to-client field is intentionally absent from the client-stream seed; after the client version reply the input proceeds directly to `ClientInit`, then `FramebufferUpdateRequest` ([RFC 6143, Appendix A.1](https://datatracker.ietf.org/doc/html/rfc6143#appendix-A.1)). The 3.7/3.8 streams instead include the client's one-byte security-type selection followed by `ClientInit`.

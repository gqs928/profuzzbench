# TFTP initial corpus

The corpus contains RFC 1350 RRQ/WRQ, DATA, ACK and ERROR datagrams, RFC 2347–2349 option negotiation (`blksize`, `timeout`, `tsize`), and malformed/truncated filename, mode and opcode boundaries. Each `.bin` is exactly one UDP datagram because the benchmark uses AFLNet's UDP mode. `tests/make_seeds.py` deterministically regenerates the bytes; `SHA256SUMS` is the fixed allowlist. This standard-derived corpus is independently included in the dnsmasq and tftp-hpa profiles.

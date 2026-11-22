# TFTP initial corpus

The corpus is hand-constructed from RFC 1350's 2-byte opcodes and NUL-delimited filename/mode grammar, plus RFC 2347/2348/2349 option negotiation (`blksize`, `timeout`, `tsize`). It includes RRQ, WRQ, DATA, ACK, ERROR, OACK, and deliberately truncated filename/mode/opcode cases. Seed bytes are deterministic and reproducible with `../tests/make_seeds.py`; `SHA256SUMS` is the campaign allowlist.
# TFTP initial corpus

The corpus contains protocol-derived UDP datagrams for RFC 1350 RRQ/WRQ, DATA, ACK and ERROR, plus RFC 2347–2349 option negotiation and malformed/truncated packet boundaries. Each `.bin` is exactly one TFTP datagram because the target is exercised through AFLNet's UDP mode. `tests/make_seeds.py` regenerates the same byte streams; `SHA256SUMS` is the fixed initial-corpus allowlist. The same RFC-based corpus is used independently against dnsmasq and tftp-hpa.

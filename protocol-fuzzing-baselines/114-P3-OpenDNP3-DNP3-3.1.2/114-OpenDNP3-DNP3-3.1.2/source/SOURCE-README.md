# OpenDNP3 source provenance

- Upstream: `https://github.com/dnp3/opendnp3`
- Release: `3.1.2` (the latest release listed by the upstream repository when selected)
- Annotated tag object: `523f7d2d6c65aa671f594fc63c3adcd74e81407d`
- Peeled source commit: `26b4c01e4839bbbda8866655e086471c4917ee53`
- Source archive: `opendnp3-3.1.2.tar.gz`
- Source archive SHA-256: `b3e9ac98a85f5cc2b1a90a4745c74f4d79b5d7e7b58e847392e9a5966e319b7b`

The bundled corpus is copied byte-for-byte from `cpp/tests/fuzz/corpus` at this same release. It contains 93 files / 94 complete link frames. A DNP3 link-layer check using the release's CRC table found 94 frames with valid header/body CRCs; the corpus also intentionally retains one empty file, one truncated frame, and one non-frame input as parser-negative cases. No captures were synthesized.

The exact CMake-locked build dependencies are bundled under `dependencies/` so the profile can build without fetching mutable dependency versions:

| Dependency | Upstream archive | SHA-1 from upstream CMake |
|---|---|---|
| standalone Asio 1.16.0 | `https://github.com/chriskohlhoff/asio/archive/asio-1-16-0.zip` | `6bdd33522d5b95b36445abb2072a481f7ce15402` |
| ser4cpp | `https://github.com/automatak/ser4cpp/archive/3c449734dc530a8f465eb0982de29165cc4e23d5.zip` | `937b759b7cc80180da26b47037e796b59798a672` |
| exe4cpp | `https://github.com/automatak/exe4cpp/archive/fb878a4de598ba9d6e4338afebf83f96e03af1b8.zip` | `18b141e8cf09dc8d28cc62dd5fa2920670d501bd` |

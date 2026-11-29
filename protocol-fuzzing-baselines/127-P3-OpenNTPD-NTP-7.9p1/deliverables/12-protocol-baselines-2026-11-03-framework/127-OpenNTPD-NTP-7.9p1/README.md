# OpenNTPD NTP parser benchmark — 7.9p1

This package targets the official portable OpenNTPD **7.9p1** release. Its source archive, detached signature, release key and signed SHA-256 list are in `upstream/`; the archive SHA-256 is `091eeb3f4e358e28c3ab2ea58f93d7a0b5758a20d7c8a0418e162e9b2c27addc`.

The harness compiles the original `src/ntp_msg.c::ntp_getmsg()` and replaces only logging side effects. The parser accepts exactly 48- or 68-byte records; it does not validate the first byte's NTP version or mode. The target is the direct parser call, not a live daemon. Its network receive path uses a 68-byte buffer; the harness separately caps a directly supplied IPv4 UDP payload at 65,507 bytes so it can test the parser's length gate and classify 65,508-byte inputs as outside the UDP domain. This direct-call boundary is intentionally distinguished from kernel truncation and daemon dispatch.

The synthetic corpus covers exact accepted lengths, one-byte length boundaries, version/mode header values, authentication-shaped lengths, and the IPv4 UDP payload ceiling. Fixture basis and hashes are in `seeds/SEED-MANIFEST.json` and `seeds/SHA256SUMS`.

Rebuild from the official archive with `./fuzz/build.sh`, replay a corpus with `./replay-corpus.py seeds/corpus/*.bin`, and run one formal campaign with `./run-formal.sh [new-results-directory]`. Results and the final corpus are included under `results/`.

Framework lessons belong in the central `基准化经验库.md`, not in this per-protocol package.

# NTPsec NTP parser benchmark — 1.2.6

This package benchmarks the NTP packet parser in the latest stable NTPsec release **1.2.6**. The official source archive, detached signatures, checksums, and release key are in `upstream/`. The archive SHA-256 is `8023beb9a0c86a93f0bf94d43fd388c71a6fa54d80bcbd747d899915191bb592`; the release signature was verified against the included NTPsec key.

The target is the original `ntpd/ntp_proto.c::parse_packet()` function. The harness includes the upstream translation unit, with the small guard-only patch in `patches/ntpsec-parse-only-guards.patch` to omit unrelated code that would otherwise require daemon globals. The parser body is unchanged. This is an in-process packet-parser campaign; it does not start `ntpd` or exercise UDP socket dispatch.

The modeled input domain is `0..4168` bytes, matching `recvbuf.recv_buffer`; larger inputs are classified as outside the receive-buffer domain. The source-derived seed corpus covers NTP versions and modes, header-only and truncated packets, authentication lengths, MSSNTP-shaped traffic, and the NTPv4 extension-length fast-path boundary. The corpus contains 30 deterministic synthetic fixtures; see `seeds/SEED-MANIFEST.json` for their construction basis and hashes.

## Verification

- Initial corpus: 30/30 inputs replayed in the replay harness; accepted 16, rejected 13, outside domain 1, infrastructure errors 0.
- 10-second preflight: passed.
- Formal run: libFuzzer completed 1,801 configured seconds (1,802 seconds reported), exit code 0; 1,784,419,472 executions at 990,243 executions/second; 3 new units; peak RSS 436 MiB; no crash or timeout artifacts.
- Final corpus: 33/33 fresh-process replays; accepted 16, rejected 16, outside domain 1, infrastructure errors 0.
- Target-source coverage: 93.42% regions, 98.78% lines, 91.67% branches, and 100% functions for `ntp_proto.c`.

Logs, corpus snapshots, replay records, LLVM profile data, the coverage report, and the tested x86-64 binaries are under `results/`. `BUILD-LOCK.txt` records the compiler, runtime, source and binary hashes. The packaged replay and fuzzer binaries are Linux x86-64 artifacts.

Rebuild the deterministic seeds and replay them with:

```sh
python3 seeds/build_seed_corpus.py
(cd seeds && sha256sum -c SHA256SUMS)
results/bin/ntpsec-parse-packet-replay seeds/corpus/*.bin
```

Start a separate formal run with `./run-formal.sh [new-results-directory]`. The script refuses to overwrite an existing run directory.

Framework lessons belong in the central `基准化经验库.md`, not duplicated in this protocol package.

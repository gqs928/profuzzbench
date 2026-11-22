# troglobit/uftpd FTP benchmark

Target: signed upstream release v2.17, the latest release shown on the official project page at baseline time. The scope is the FTP control channel over TCP; TFTP is disabled. AFLNet observes FTP reply codes and replays one session in a fresh target process. The source patch removes the per-session fork so crashes in session handling stay visible to the fuzzer. It does not change FTP command parsing or protocol code.

The eight seed files are pre-existing complete FTP control-channel sessions. They cover USER/PASS, session commands, active/passive data negotiation, file operations, extensions, error paths, and QUIT. Each session is a transcript of CRLF-terminated FTP commands; `SHA256SUMS` freezes the exact bytes. The formal run checks them before and after fuzzing and replays them against the target before the campaign.

Build the pinned image, then run a 30-minute campaign:

```sh
docker build -t uftpd-ftp-benchmark:2.17 .
docker run --rm --network none --cpus 1 -v \"$PWD/results:/results\" uftpd-ftp-benchmark:2.17 /opt/uftpd-benchmark/run.sh /results/uftpd-95-formal 1800
```

The report distinguishes AFLNet feedback (`bitmap_cvg`) from source-code coverage, stores the complete queue and seed manifest, replays every replayable queue entry in an isolated target process, and runs a valid FTP smoke test before and after fuzzing. Framework guidance is maintained only in the central `基准化经验库.md`.

## Completed result: recommendation #95

The one formal campaign ran for 1,800.043 seconds on 2026-11-17 against the official [UFTPD v2.17 release](https://github.com/troglobit/uftpd/releases/tag/v2.17). AFLNet recorded 16,045 executions, 201 paths, 70.30% stability, 0.87% feedback bitmap, and 0 in-run unique crashes/hangs. The stability is low; `bitmap_cvg` is an AFLNet feedback metric, not source coverage.

All eight fixed seeds passed pre-run replay and checksum checks; pre/post FTP smoke passed. Replaying the saved queue afterward found 19 LeakSanitizer process exits across 12 signatures and one SIGPIPE exit. There were also 91 malformed-session transport outcomes. The full report, per-input replay record, preserved failed post-processing attempts, and 20 minimized reproducer inputs are under `results/uftpd-95-formal/`. This is an anomaly-bearing result, not a crash-free acceptance. The campaign was run once; post-run tooling was repaired and the saved queue was replayed without restarting fuzzing.

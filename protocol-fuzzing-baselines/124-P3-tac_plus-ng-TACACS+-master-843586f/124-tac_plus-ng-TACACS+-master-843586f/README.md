# tac_plus-ng TACACS+ request-body validator baseline

This package fuzzes the upstream TACACS+ AUTHEN, AUTHOR and ACCOUNTING request-body length validators from tac_plus-ng/packet.c at commit 843586f39e706ccc502a034c013ac7e85d8e9b7f (the verified master HEAD on 2026-11-21). Upstream does not publish a numbered release for this continuously updated branch; the full commit is the version pin.

The harness calls the original static functions authen_pak_looks_bogus(), author_pak_looks_bogus() and accounting_pak_looks_bogus(). Its input is a post-decryption packet representation containing a fixed TACACS+ header and body. A custom mutator repairs only outer version/type/declared-length fields so changes continue to reach these validators. The harness reproduces the packet allocation shape used by upstream tac_read().

The profile covers request-body length validation only. It does not run the event loop, TCP/TLS listener, packet decryption, session state machine, configuration, authentication backend or authorization policy. Results must not be described as end-to-end TACACS+ server coverage.

## Results

- Formal libFuzzer campaign: requested 1,800 seconds; engine recorded 1,837 seconds and 1,229,589,076 executions. Final feedback was cov=48, ft=54; engine and container exit codes were 0.
- No crash, timeout, OOM or sanitizer finding was recorded. The sanitizer runtime did print a startup warning that the external symbolizer path was unavailable; no finding required symbolization. The empty-artifact explanation and raw logs are under results/formal-30m-master-843586f/.
- The 36 files in the final corpus all replayed: 15 accepted, 21 rejected, 0 outside the selected target seam, and 0 infrastructure errors. Acceptance means the selected upstream body validator accepted a packet representation; it does not imply successful TACACS+ authentication.
- Four separately classified short-body boundary probes replayed under ASan/UBSan: all four were rejected, with no finding or infrastructure error.
- The 10-second preflight ran for 14 engine seconds, 8,153,366 executions, cov=48, ft=53, and exited 0. All 34 preflight corpus files replayed (16 accepted, 18 rejected).
- cov and ft are libFuzzer feedback counters, not source line or branch coverage.

## Seeds and source changes

The 22 deterministic fixtures in seeds/corpus/ are synthetic TACACS+ request-body layouts and malformed declared-length cases based on RFC 8907 and the pinned upstream structure definitions. The four shorter boundary probes are kept separate under seeds/malformed-boundaries/. The manifest records each fixture's expected class, basis, length and SHA-256. Inputs at this harness seam are plaintext after the upstream packet-decryption layer; no captured traffic or real credentials are included.

The only upstream-source patch adds compile-time guards around unrelated packet-writing and event-loop code so the original static validators can be compiled and linked into a small harness. The validators themselves are not copied or rewritten. See patches/fuzz-validator-isolation.patch; upstream/ contains the pinned snapshot with that patch applied.

## Reproduction

Build from this directory:

    docker build -f Dockerfile -t tac-plus-ng-benchmark:master-843586f .
    sh run-host-campaign.sh 1800 20261121 formal-30m-master-843586f

The host runner uses a network-isolated container limited to one CPU and 3 GiB memory. The Dockerfile pins the Ubuntu base image digest; the exact compiler and installed package lock are recorded under results/build-metadata/. Formal and preflight logs, exit codes, final corpus and replay classifications are included.

The framework-oriented protocol experience is maintained only in the central 基准化经验库.md; this protocol package deliberately has no separate experience entry.

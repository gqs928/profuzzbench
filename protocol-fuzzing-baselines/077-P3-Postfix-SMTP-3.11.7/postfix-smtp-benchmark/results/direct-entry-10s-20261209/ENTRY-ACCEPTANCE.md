# Unified entry short check — 2026-12-09

Status: **PASS for direct SMTP service drive and entry execution; no new formal campaign was run.**

- Entry: `./run.sh results/direct-entry-10s-20261209 10 77`.
- Target: Postfix 3.11.7 SMTP service on loopback TCP `127.0.0.1:2525`; AFLNet's SMTP response-state feedback path.
- Preflight and post-run smoke both completed SMTP EHLO, MAIL, RCPT, DATA (354), message termination (250), and QUIT; the service used the discard transport and did not relay externally.
- AFLNet exit 0; the wrapper's 124 is its expected timer completion. Ten active seconds produced 26 executions, 8 response paths, 1 new IPSM path, 0 crashes, and 0 hangs. The target master stayed alive through queue replay.
- Independent replay covered 13 inputs (8 initial seeds, the new IPSM input, and 4 replayable queue inputs): 13/13 connected and received SMTP greeting; 55 commands received replies, both DATA transactions received 354, with 0 timeouts and 0 connection errors.
- Reuse the accepted 1,800-second formal result in `postfix-smtp-30m-20261113/`, which uses this same Postfix SMTP service and AFLNet response-state route. Do not treat this short check as a replacement formal run.
- Build used the pinned Ubuntu 24.04 image digest and official JAIST Ubuntu mirror over HTTP because Docker Hub direct access was refused and the container initially lacked CA certificates. APT signature/hash validation remained enabled. Exact package versions are in `../../build-logs/container-packages.tsv`; mirror and network parameters are in `../../build-logs/build-parameters.txt`.

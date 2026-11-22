# Acceptance record — go-diameter 4.6.0

## Source and scope

- Official stable release: `v4.6.0`, commit `7bf46ce75e7a8eb208d6322d2d4de15c20676550`.
- Source archive SHA-256: `e92d0be847932e56b723da1e85df35040ac41da220ad611642571d72cb43c482`.
- Go toolchain: `go1.26.0 linux/amd64`; Docker base image digest is pinned in `Dockerfile` and `UPSTREAM.txt`.
- Target: `diam.ReadMessage` stream decoder and Base Protocol/Credit-Control dictionary decode. Up to eight concatenated messages are consumed per fuzz input. Transport, peer negotiation, connection state, and application callbacks are outside this profile.
- Initial corpus: 26 synthetic RFC 6733/RFC 4006 inputs; each has a manifest entry with its construction basis, byte length, and SHA-256.

## Verification

- Image build and upstream parser test passed; see `results/build-log.txt` and `results/reproducible-rebuild.log`. The digest-pinned rebuild reused the same image ID as the formal campaign.
- Initial seed replay: 26/26 inputs invoked, exit 0; 17 fully consumed and 9 rejected or not fully consumed.
- 60-second preflight: Go fuzz ran 60.073 seconds, 1,302,487 executions, exit 0. The final preflight corpus replayed 90/90 inputs, exit 0.
- Formal run: requested 1,800 seconds; Go fuzz recorded 1,800.106 seconds and 33,205,127 executions, exit 0. The host wrapper measured 1,828.680 seconds including container setup and evidence collection. The final corpus contained 130 files: 26 initial inputs plus 104 new interesting corpus entries.
- Formal final corpus replay: 130/130 inputs invoked in a new Go test process and independently in a fresh container; both exited 0. The harness reported 35 fully consumed and 95 rejected or not fully consumed.
- No crash, panic, or timeout was reported in the formal run or final replay. Go-native fuzzing does not provide the libFuzzer `cov`/`ft` counters or ASan/UBSan instrumentation; no such coverage or sanitizer claim is made.
- Docker image `sha256:b5b3ed937cbffc4d836795f5d3f5591a0ed68cab0fad321b4c1cff99c2c49467` was removed after evidence collection. Builder-cache cleanup is recorded in `CLEANUP.txt`.

The final replay classification is parser behavior, not a validity score: malformed or incomplete inputs are expected to be rejected. `rejected-or-unconsumed` does not by itself mean a bug.

# Acceptance — BACpypes 0.18.6 BACnet/IP

## Scope

The direct-drive profile starts the production BACpypes `BIPSimpleApplication` and `UDPMultiplexer` on a loopback UDP endpoint. Each fuzz input is sent as one UDP datagram to the upstream `UDPDirector`, then passes through BACnet/IP BVLL/BVLC decoding, NPDU processing, APDU dispatch, and application service handling. The valid Who-Is seed results in a unicast I-Am response. The prior process-only decoder campaign is retained separately and does not substitute for this UDP path.

## Locked build

- Official source: tag `v0.18.6`, commit `e59ea3cc14c487115ddc21ca8d39d5a7b772f81b`; archive SHA-256 `e74e51a084cfd336e186de62cae25a8661a1257251c8bb24df7c0d8ae56e0f88`.
- Runtime: CPython 3.13.14, Atheris 3.1.0.
- Harness: `direct_udp_target.py`; CPython 3.13 compatibility implementation for removed `asyncore` is preserved under `support/` with provenance and SHA-256.
- Existing parser-only formal result is retained at `results/formal-30m/`: 1,801 seconds, 17,327,945 executions, 9,621 executions/second, 63 MiB peak RSS, `cov=693`, `ft=2110`.
- Direct UDP short test: 500 Atheris iterations in approximately 3 seconds; 499 nonempty datagrams sent and received; 28 entered BACpypes BVLL/NPDU processing, 5 reached Who-Is service handling, 6 outbound UDP packets, 5 client responses, and 0 socket errors. A fixed valid Who-Is probe completed 20/20 requests with 20 service handler calls and 20 responses.
- Direct UDP formal campaign: 1,801 seconds, 297,765 executions, `cov=1270`, `ft=2500`, peak RSS 63 MiB, exit 0. Periodic metrics checkpoint: 297,700 inputs, 297,699 UDP sends/receives, 38,273 BVLL/NPDU dispatches, 11,455 APDU dispatches, 80 Who-Is handler calls, 12,946 outbound sends, 12,898 client responses, 0 socket errors. The checkpoint is 65 executions before the final engine count; use replay metrics below for exact final-corpus counters.

## Replay and smoke

The direct UDP formal corpus has 267 files. Independent replay sent and received all 267 through the UDP listener: 229 reached BVLL/NPDU processing, 77 APDU dispatches occurred, 4 inputs reached Who-Is handling, 84 outbound packets were sent, 82 responses reached the client, and there were 0 socket errors. Replay exited 0. The earlier parser-only formal corpus has 421 files and its original replay result remains recorded separately under `results/`.

## Runtime diagnostics

The direct formal run emitted protocol/runtime diagnostics while returning exit 0. Log totals include 212,406 `an error has occurred` reports, 57,881 `unsupported message` lines, 191,151 `DecodingError: invalid BVLCI length`, 8,466 `DecodingError: no more packet data`, 3,790 unsupported NPDU version errors, and additional malformed NPDU/APDU or service-state exceptions. Examples include invalid max APDU lengths, unbound service access point configuration errors, and a missing CreateObject choice. These are retained as target diagnostics; this result is not described as a no-diagnostic run. No Atheris crash artifact or socket error was produced.

## Limitations

The harness uses one loopback UDP socket per BACpypes application process and records service-path counters. `DecodingError`, unsupported message reports, and service exceptions are preserved as observed. Atheris coverage is Python-level coverage, not sanitizer coverage. The original parser-only target and its results remain available for comparison.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` was rechecked with seed 133. It loads the pinned Atheris 3.1.0 CPython 3.13 wheel offline into a temporary runtime cache when needed; generated dependencies are not placed in the package. The successful final 2-second wrapper run exited 0 after 498 Atheris inputs in 3 seconds. UDP/BVLL/APDU/service counters and the valid Who-Is response path are captured in `results/unified-entry-short-final-20261210/fuzz.log.gz`. Upstream `DecodingError` and unsupported-message diagnostics are preserved; they are not reported as sanitizer-clean findings. Existing same-path 1,801-second formal and 267-input replay evidence remains applicable.

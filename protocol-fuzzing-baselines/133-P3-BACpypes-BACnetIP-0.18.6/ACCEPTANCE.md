# Acceptance — BACpypes 0.18.6 BACnet/IP

## Scope

The profile invokes upstream `bacpypes.analysis.decode_packet` in process with a fixed dummy Ethernet header. Fuzzed input covers BACnet/IP BVLC, NPDU, APDU, and service parameter decoding. It does not open a network socket or exercise Ethernet/IP/UDP handling. Each call creates fresh packet decoder objects. Payloads larger than 65,521 bytes are skipped.

## Locked build

- Official source: tag `v0.18.6`, commit `e59ea3cc14c487115ddc21ca8d39d5a7b772f81b`; archive SHA-256 `e74e51a084cfd336e186de62cae25a8661a1257251c8bb24df7c0d8ae56e0f88`.
- Runtime: CPython 3.13.14, Atheris 3.1.0.
- Harness: `fuzz_target.py`, using upstream `analysis.decode_packet`.
- Formal settings: one worker, 1,800 seconds requested, max input 65,521 bytes. Run start, seed, and exact command are in `results/formal-30m/run-parameters.txt`.
- Formal outcome: 1,800 seconds requested; the engine completed in 1,801 seconds, 17,327,945 executions, 9,621 executions/second average, 63 MiB peak RSS. Final engine stats: `cov=693`, `ft=2110`; no crash artifact or uncaught exception.

## Replay and smoke

The final formal corpus has 421 files. A libFuzzer merge/replay pass executed all 421 files and exited 0. The replay reached 693 coverage edges and 2,110 features and emitted no crash. A separate 25-run post-run smoke also exited 0. Logs and the merged replay corpus are preserved under `results/`.

## Limitations

The upstream decoder logs some unsupported vendor service values to stderr; these are parser outcomes, not findings. The dummy Ethernet header intentionally bypasses real Ethernet/IP/UDP parsing. The CPython/Atheris package was installed into `/tmp/bacpypes-atheris-target`; reproduce with compatible Python 3.13 and Atheris 3.1.0 available, then run `./run_fuzz.sh`.

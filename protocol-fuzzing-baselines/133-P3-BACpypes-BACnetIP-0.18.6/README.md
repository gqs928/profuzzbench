# BACpypes 0.18.6 BACnet/IP baseline

The direct-drive profile starts the upstream `BIPSimpleApplication` and
`UDPMultiplexer` on loopback. Atheris inputs are sent as real UDP datagrams to
the BACpypes `UDPDirector`, then pass through BVLL/BVLC decoding, NPDU/APDU
handling, and application services. A valid unicast Who-Is seed exercises the
Who-Is service and I-Am response. The harness counts datagram receive, decoded
BVLL/NPDU callbacks, APDU dispatch, service handling, outbound sends, and
client responses. Inputs are capped at 1,476 bytes.

The previous in-process `bacpypes.analysis.decode_packet` target is preserved
as `fuzz_target.parser-only.py`; its historical formal run remains separate
and does not cover the UDP listener. This project uses Atheris 3.1.0 with
CPython 3.13.14. CPython removed `asyncore`, which BACpypes 0.18.6 imports, so
`support/asyncore.py` includes the CPython 3.13 test-support compatibility
implementation. Its source path and checksum are listed in
`support/PROVENANCE.txt`.

Run `./run_fuzz.sh -max_total_time=1800 -max_len=1476 results/direct-udp-formal-30m/corpus` from this directory. To replay the final corpus through the same loopback service path, set `BACPYPES_REPLAY_CORPUS` to its directory and run `./run_fuzz.sh`. Source lock, seed hashes, run settings, short-test evidence, final corpus replay, runtime diagnostics, and limitations are documented under `results/` and in `ACCEPTANCE.md`.


## Standard direct-drive entry

`./run.sh OUTDIR DURATION_SECONDS SEED` stages the packet seeds and calls the existing Atheris loopback UDP service harness with the requested run length and random seed.

The package includes the pinned Atheris 3.1.0 CPython 3.13 wheel; the entry installs it offline into `deps/python3.13/` when no importable copy is available. Per-input protocol diagnostics are retained in the compressed fuzz log.

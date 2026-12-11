# Apache Kerby 2.1.2 Kerberos message parser benchmark

The direct-drive entry now starts the Apache Kerby KDC and sends each Jazzer input as a loopback UDP datagram to its real KDC listener. The input therefore passes through the production network receive path and KDC request decoder. The preserved `KerbyMessageFuzzer` remains a parser-only harness for historical comparison; its existing formal run does not count as formal evidence for the UDP listener path.

The entry uses the upstream AS-REQ/TGS-REQ DER fixtures as well as other preserved fixtures; each non-empty input up to the UDP payload limit is sent to the local KDC. The reply-drain counter records actual KDC responses. Formal acceptance requires a short test with nonzero datagrams and at least one response from a valid request seed. The direct-path image uses Ubuntu 24.04's Maven 3.8.7, which meets the Kerby source release's Maven 3.2.0 minimum, and Jazzer v0.30.0. The older parser run used Maven 3.10.0; its metrics remain separate from this new path.

The former parser-only 60-second and 30-minute results remain valid evidence for `KrbCodec.decodeMessage`, but do not cover the UDP listener. A separate direct-UDP short test and, if successful, a 30-minute direct-UDP campaign are required before this target can be marked complete.

## Known parser findings and campaign boundary

Preflight reproduced five failure inputs in the unfiltered decoder: the empty message causes a `NullPointerException` in `KrbCodec.decodeMessage`; three valid-DER messages reach malformed Kerberos `GeneralizedTime` values and throw either `IllegalArgumentException` or `StringIndexOutOfBoundsException` from `Asn1GeneralizedTime.toValue`; and a malformed AS-REQ causes `ArrayIndexOutOfBoundsException` in `Asn1Flags.value2Flags`. The three time values exercise an invalid timezone suffix, invalid fractional seconds, and a too-short time string. Exact inputs, hashes, source traces, and independent replay logs are preserved under `results/findings/`.

To let the timed campaign explore past these already confirmed failures, the harness skips empty input and filters only the two documented GeneralizedTime exception types when their stack includes `Asn1GeneralizedTime.toValue`, plus `ArrayIndexOutOfBoundsException` when its stack includes `Asn1Flags.value2Flags`. It counts each category in a shutdown summary. The AS-REQ reproducer is also retained as a known-finding seed. All other runtime exceptions escape and fail the run. The timed results therefore describe this explicitly bounded campaign, not an unfiltered crash-free decoder; they must be read together with the five preserved findings and exclusion counters.

The first 30-minute attempt stopped after 739 seconds when one 86,413-byte input exceeded the original one-second per-input timeout. The saved input completed in 817 ms on a single replay and ten replays completed in 741 ms with exit 0, so this was not a reproducible hang. The formal runner now uses a five-second per-input timeout (with the same 1 MiB maximum input); the interrupted attempt and replay evidence remain under `results/diagnostics/formal-timeout-01/`. A second formal attempt found the `Asn1Flags.value2Flags` bounds exception at 777 seconds; that input is separately reproduced and saved under `results/findings/asn1-flags-index/`, and the stopped run is retained under `results/diagnostics/formal-crash-01/`.

## Standard run entry

Build the image with `./build.sh` and run `./run.sh OUTDIR DURATION_SECONDS SEED`. Use an empty output directory. The runner invokes the real UDP listener harness; the historical parser-only campaign can be inspected in `results/formal-30m/` but is not reused as direct-path formal acceptance.

# BACnet Stack 1.7.0 seed corpus

These three compact NPDU/APDU inputs are locally authored protocol probes for
the upstream `apps/fuzz-libfuzzer` harness. The harness starts at the NPDU
decoder and bypasses the BACnet/IP BVLC datalink wrapper. They include
Who-Is-like and confirmed Read-Property-like requests plus a deliberately
malformed NPDU header probe. They are not an upstream corpus and are not
packet captures.

SHA-256 values are in `SHA256SUMS.txt`. Formal-run inputs were copied at launch
to `results/formal-30m/corpus`; libFuzzer mutates that working corpus in place.

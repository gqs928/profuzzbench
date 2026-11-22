# Known-finding seed (not an upstream seed)

`asn1-flags-index.der` is a 294-byte malformed AS-REQ saved from Kerby 2.1.2's second formal campaign. It reproducibly throws `ArrayIndexOutOfBoundsException` from `Asn1Flags.value2Flags`; see `results/findings/asn1-flags-index/` for the original artifact, hash, source analysis, and unfiltered replay. The timed run includes this known finding seed so the harness can count and filter only that documented stack while exploring for other failures. It is separated from the eight unmodified upstream codec-test seeds.

# Acceptance criteria

Mark this profile complete only when all of the following evidence is present:

- The upstream tag, peeled commit, source archive SHA-256, Python package version and build lock agree.
- The AFLNet UACP parser regression test passes; the server starts only on loopback in a `--network none` container.
- The pre-run smoke completes HEL/ACK, no-security OpenSecureChannel, GetEndpoints, and a real asyncua client session that reads and writes the deterministic variable.
- Every generated seed is checksum-verified and replayed after a fresh server reset; any failed stateful fixture is classified and corrected before fuzzing.
- The timed run records at least 1,800 measured mutation seconds anchored to `AFLNET_MUTATION_START`; the fuzzer exits cleanly and the final queue/crash replay accounts for every selected sample.
- The same protocol smoke passes after the campaign, the service listener is closed, and all package checksums validate.
- The image built only for this item is removed after evidence is saved.

This baseline is limited to asyncua 2.1.0, OPC UA Binary over TCP and SecurityPolicy None. It makes no source-coverage, encrypted-channel, HTTPS, PubSub or UDP-discovery claim.

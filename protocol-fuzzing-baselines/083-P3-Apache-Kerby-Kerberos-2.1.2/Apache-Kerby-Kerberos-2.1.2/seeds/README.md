# Seed provenance

The corpus contains eight raw Kerberos ASN.1 messages copied from Apache Kerby 2.1.2's own `kerb-core/src/test/resources` fixtures: AS-REQ/AS-REP, TGS-REQ/TGS-REP, and PKINIT RSA and anonymous request/reply variants. The four `.token` files read by Apache Kerby's `CodecTestUtil.readBinaryFile` were copied byte-for-byte. The four PKINIT `.token` files read by `CodecTestUtil.readDataFile` are ASCII hex in the source archive, so they were decoded to the exact raw bytes that the upstream tests pass to the decoder. No protocol fields were edited or synthesized.

The fixtures were first used by upstream Kerby codec tests. `SHA256SUMS.txt` is a standard `sha256sum -c` manifest; `SEED_MANIFEST.tsv` records raw DER lengths and SHA-256 digests. Source archive and release provenance are recorded in `../source/`.

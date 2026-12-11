# chrony 4.9 NTP packet fuzz target

This package pins the official chrony 4.9 source archive and fuzzes the original static `parse_packet()` implementation from `ntp_core.c`, including chrony's original extension-field parser. The harness preserves the target function and links its upstream support objects.

The corpus contains synthetic NTP packet and extension-field boundary cases. `seeds/SEED-MANIFEST.tsv` records their construction basis and expected parser classification. The profile checks packet parsing; it does not test cryptographic verification or complete daemon synchronization behavior.

## Run

Build the image with `./build.sh`, then use:

```sh
./run.sh OUTDIR DURATION_SECONDS SEED
```

The runner records the corpus, fuzzer log, UDP ingress counts, replay results, artifacts, and host metadata under `OUTDIR`. Direct-drive scope and the accepted short/formal results are documented in [UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md](UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md). The cross-project protocol experience is maintained in the parent `基准化经验库.md`.

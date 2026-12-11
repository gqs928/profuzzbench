# Package-level direct-drive entry

The unified package entry is:

```sh
./run.sh OUTDIR DURATION_SECONDS SEED
```

It delegates to `run-tcp-campaign.sh`. Each fuzz input is sent over loopback TCP to an in-process Diameter peer thread, then parsed by the pinned Open5GS/freeDiameter S6a dictionary implementation. The peer does not perform CER/CEA negotiation, TLS/SCTP, or MME/HSS transactions. The run uses the included Docker image build (`./build.sh`) and requires a working Docker daemon plus the image tag recorded in `Dockerfile`/`run-tcp-campaign.sh`.

The matching direct TCP formal campaign and short-drive evidence are documented in `TCP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md`. The older parser-only profile remains available through `./run-parser-only.sh OUTDIR DURATION_SECONDS SEED`; its UBSan null-dictionary finding and exit status are preserved separately in `ACCEPTANCE.md`.

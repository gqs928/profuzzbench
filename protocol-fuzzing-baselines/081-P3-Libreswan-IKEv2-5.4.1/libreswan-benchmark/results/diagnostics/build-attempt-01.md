# Failed Libreswan image build attempt 1

- Date: 2026-11-15 UTC.
- Source: official Libreswan 5.4.1 archive; the source compilation completed.
- Failure: `make install` stopped in `initsystems/systemd` because `pkg-config systemd --variable=systemdsystemunitdir` returned an empty value in the container, leaving `install` without a destination operand.
- Correction: build and install with upstream `INITSYSTEM=`. The resulting `ipsec start`/`ipsec stop` path directly starts/stops Pluto and does not require a systemd unit or systemd in the benchmark container.
- This was a packaging/build failure only; no preflight or fuzz campaign started.

# OpenMUC j60870 1.8.0 IEC-104 baseline

The package preserves the original parser profile and the supplemental IEC-104 server path. Build with `sh ./build-direct-network.sh` if the network fuzzer class is absent. Use `./run.sh OUTDIR DURATION_SECONDS SEED` to drive the real loopback IEC-104 server; the wrapper performs STARTDT activation, sends ASDU traffic, records listener callbacks, and returns the Jazzer result. The formal service run logged 175 asynchronous `aSduListener` NullPointerExceptions; those remain a target finding, not a clean pass.

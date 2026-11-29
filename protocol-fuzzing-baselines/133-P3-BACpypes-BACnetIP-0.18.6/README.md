# BACpypes 0.18.6 BACnet/IP baseline

This profile calls the upstream `bacpypes.analysis.decode_packet` entry point
in process. The target prepends a fixed dummy Ethernet header with a non-IP
EtherType because that API accepts capture frames; fuzzed bytes contain the
BACnet/IP BVLC and NPDU/APDU payload. The upstream decoder routes those bytes
through NPDU, APDU, and service parameter decoders. Its wrapper catches codec
exceptions and returns a rejected decode result. This profile does not
exercise real Ethernet/IP/UDP processing or a listener. It uses Atheris with
Python 3.13 and Atheris 3.1.0. Inputs larger than the 16-bit BACnet length
limit are skipped.

Run `./run_fuzz.sh` from this directory. The wrapper ensures Atheris can
re-execute the target during corpus merge/replay. Each input gets fresh
NPDU/APDU objects, so parser object state is reset per input. Source lock,
seed hashes, run settings, corpus replay, and measured limitations are
documented alongside the run evidence.

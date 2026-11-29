# OpenDaylight NETCONF v12.0.2 profile

This profile drives the upstream `netconf-codec` module's EOM and chunked frame decoders followed by `XMLMessageDecoder`, using a fresh Netty `EmbeddedChannel` per input and 17-byte fragments. The shared codec is used by NETCONF clients and servers. SSH transport, device negotiation, and session lifecycle are outside the target. Upstream commit and toolchain archives are locked in `source-lock.json`.

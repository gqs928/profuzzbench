# OpenDaylight NETCONF codec v12.0.2

This package targets OpenDaylight `netconf-codec` framing and XML decoding using fresh Netty `EmbeddedChannel` instances and 17-byte input fragments for both base:1.0 EOM and base:1.1 chunk framing. It does not cover SSH transport, device negotiation, or session lifecycle.

The source archive is locked to commit `9aca3db3bf775a95af9e96eb58f790f9b7f06651`. `fuzz/NetconfCodecFuzzer.java` is the recoverable direct codec entry. The historical 3-second wrapper check is preserved; see `ACCEPTANCE.md` and `RECOVERY-NOTE.md` for evidence provenance and the limits of this reconstructed package.

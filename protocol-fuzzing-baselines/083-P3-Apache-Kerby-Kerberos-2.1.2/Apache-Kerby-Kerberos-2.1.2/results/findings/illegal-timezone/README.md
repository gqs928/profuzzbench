# Apache Kerby 2.1.2: malformed generalized-time finding

The 60-second preflight produced `crash-b6a765c29099e8a214871d220d9355f87dee121d` after about two seconds of fuzzing. The input is 1526 bytes, SHA-256 `9a3941fc2f95e67671b520676829cd4af564f52e5da3f14b830217167d88f16e`. It differs from the upstream `pkinit_anonymous_asreq.der` seed at two byte positions and triggers an uncaught `IllegalArgumentException` in `Asn1GeneralizedTime.getTimeZonePart` while decoding an invalid generalized-time timezone suffix (`-15Z`). The minimized crash and original preflight log are preserved under `results/diagnostics/preflight-01-illegal-timezone-crash/`.

The in-process target is `KrbCodec.decodeMessage`; the KDC handler catches `IOException` during decode, while this exception is unchecked. The finding is reported separately. The longer exploration will suppress only this precise exception family after recording a standalone reproducer, and will continue to surface other runtime failures.

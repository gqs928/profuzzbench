# Apache Kerby 2.1.2: short generalized-time finding

A preflight variant triggered an uncaught `StringIndexOutOfBoundsException` in `Asn1GeneralizedTime.toValue` when a generalized-time value was too short for the parser's fixed substring operations. Jazzer minimized the input to `crash-d1aa75b6f89b66922d7a01dc361d02d228d9a428` (291 bytes; SHA-256 `50dcaf1e94fcd92a604a715c253e56c86eb9dc7f601ccb502d921b85854ee843`). The original log and corpus are retained under `results/diagnostics/preflight-03-string-index/`.

This shares the same decoder method as the malformed timezone and milliseconds samples in the sibling finding directories, but has a distinct exception type and reproducer.

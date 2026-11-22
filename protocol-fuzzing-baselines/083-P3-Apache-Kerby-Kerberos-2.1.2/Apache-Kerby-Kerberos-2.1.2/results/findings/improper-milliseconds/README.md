# Apache Kerby 2.1.2: malformed generalized-time milliseconds finding

The second 60-second preflight produced `crash-0824fa41b67a3d667607c1fa2f4f628d510f8100` after about 12 seconds, after the previously reproduced timezone form was filtered. It is 291 bytes, SHA-256 `9b6b38593cd33d34bfed0edaeb75984ab007315e6c41cb9430b8783a6a5a5107`. Jazzer reports an uncaught `IllegalArgumentException` from `Asn1GeneralizedTime.getMillSeconds` for the value `2037.913024805Z`. The crash artifact and original preflight log are preserved under `results/diagnostics/preflight-02-improper-milliseconds/`.

This is a second reproducer from the same generalized-time parser exception family, distinct from the timezone-suffix case documented in `results/findings/illegal-timezone/`. Both findings are retained as separate samples.

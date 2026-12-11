# Package recovery note

The previously indexed 172 ZIP was recorded as SHA-256 `df4c1507fdcb30baaf759db37829c7de5cb38d0ba74ab678619df3be0e405d97`. I searched the supplied framework archive, workspace, attachment/drop directories, and the configured GitHub branches; that exact ZIP was not present. This package is reconstructed from the locked OpenDaylight v12.0.2 upstream source and surviving run-entry/evidence records. Its current SHA is a new SHA and is intentionally recorded in the delivery index.

Surviving prior acceptance summaries state that the Maven reactor build succeeded, the 1,801-second Jazzer run completed with 4,465,836 executions (`cov=153`, `ft=751`, 571 new corpus units), 685 physical corpus files replayed, and the 100-run smoke passed. The original formal run log, frozen 685-file corpus, detailed build logs, and old ZIP were not found, so they are not represented as files in this reconstruction. The prior metrics are attributed to the existing batch/experience records rather than a recovered log.

The available 2026-12-05 entry check is preserved under `results/recovered-entry-check-20261205/`: 3 seconds, 67,400 executions, exit 0, 59,169 filtered malformed-XML diagnostics, peak RSS 949 MiB. This was an entry smoke, not a new formal run. The scope is NETCONF framing/XML decode in `netconf-codec`, not SSH/device session.


The reconstructed harness was compiled successfully with Eclipse Compiler and the local OpenDaylight 12.0.2 Maven artifacts. A fresh 3-second recovery short check completed with 11622 executions (`cov=131`, `ft=316`), 196 new units, 1173 MiB peak RSS, exit 0, no artifact. Raw output is kept under `results/recovered-harness-short-20261208/`.

The package unified entry was also run through `run.sh` for 3 seconds on 2026-12-09 UTC. It completed with 13,073 executions (`cov=131`, `ft=337`), 213 new units, 1,156 MiB peak RSS, exit 0, and no artifact. The wrapper counted 3,667 filtered malformed-XML diagnostics. This confirms the packaged entry path and fuzzer activity. Raw log, parameters, exit code, and diagnostic count are kept under `results/recovered-unified-entry-short-20261208/`.


The package unified entry was also run through `run.sh` for 3 seconds on 2026-12-09 UTC. It completed with 13,073 executions (`cov=131`, `ft=337`), 213 new units, 1,156 MiB peak RSS, exit 0, and no artifact. The wrapper counted 3,667 filtered malformed-XML diagnostics. This confirms the packaged entry path and fuzzer activity. Raw log, parameters, exit code, and diagnostic count are kept under `results/recovered-unified-entry-short-20261208/`.

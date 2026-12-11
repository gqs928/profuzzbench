# Reconstructed harness setup attempts

The first recovery run used the standalone Java JAR with a native-launcher-only `--cp` form, so Jazzer could not find the target class. The native launcher then confirmed target and codec instrumentation, but the first manual invocation referenced an artifact directory that had not been created. The final run created it and completed successfully. These setup mistakes are not target findings and are excluded from acceptance metrics.

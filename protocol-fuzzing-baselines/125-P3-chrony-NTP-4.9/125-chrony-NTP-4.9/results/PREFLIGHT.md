# 10-second smoke preflight

Before the formal 1,800-second campaign, the final image ran a 10-second one-worker smoke fuzz with the package seed corpus, followed by a new-process libFuzzer replay and independent parser classification. The fuzzer, replay, and classifier all exited 0. The parser classification recorded 33 accepted packets, 45 normal parser rejects, 0 inputs outside the harness bound, and 0 infrastructure errors. No ASan or UBSan report appeared. Exact logs, coverage profiles, source reports, and toolchain lock are in `preflight-10s/`.

This short preflight is only a harness check; it is not the formal benchmark result.

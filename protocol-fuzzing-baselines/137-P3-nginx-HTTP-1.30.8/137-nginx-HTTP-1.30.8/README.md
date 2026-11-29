# nginx HTTP/1.30.8 Fuzz Baseline

This package records recommended-order item 137, using the official nginx 1.30.8 release archive (`upstream/nginx-1.30.8.tar.gz`, SHA-256 `f867314ada32e717b949930859656c48a72dc6657aec598db58af2f98a40e1c1`). The official Google OSS-Fuzz HTTP request target and its protobuf mutator are built with Clang 21, libFuzzer, ASan, and UBSan.

The target exercises in-process request processing through an upstream-oriented fake connection harness. It does not run a production nginx listener. Preflight found an accumulated LSan leak in the harness cleanup path and UBSan findings; those are retained in the logs and described in `ACCEPTANCE.md`. LSan's exit check is disabled for the formal timed campaign so the persistent harness can complete its run; ASan and UBSan remain enabled.

No Docker image was created for this item because the Docker daemon was unavailable.

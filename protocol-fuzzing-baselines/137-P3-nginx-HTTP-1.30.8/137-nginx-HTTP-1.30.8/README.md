# nginx HTTP/1.30.8 Fuzz Baseline

This package records recommended-order item 137, using the official nginx 1.30.8 release archive (`upstream/nginx-1.30.8.tar.gz`, SHA-256 `f867314ada32e717b949930859656c48a72dc6657aec598db58af2f98a40e1c1`). The official Google OSS-Fuzz HTTP request target and its protobuf mutator are built with Clang 21, libFuzzer, ASan, and UBSan.

The target exercises in-process request processing through an upstream-oriented fake connection harness. It does not run a production nginx listener. Preflight found an accumulated LSan leak in the harness cleanup path and UBSan findings; those are retained in the logs and described in `ACCEPTANCE.md`. LSan's exit check is disabled for the formal timed campaign so the persistent harness can complete its run; ASan and UBSan remain enabled.

No Docker image was created for this item because the Docker daemon was unavailable.

## Real HTTP service path

`direct_tcp_fuzz.py` sends the request fields from the original OSS-Fuzz protobuf seeds and formal generated corpus to a separately built nginx 1.30.8 server over loopback TCP. Run `python3 direct_tcp_fuzz.py --duration 10 --max-inputs 100 --log results/direct-tcp-short.log` for a short check and `python3 direct_tcp_fuzz.py --duration 1800 --log results/direct-tcp-formal.log` for the 30-minute service-path campaign. The external mutational client is not coverage guided, and the service binary is not sanitizer instrumented. See `ACCEPTANCE.md`; the existing fake-connection libFuzzer results and sanitizer findings remain separately recorded.


## Standard direct-drive entry

`./run.sh OUTDIR DURATION_SECONDS SEED` starts the packaged server on loopback TCP, runs the existing deterministic mutational HTTP client for the requested time, and records request/response evidence. The seed is passed to the mutator so runs are reproducible.

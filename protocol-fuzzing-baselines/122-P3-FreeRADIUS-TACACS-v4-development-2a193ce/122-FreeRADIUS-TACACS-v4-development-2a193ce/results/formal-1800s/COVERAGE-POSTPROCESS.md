# Coverage report scope correction

`coverage.profdata` comes from the formal 1,800-second run and was not regenerated. The first `llvm-cov` report listed only the fuzzer executable, which omitted the instrumented shared objects containing the upstream TACACS+ decoder. It is preserved as `llvm-cov-report-main-binary-only.txt` for provenance.

The canonical `llvm-cov-report.txt` was recomputed from the same profile with both loaded instrumented objects:

- `build/lib/local/.libs/libfreeradius-tacacs.so`
- `build/lib/local/.libs/libfreeradius-util.so`

The upstream `protocols/tacacs/decode.c` row reports 85.28% regions and 69.50% lines. The package's `run-container.sh` now includes these objects so a future run generates the complete report directly. This is a post-processing correction only; fuzz inputs, campaign duration, fuzzer binary, corpus, and run are unchanged.

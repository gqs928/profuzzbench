# Build notes

The target is chrony's original static `parse_packet()` in `ntp_core.c`, included directly by the harness as the upstream `test/unit/ntp_core.c` does. The decoder itself is not copied or modified.

An initial attempt to link the included translation unit alone failed because other exported functions in `ntp_core.c` refer to chronyd support routines, even though those routines are outside the fuzz entry path. The final build follows the upstream unit-test linkage pattern: it compiles chrony's configured `OBJS`, links the original dependency objects while excluding `main.o` and the standalone `ntp_core.o` (the latter is supplied by the harness inclusion), and includes the upstream `ntp_ext.o` implementation. This keeps the actual static parser reachable and avoids a duplicate or approximate parser.

`results/docker-build-failed-attempt-01.log` records the isolated-link failure. `results/docker-build.log` records the successful build. The formal run exports Clang/LLVM versions, a dpkg package lock, `config.log`, and the verified source archive hash before running the fuzzer.

The final LLVM reports are scoped to `ntp_core.c` and `ntp_ext.c`; `llvm-cov-parse-packet.txt` additionally reports the individual target function. This matters because the link includes other chronyd objects to satisfy upstream dependencies, and a whole-program denominator would make the parser's own coverage look misleadingly small.

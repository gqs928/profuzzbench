# Build attempt 1 — freeDiameter 1.6.0

- **Result:** failed during CMake configure; no fuzz target or campaign was run.
- **Diagnostic:** CMake detected `clang-18` for C but stopped at the top-level `PROJECT()` because no C++ compiler was available.
- **Cause:** the benchmark Dockerfile selected the C compiler only, while the upstream project declares both C and C++ languages even though this benchmark builds `libfdproto` C sources.
- **Correction:** make the image provide and explicitly select `clang++-18` as `CMAKE_CXX_COMPILER`, while retaining `clang-18` as the target C compiler; then rebuild and verify both compiler checks in the configure log.
- **Automation-framework lesson:** discover the project-level language/toolchain requirements from CMake configure rather than inferring them from the benchmark target's source language. A configure failure is a build/profile failure and must not be counted as a fuzzing result.

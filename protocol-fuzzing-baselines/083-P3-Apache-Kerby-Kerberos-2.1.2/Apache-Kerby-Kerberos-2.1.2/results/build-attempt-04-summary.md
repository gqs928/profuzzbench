# Build attempt 04 (failed)

The official Kerby 2.1.2 source passed the Maven 3.10.0 version check and the top-level Checkstyle step reported zero violations. The build then failed while compiling `kerby-asn1` with `release version 8 not supported`; no final benchmark image was produced.

The container had OpenJDK 21 selected as `java` while `javac` resolved to OpenJDK 17. This toolchain mismatch is now recorded; the next build pins `JAVA_HOME` and `PATH` to OpenJDK 17 so Maven and the compiler use one toolchain. The timed target and upstream source are unchanged.

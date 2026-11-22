# Build adjustment before the formal run

The first image build failed before any fuzzing. Upstream tftp-hpa's top-level Makefile generates `version.h` and lists it as a prerequisite for the `tftpd` build, but this profile invokes the component makefiles directly to restrict the build to the server. The profile now explicitly runs `make -C /src/tftp-hpa version.h` after configure and before the component builds. The corrected image build passed; only that image was used for preflight and the formal campaign.

The runner also uses `time.monotonic_ns()` for elapsed duration and retains UTC epoch timestamps separately. This change was made before the formal campaign.

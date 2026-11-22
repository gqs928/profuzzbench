# Excluded post-run merge attempt

The formal 30-minute campaign completed successfully. The first post-run merge command returned status 0 but Atheris/libFuzzer could not execute `harness/fuzz_frames.py` because the file lacked its executable bit. A second attempt set the bit, but libFuzzer used `/usr/bin/env python3` without the pinned venv on `PATH`; each replay subprocess failed to import Atheris. Both attempts produced zero corpus files, so neither is accepted as replay evidence. The original logs, zero exit codes/counts, and misleading first summary are preserved here for provenance.

The validation script now sets the executable bit, exports the venv first on `PATH`, requires a merge completion summary, rejects subprocess tracebacks, and rejects zero-output merges. `build.sh` also sets the executable mode for future rebuilds. The corrected merge is recorded at the parent result directory and is the only accepted merge evidence.

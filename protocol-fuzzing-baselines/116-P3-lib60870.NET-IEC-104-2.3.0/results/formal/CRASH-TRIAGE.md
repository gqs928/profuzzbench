# Crash candidate triage — lib60870.NET 2.3.0

The formal AFL++ run saved one artifact: `id:000000,sig:02,src:000288,time:563615,execs:15400819,op:havoc,rep:4` (20 bytes; SHA-256 `d6c1863e4946a19531b9e69b482cb0ffdd5e8d99536439d00d8989dfe296e6a3`). Signal 2 is SIGINT. The raw input remains in `afl-output/default/crashes/`; the formal queue replay and its counts are recorded separately.

Reproduction checks:

- The exact input passed through the uninstrumented v2.3.0 parser replay and returned `rejected` with process exit 0.
- A fresh AFL++/SharpFuzz run using the candidate as its sole initial seed brought up the forkserver, calibrated the input, completed its one-second window (21,070 executions), and exited 0 with zero crash artifacts and zero timeouts.

The signal was not reproduced. No root cause is confirmed, so the artifact remains preserved and is reported as a non-reproduced process-level candidate rather than being discarded or called a parser bug.

# Post-run replay adjustment

The formal AFLNet campaign completed before the replay-helper error. The original helper stopped after testcase `id:000029,src:000000,op:havoc,rep:128` (170,699 bytes) exceeded the IPv4 UDP payload limit and `sendto()` returned `EMSGSIZE`; it therefore did not classify the later queue entries, run post-smoke, or finish the seed hash check inside the original container command. The outer command exit 1 was a post-campaign replay failure, not a fuzzer crash or target finding.

The helper was updated after the campaign to classify oversize inputs as transport rejections, continue through the queue, and keep separate sent/rejected/other-error counts. It classified all 119 queue entries: 117 sent and two oversize inputs rejected before reaching the target, with zero other transport or response errors and the target alive. A separate post-run smoke returned valid DATA, and all 11 seed hashes passed. No fuzzing was rerun.

The build also initially failed before any fuzzing because direct component builds bypassed upstream's generated `version.h` target. The Dockerfile now invokes the top-level `make version.h` before component builds. The corrected image built successfully and was the only image used for preflight and the formal campaign; details are in `build-adjustment.md`.

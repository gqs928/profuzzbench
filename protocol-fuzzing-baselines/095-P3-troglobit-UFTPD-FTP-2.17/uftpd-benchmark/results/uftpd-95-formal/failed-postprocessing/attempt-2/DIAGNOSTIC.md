# Post-processing attempt 2

The suffix-based seed detection was corrected, and this pass parsed all 201 queue files and reproduced 16 LeakSanitizer exits. It still stopped early on 29 mutated PORT/EPRT commands because the replay helper tried to bind the mutated address before sending the command to UFTPD. That is a replay-tool limitation, not an UFTPD finding. The partial JSON and server log are kept here.

The current replay helper records local endpoint setup errors, then still sends the original mutated control bytes to the target. The final queue replay uses this version. No fuzz campaign was rerun.

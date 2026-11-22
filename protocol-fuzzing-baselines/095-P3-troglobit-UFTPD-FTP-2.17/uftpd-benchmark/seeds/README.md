# FTP session corpus

The eight CRLF-terminated FTP control-channel transcripts were inherited from the earlier UFTPD benchmark bundle. They are benchmark-authored sessions, not a corpus claimed to come from the upstream UFTPD release. `SHA256SUMS` fixes the exact bytes used for the formal run.

`seed_5_file_ops.raw` has one deliberate validity correction: it renegotiates the active data endpoint with a second `PORT` before `RETR`, because the earlier transcript reused the endpoint after `STOR`. The prior bytes are preserved at `results/failed-preflights/seed_5_file_ops-original.raw`, with the LeakSanitizer reproduction in the preflight evidence. This keeps both file-transfer command paths in the corpus while making the session conform to the server's one-transfer-per-data-connection behavior.

Replay sends each control command as its own FTP request/reply turn and opens the negotiated active or passive data socket for transfers. The data-channel handling prevents the harness from treating a missing FTP data peer as a target memory error.

# Post-run validation adjustment

The formal AFLNet campaign finished before the replay issue was found. Its result and duration were not rerun or changed.

The first queue-replay implementation stopped when a 78,272-byte testcase exceeded the maximum 65,507-byte IPv4 UDP payload. The replay helper was then changed to classify this EMSGSIZE case explicitly, continue with the remaining queue, and report sent, rejected, transport-error, response-error, and target-survival counts separately. The adjusted post-run replay accounted for all 195 queue entries: 194 sent, one transport-rejected, zero unexpected transport/response errors, and the target survived. A fresh valid-RRQ smoke and canonical seed hash check also passed.

The current run.sh uses monotonic elapsed time for future campaigns. This timing change was made after the formal run; the exact script used by the campaign is retained in script-snapshot/run.sh and matches the original build lock.

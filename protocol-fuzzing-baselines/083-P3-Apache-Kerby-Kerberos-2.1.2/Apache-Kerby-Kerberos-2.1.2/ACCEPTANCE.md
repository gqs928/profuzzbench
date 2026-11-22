# Acceptance — Apache Kerby 2.1.2 Kerberos message parser

## Target and seeds

The profile calls `KrbCodec.decodeMessage(ByteBuffer.wrap(data))` in process. It does not start a KDC listener, so AFLNet stability/bitmap, socket readiness, and network queue replay are not applicable. The timed run began with eight unmodified `.der` fixtures from Kerby 2.1.2's upstream codec tests plus one separately labeled known-finding AS-REQ. The runner copied only `.der` files; all nine initial hashes are recorded in `results/formal-30m/initial-seeds-SHA256SUMS.txt`.

## Runs

The final image compiled Kerby 2.1.2 from the official source archive with JDK 17 and Apache Maven 3.10.0, then ran Jazzer v0.30.0 with one CPU, a 3 GiB container memory cap, `max_len=1,048,575`, and `timeout=5` seconds per input. The 60-second preflight exited 0 after 61 engine seconds and 3,770,476 executions (61,811 exec/s, 867 MiB peak RSS).

The accepted formal campaign exited 0 after 1,801 engine seconds (1,805 seconds outer wall span): 141,803,002 executions, 5,814 new units, `cov=797`, `ft=2,858`, 78,735 exec/s average, and 841 MiB peak RSS. Jazzer reported 397 corpus entries at completion; 399 files are preserved on disk, including the original seeds and corpus files. The final `-merge=1` replay exited 0: 399 source corpus files were reduced to 315 merged files, producing `cov=801` and `ft=2,865`. Per-file SHA-256 manifests cover the original seeds, full campaign corpus, and merged corpus.

## Findings and limits

Five unfiltered parser failures are preserved under `results/findings/`: one empty-input `NullPointerException`, three `GeneralizedTime` format exceptions (invalid timezone, invalid fractional seconds, too-short time), and one malformed AS-REQ that triggers `ArrayIndexOutOfBoundsException` in `Asn1Flags.value2Flags`. The AS-REQ reproducer is SHA-256 `ad219b69a3c19472f7ad7ef02b35fa16fbf70bd221651287f1502c24928f1d11`; its stack and source path are in the finding report. Live KDC reachability was not tested.

To continue exploration after confirming these cases, the harness filters only empty inputs, the two documented exception types with a stack frame at `Asn1GeneralizedTime.toValue`, and `ArrayIndexOutOfBoundsException` with a stack frame at `Asn1Flags.value2Flags`. It counts them. The formal counts were `empty=1`, `generalized_time_format=146,623`, and `asn1_flags_index=314,960`; merge replay counts were 0, 4, and 6. The campaign is therefore bounded by these known failure families and must not be described as an unfiltered crash-free result. Any other runtime exception remains fail-fast.

The first formal attempt stopped at 739 seconds under an overly strict one-second timeout; the saved input passed ten independent replays in 741 ms. The second attempt found and saved the `Asn1Flags` failure at 777 seconds. Both attempts and the Maven transfer/build diagnostics are retained under `results/diagnostics/`; they are excluded from accepted formal metrics. The accepted run used a five-second input timeout.

**Benchmark status: passed with explicitly counted known-finding filters. Package validation passed; the accepted image and five superseded Kerby build images, plus three exited Kerby containers, were removed by exact ID after preserving image and cleanup evidence.**

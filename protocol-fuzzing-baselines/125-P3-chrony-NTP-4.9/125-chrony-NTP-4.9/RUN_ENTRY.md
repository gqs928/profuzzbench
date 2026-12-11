# Run entry: chrony NTP packet parser

- Target: chrony 4.9 `ntp_core.c:parse_packet()` and `ntp_ext.c:NEF_ParseField()`.
- Entry: `./run.sh OUTDIR DURATION_SECONDS SEED`.
- Transport: persistent loopback UDP client/server; each input reaches the original packet parser after UDP receive. The driver returns the parser result to the local peer.
- Environment: Docker image `chrony-ntp-packet-benchmark:4.9`; network isolated at container level; the UDP pair is loopback inside the container.
- Acceptance: see `UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md`. A 6-second short check and 1,801-second direct UDP campaign passed with no sanitizer report. One final replay input was intentionally outside the parser seam; all other inputs were classified and infrastructure errors were zero.
- Scope: this is direct UDP delivery to the parser, not a complete `chronyd` daemon or external NTP session.

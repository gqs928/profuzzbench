The accepted five-second network preflight is `paramiko-r2.jsonl.summary.json`: all 98 connections completed SSH identification and key exchange with no reported errors.

Other files in this directory are exploratory attempts. `paramiko-r1` varied one cipher not supported by Paramiko 4.0.0 and recorded the resulting client-side failures alongside 83 successful handshakes. `events-r2.jsonl` came from an initial hand-built KEXINIT packet that Dropbear rejected before key exchange. The final Paramiko run supersedes these harness attempts; they are not Dropbear vulnerability findings.

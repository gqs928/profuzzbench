# Status: completed with scope limitations

Linux 7.3.6 KCOV/KASAN and the LIO target modules were built in an isolated output tree and booted with rootless QEMU TCG. A patched LIO receive path enrolls its asynchronous worker in KCOV remote coverage. A guest fuzzer reached the target through a host TCP relay and exercised initial iSCSI Login Request parsing and negotiation.

The 1,800-second campaign completed 109,806 executions, collected 228,798,380 coverage entries, discovered 2,179 new PCs, and retained 62 corpus inputs. The target returned a Login Response for 99,273 inputs. Corpus replay completed for all 62 inputs; 59 received a Login Response. A fixed valid Login Request passed 100/100 post-run smoke attempts. No KASAN report, kernel warning, oops, or panic was observed.

Scope is limited to initial Login Request parsing/negotiation and response behavior. This does not cover a completed login session, authentication exchange, SCSI command PDUs, or the full initiator/target state machine. Three replay inputs did not receive a Login Response; they are retained and counted as rejected/no-response cases rather than replay failures hidden from the result.


Unified direct-entry short check passed on 2026-12-08 with system QEMU 11.1.3: guest ready, real relay traffic in both directions, KCOV activity, 18-input replay, exit 0. The prior matching-path 1,800-second campaign remains the formal result. See `ACCEPTANCE.md` and `results/direct-entry-short-20261208-system-qemu-r2/`.

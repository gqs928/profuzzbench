# 174 GoBGP BGP v4.11.0

Native GoBGP BGP peer service with an AFLNet loopback peer driver on TCP/179. The 2026-12-10 formal peer-FSM run completed 1,801 seconds / 6,626 executions. It retained six response states and found no new state; see `ACCEPTANCE.md` for exact results and scope.

Build with `./build.sh` and `./build-aflnet.sh`, then run `./run.sh OUTDIR DURATION_SECONDS SEED`. AFLNet 2.56b treats `-q` and `-s` as selector enums; the supplied SEED is recorded as metadata because AFLNet exposes no RNG seed option. Protocol smoke uses `python3 ./protocol-smoke.py`.

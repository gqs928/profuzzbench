# Status: complete (bounded receive-path scope)

The stable source tag is locked in `source-lock.json`. The Clang 21 ASan/UBSan formal round, frozen corpus replay, and post-run smoke passed. The measured scope is receive framing and opcode dispatch, not the login state machine or authentication; see `ACCEPTANCE.md` for counts and commands.


The unified direct-TCP entry is complete and formally verified for the receive-path scope. See `ACCEPTANCE.md`; retain the nonreproducible 11-second slow-unit observation.

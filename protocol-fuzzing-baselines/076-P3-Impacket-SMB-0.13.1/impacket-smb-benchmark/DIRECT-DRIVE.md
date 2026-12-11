# Direct SMB2/3 TCP driver

The direct entry starts the upstream Impacket 0.13.1 `SimpleSMBServer` on `127.0.0.1` and an ephemeral TCP port, enables SMB2, and passes each input to `SMBSERVER.processRequest` through Impacket's own RFC 1002 TCP framing and request handler. The harness runs the production request handler synchronously on the Atheris thread so Python bytecode coverage includes the server parser.

## Build and run

Run `./build.sh`, then `./run.sh OUTDIR DURATION_SECONDS SEED`. The host build uses the locked Impacket source archive, the Atheris and six wheels, the pinned direct profile requirements, and the packaged PyCryptodomeX runtime module. `Dockerfile.direct` provides the pinned Python image recipe.

The seed corpus includes valid SMB2 negotiate, session setup, tree connect, read/write, create, and compound request/response PDUs. A dedicated negotiate probe verifies one request is processed and that the server response is returned over TCP. Each fuzz input gets a new TCP connection and one RFC 1002 session frame. SMB1 inputs are skipped because SMB1 is outside the target profile.

## Findings and scope

Expected malformed wire-field rejections and explicit unsupported NTLM message-type guards are treated as protocol rejection paths. Other exceptions from the production Impacket request parser are saved in `findings/` with the exact input bytes and occurrence count; the fuzz campaign continues so the full requested duration can be measured. A run with saved target exceptions is finding-bearing and must not be described as a clean pass.

This profile covers the Impacket SMB2/3 TCP server request-processing path and parser behavior. It does not claim SMB1, a Windows server, authenticated share access, or a complete SMB client workflow. The historical in-process Atheris campaign remains separate evidence and does not establish TCP service coverage.

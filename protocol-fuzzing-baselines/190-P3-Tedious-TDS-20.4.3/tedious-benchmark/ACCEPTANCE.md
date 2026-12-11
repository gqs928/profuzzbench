# Acceptance and recovery status: Tedious 20.4.3

## Target scope

The harness invokes the production `Parser` exported by `source/package/lib/token/stream-parser.js`, with input bytes supplied directly to the TDS token-stream parser. This covers token dispatch and token-specific response parsing. It does not include TDS packet framing, a live SQL Server connection, LOGIN7, or client session state.

## Source recovery

The numbered package and source directory were absent locally. The official npm registry metadata and tarball for `tedious@20.4.3` were recovered on 2026-12-09. Its npm SHA-1 and SHA-512 integrity are preserved in `source-lock.json`; the archive SHA-256 and package file hashes are recorded there too. Jazzer.js 4.0.0 and the Tedious runtime dependency graph are locked in `pnpm-lock.yaml`.

## Short direct-parser checks (2026-12-09)

- A valid DONE token was passed through the production parser without error.
- Fresh Jazzer check with the four diagnostic seeds reached `Parser.end()` and threw `Error: unexpected end of data` on the truncated ERROR token. It executed 2 units, retained the exact crashing input under `results/direct-drive-short-20261209/artifacts/`, and exited 77.
- A fresh run with only the valid DONE seed mutated it to a one-byte unknown token, reached `Parser.readToken()`, retained the sample under `results/direct-drive-valid-seed-short-20261209/artifacts/`, executed 3 units, and exited 77. These parser exceptions are preserved as findings; the short checks are not reported as clean passes.

## Reused historical formal evidence

The surviving acceptance/index summaries report a Tedious 20.4.3 formal run with 3,126 inputs, 3,127 replay executions, a 100-run smoke, 16 unexpected exception sites, and 21 retained samples. That profile targets the same in-process TDS token parser, so its formal campaign is applicable to this parser scope. The original formal log and corpus were not recovered with the missing numbered package; this recovery does not claim to reproduce their raw artifacts. The current short-check exceptions are recorded independently and are not silently equated with specific historical samples.

## Rebuild

```sh
./build.sh
./run.sh OUTDIR DURATION_SECONDS SEED
```

The entry forwards the requested seed to Jazzer.js and stores its exit code and findings in `OUTDIR`. An exit of 77 with a parser exception is a finding, not a clean pass.

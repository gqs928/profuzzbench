# 144: TinyDTLS DTLS validation bundle

## 40-minute runtime validation result

**Status: complete within the documented runtime-validation scope.** The 13-target report records approximately 2,400 seconds per target, container exit code 0, and no unique crashes. Exim, Pure-FTPd, and OpenSSL each recorded one unique hang; direct follow-up did not reproduce a persistent hang. Coverage-corpus replay and coverage-rate reporting were skipped and are outside this completion status.

- Workbook version: `snapshot 2026-10-19`.
- Includes the target Dockerfiles, run scripts and patches from the local `profuzzbench-updated` checkout, its pinned upstream revision table, and the available 40-minute AFLNet validation records.
- Validation scope is the runtime check documented in `provenance/AFLNET_40MIN_VALIDATION.md`; that check skipped coverage replay. The bundle does not claim a separate formal campaign or complete replay acceptance.
- Upstream source archives are not vendored in this bundle. The target Docker build definitions retrieve their pinned source inputs.
- Review the per-target run summaries and exit records under `results/`; a recorded runtime alone is not evidence of nonzero fuzz executions.

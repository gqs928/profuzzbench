# Excluded preflight — seed corpus polluted by build smoke

The 60-second command exited 0, but its initial corpus contained 90 files instead of the 13 declared by `seeds-manifest.json`. The build smoke had written libFuzzer-generated inputs back to the canonical seed directory. Do not use this run as the accepted preflight. A new preflight using manifest-verified seeds is required.

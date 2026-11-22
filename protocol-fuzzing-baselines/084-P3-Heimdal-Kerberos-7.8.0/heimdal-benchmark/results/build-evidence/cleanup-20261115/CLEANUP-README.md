# Heimdal Docker cleanup evidence

The candidate archive passed ZIP CRC validation and SHA-256 `bbd2d9a320d7ef694d031a612fd6056619b218dc257089e688e1ab2aa33d01b3` before cleanup. The stopped formal container and dedicated Heimdal image were removed by exact ID. The Ubuntu 24.04 base tag was verified to remain. No global image or cache prune was run.

Docker image accounting went from 1.472 GB to 494.4 MB after deleting the 1,055,879,045-byte Heimdal image. A private, Heimdal-description-filtered BuildKit prune removed four cache records and reported 79.95 MB. A later exact-cache prune request was not executed because automatic approval review could not complete under the account usage limit. Some Heimdal-related private cache records therefore remain; the unrelated cache store was left intact.

Files named `*-before*` and `*-after*` preserve inventories, inspect output, command output, and storage summaries. `buildkit-cache-prune-attempt-01-parse-error.txt` and `buildkit-cache-profile-prune-output.txt` retain rejected filter syntax attempts as diagnostics.

# Samba 4.25.1 LZXpress Fuzz Baseline

This package records recommended-order item 139, using the official Samba 4.25.1 release archive (`upstream/samba-4.25.1.tar.gz`, SHA-256 `7f367545bca69aa96897628f82f0f04d4b66b3bcb36cb978b9bb952c4b4c428d`). The full Waf build could not configure in this non-ASCII workspace because the bundled legacy Waf encoded the path as Latin-1. The package therefore builds Samba's upstream `lib/compression/lzxpress.c` behind a small libFuzzer entry point.

The target covers the SMB LZXpress compression decoder only. It does not parse SMB messages, negotiate an SMB session, or start a Samba server. See `ACCEPTANCE.md` for formal run evidence and scope.

No Docker image was created for this item because the Docker daemon was unavailable.

# Samba 4.25.1 SMB Baseline

This package contains two separately reported fuzzing profiles for the official Samba 4.25.1 release source (`upstream/samba-4.25.1.tar.gz`, SHA-256 `7f367545bca69aa96897628f82f0f04d4b66b3bcb36cb978b9bb952c4b4c428d`).

## Package entry: SMB2 service path

Run `./run.sh OUTDIR DURATION_SECONDS SEED` to build or use a Samba 4.25.1 `smbd`, start an isolated loopback service, and mutate SMB2 NEGOTIATE requests over TCP. The wrapper verifies the server version, records request/response counters, and cleans up the service. Use an empty output directory. `SAMBD_BIN=/path/to/smbd` can select an existing Samba 4.25.1 build; otherwise the wrapper builds from the included source in an ASCII `/tmp` path.

Building requires the normal Samba compiler and development prerequisites for a minimal file-server build on Debian/Kali amd64. The package includes a Debian `libcrypt-dev` package as a fallback for its headers; `dpkg-deb` is needed to extract it. The runtime `libcrypt.so.1` and the other Samba build dependencies must be available on the host. Set `SAMBA_USE_BUNDLED_LIBCRYPT_DEV=1` to exercise the included header package even when system headers are installed, or set `LIBCRYPT_DEV_ROOT` to a custom extracted header root. `SAMBA_DIRECT_BUILD=/tmp/path` can retain and reuse a build tree.

The package-level wrapper passed a two-second short check; the results and build logs are saved under `results/`. The existing 1,800-second SMB service-path campaign is documented in `ACCEPTANCE.md` and `results/direct-smb-formal-30m-20261207/`. This service driver is black-box and has no source-coverage feedback.

## Separate in-process profile: LZXpress decoder

The existing libFuzzer profile calls Samba's `lzxpress_decompress()` through `fuzz/fuzz_lzxpress.c`. Its formal run and corpus replay are documented in `ACCEPTANCE.md`. Static source review found no direct call from the SMB server request path to that decoder. Therefore the SMB service results do not claim network coverage of LZXpress; keep the two profiles and their findings separate.

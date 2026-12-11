# Package-level direct driver

From this directory, run:

```sh
./run.sh OUTDIR DURATION_SECONDS SEED
```

`OUTDIR` must be empty. The wrapper builds the included Samba 4.25.1 source in an ASCII `/tmp` directory when `SAMBD_BIN` is unset, verifies the server version, starts the server on loopback, sends mutated SMB2 NEGOTIATE requests, records counts/logs, and cleans up. An existing Samba 4.25.1 server can be supplied with `SAMBD_BIN=/path/to/smbd`. `SAMBA_DIRECT_BUILD=/tmp/path` retains the server build for reuse.

The included `build-support/libcrypt-dev_1%3a4.5.2+20251210-1_amd64.deb` provides a fallback `crypt.h` when system `libcrypt-dev` headers are absent. The wrapper extracts it with `dpkg-deb`; set `SAMBA_USE_BUNDLED_LIBCRYPT_DEV=1` to select it explicitly, or use `LIBCRYPT_DEV_ROOT=/path/to/extracted/root`. The host still needs the normal Samba build prerequisites and `libcrypt.so.1` runtime.

The network driver reaches Samba's SMB2 service path, not `lzxpress_decompress()`. The in-process LZXpress profile is separate. See `ACCEPTANCE.md` for short and formal results, diagnostics, and scope limits.

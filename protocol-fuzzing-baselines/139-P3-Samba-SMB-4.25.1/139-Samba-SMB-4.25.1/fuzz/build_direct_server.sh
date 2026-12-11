#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
if [[ $# -ne 1 ]]; then echo "usage: $0 EMPTY_ASCII_BUILD_DIRECTORY" >&2; exit 2; fi
BUILD=$1
[[ "$BUILD" == /tmp/* || "$BUILD" == /var/tmp/* ]] || { echo "build directory must be under an ASCII temporary path" >&2; exit 2; }
mkdir -p "$BUILD"
SOURCE="$BUILD/samba-4.25.1"
if [[ ! -x "$SOURCE/configure" ]]; then
  [[ -z "$(find "$BUILD" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "build directory contains no reusable source tree: $BUILD" >&2; exit 2; }
  tar -xf "$ROOT/upstream/samba-4.25.1.tar.gz" -C "$BUILD"
fi
[[ -x "$SOURCE/configure" ]] || { echo "Samba source configure script missing" >&2; exit 1; }
if [[ ${SAMBA_USE_BUNDLED_LIBCRYPT_DEV:-0} == 1 ]]; then
  USE_BUNDLED_CRYPT=1
elif [[ -n ${LIBCRYPT_DEV_ROOT:-} ]]; then
  CRYPT_DEV_ROOT=$LIBCRYPT_DEV_ROOT
  USE_BUNDLED_CRYPT=0
elif [[ -f /usr/include/crypt.h ]]; then
  CRYPT_DEV_ROOT=/usr
  USE_BUNDLED_CRYPT=0
else
  USE_BUNDLED_CRYPT=1
fi
if [[ $USE_BUNDLED_CRYPT -eq 1 ]]; then
  DEB="$ROOT/build-support/libcrypt-dev_1%3a4.5.2+20251210-1_amd64.deb"
  [[ -f "$DEB" ]] || { echo "bundled libcrypt-dev package missing: $DEB" >&2; exit 1; }
  command -v dpkg-deb >/dev/null || { echo "dpkg-deb is required to extract bundled libcrypt-dev" >&2; exit 1; }
  CRYPT_ROOT="$BUILD/libcrypt-dev-root"
  mkdir -p "$CRYPT_ROOT"
  dpkg-deb -x "$DEB" "$CRYPT_ROOT"
  CRYPT_DEV_ROOT="$CRYPT_ROOT/usr"
fi
[[ -f "$CRYPT_DEV_ROOT/include/crypt.h" ]] || { echo "libcrypt development header missing; install libcrypt-dev, set LIBCRYPT_DEV_ROOT, or enable bundled headers with SAMBA_USE_BUNDLED_LIBCRYPT_DEV=1" >&2; exit 1; }
CRYPT_SHIM="$BUILD/libcrypt-link"
mkdir -p "$CRYPT_SHIM"
CRYPT_RUNTIME=
for candidate in /usr/lib/x86_64-linux-gnu/libcrypt.so.1 /lib/x86_64-linux-gnu/libcrypt.so.1; do
  if [[ -r "$candidate" ]]; then CRYPT_RUNTIME=$candidate; break; fi
done
[[ -n "$CRYPT_RUNTIME" ]] || { echo "libcrypt.so.1 runtime library missing" >&2; exit 1; }
ln -sf "$CRYPT_RUNTIME" "$CRYPT_SHIM/libcrypt.so"
export CPPFLAGS="-I$CRYPT_DEV_ROOT/include ${CPPFLAGS:-}"
export CFLAGS="-I$CRYPT_DEV_ROOT/include ${CFLAGS:-}"
export LDFLAGS="-L$CRYPT_SHIM ${LDFLAGS:-}"
export LIBRARY_PATH="$CRYPT_SHIM${LIBRARY_PATH:+:$LIBRARY_PATH}"
CONFIG_SIGNATURE="$(sha256sum "$CRYPT_DEV_ROOT/include/crypt.h" | cut -d' ' -f1)|samba-4.25.1-minimal-smbd-v2"
CONFIG_REUSE=0
if [[ -f "$BUILD/.configure-options" ]] && [[ $(cat "$BUILD/.configure-options") == "$CONFIG_SIGNATURE" ]]; then CONFIG_REUSE=1; fi
(
  cd "$SOURCE"
  if [[ $CONFIG_REUSE -eq 0 ]]; then
    ./configure --without-ad-dc --without-ads --without-ldap --without-pam \
      --without-json --without-libarchive --without-cluster-support --without-ldb-lmdb --disable-python \
      --without-acl-support --with-shared-modules='!vfs_snapper' \
      > "$BUILD/configure.log" 2>&1
    printf '%s' "$CONFIG_SIGNATURE" > "$BUILD/.configure-options"
  fi
  make -j2 > "$BUILD/build.log" 2>&1
)
SMBD="$SOURCE/bin/default/source3/smbd/smbd"
[[ -x "$SMBD" ]] || { echo "Samba 4.25.1 smbd build output missing" >&2; exit 1; }
printf 'smbd=%s\n' "$SMBD"

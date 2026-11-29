#!/bin/sh

# Fetch new corpus from oss-fuzz and update the repository. Make sure you commit first!

# Before running you need to set up gcloud auth

set -x
set -e

FUZZERS=$(make list-fuzz-targets)

rm -rf dl
mkdir dl
for F in $FUZZERS; do
    wget -O dl/$F.zip https://storage.googleapis.com/dropbear-backup.clusterfuzz-external.appspot.com/corpus/libFuzzer/dropbear_$F/public.zip
done

# need to use "xargs -n 200" to avoid "argument list too long"
for F in $FUZZERS; do
	# 40 characters is a hash - those filenames came from a previous corpus
	# we want to keep manually named files which are handcrafted seeds
    (echo $F/???????????????????????????????????????? | xargs -n 200 rm) || true
	# unzip overwrite, quiet
    mkdir -p $F
    (cd $F; unzip -o -q ../dl/$F.zip)
done

hg addremove $FUZZERS

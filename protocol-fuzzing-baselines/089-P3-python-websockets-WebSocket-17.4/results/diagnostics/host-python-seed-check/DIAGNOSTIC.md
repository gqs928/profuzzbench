# Excluded preflight command: host Python used instead of pinned venv

A local shell check invoked `python3 prepare-seeds.py --verify` before the Docker preflight. It imported the host's `/usr/lib/python3/dist-packages/websockets` version instead of the pinned 17.4 source and failed because that unrelated version does not export the `CLOSE` symbol used by the generator. No fuzzer was started, no result directory was created, and canonical seeds were unchanged.

The benchmark runner now sets `PYTHONPATH` to the extracted pinned `websockets-17.4/src` before invoking seed verification and the Atheris harness. Build smoke already ran inside that same target-version environment.

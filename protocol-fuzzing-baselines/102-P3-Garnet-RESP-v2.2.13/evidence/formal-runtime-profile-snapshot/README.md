# Formal-run runtime profile snapshot

This directory was extracted from the exact Garnet image used for the formal fuzz run (`sha256:3f71457aef3b3b7a7ff6154e71fddb04e9d8b2936413a56624ca5fdcea1db852`). It preserves the runtime profile, seeds, target parser support, and `/opt/garnet/locks` files. `locks/RUNTIME-SHA256SUMS` binds the shipped formal target and runtime scripts to that image.

The formal image's queue replay helper used a fixed 1.5-second receive timeout. After the formal run, the profile added a configurable timeout (default remains 1.5 seconds) and `triage_hangs.py`; the 6-second queue and hang-candidate replays used that updated helper and a rebuilt image. No fuzz campaign was repeated. The top-level `profile/` directory contains the current reproducible profile; this snapshot exists to preserve exact formal-run provenance.

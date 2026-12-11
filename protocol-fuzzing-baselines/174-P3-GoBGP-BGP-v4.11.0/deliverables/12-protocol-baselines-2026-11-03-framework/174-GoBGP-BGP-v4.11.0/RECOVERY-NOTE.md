# Recovery note

The indexed 174 archive was not present in the extracted delivery directory. This package reconstructs the pinned GoBGP v4.11.0 source tree and binary alongside the BGP service harness and AFLNet BGP support copied from the recovered 173 package. The GoBGP binary reports the locked version; source commit and binary hash are recorded in `source-lock.json`.

The prior formal evidence in the batch notes is a parser-only Go fuzz campaign. It is preserved as historical component evidence and is not represented as a peer-session campaign. The original raw formal log and corpus were unavailable during recovery. The new direct-drive runs and their failure status are captured in `ACCEPTANCE.md` and `results/`.

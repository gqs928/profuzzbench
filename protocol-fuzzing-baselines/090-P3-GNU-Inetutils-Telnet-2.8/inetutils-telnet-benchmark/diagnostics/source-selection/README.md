# Rejected source probe

The official GNU FTP `inetutils-v2.8-src.tar.gz` is a 621 KB source snapshot, not the full release tarball. Inspection showed it lacks generated `configure` files and the `gnulib/gnulib-tool` checkout needed by `bootstrap --gen`; the first isolated Docker builds failed before target compilation. This artifact and signature are retained as diagnostic provenance only. The benchmark builds from the full signed GNU release archive `inetutils-2.8.tar.gz` instead.

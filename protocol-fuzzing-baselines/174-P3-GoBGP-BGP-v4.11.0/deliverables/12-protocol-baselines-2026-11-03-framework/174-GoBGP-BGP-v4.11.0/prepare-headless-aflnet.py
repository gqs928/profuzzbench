#!/usr/bin/env python3
"""Use AFLNet's built-in DOT writer without linking a distro Graphviz ABI."""
from pathlib import Path
import sys

root = Path(sys.argv[1])
makefile = root / "Makefile"
text = makefile.read_text()
for old, new in (
    ("-lgvc -lcgraph", ""),
    ("afl-fuzz: afl-fuzz.c $(COMM_HDR) aflnet.o aflnet.h | test_x86",
     "afl-fuzz: afl-fuzz.c $(COMM_HDR) aflnet.o graphviz_stub.o aflnet.h | test_x86"),
    ("$(CC) $(CFLAGS) $@.c aflnet.o -o $@ $(LDFLAGS)",
     "$(CC) $(CFLAGS) $@.c aflnet.o graphviz_stub.o -o $@ $(LDFLAGS)"),
):
    if old not in text:
        raise SystemExit(f"expected AFLNet Makefile text not found: {old}")
    text = text.replace(old, new, 1)
rule = "graphviz_stub.o: graphviz_stub.c graphviz_stub.h\n\t$(CC) $(CFLAGS) -c $< -o $@"
anchor = "$(CC) $(CFLAGS) $@.c aflnet.o graphviz_stub.o -o $@ $(LDFLAGS)"
if anchor not in text:
    raise SystemExit("expected patched AFLNet link command not found")
text = text.replace(anchor, anchor + "\n\n" + rule, 1)
makefile.write_text(text)

source = root / "afl-fuzz.c"
text = source.read_text()
if "#include <graphviz/gvc.h>" in text:
    text = text.replace("#include <graphviz/gvc.h>", '#include "graphviz_stub.h"', 1)
elif '#include "graphviz_stub.h"' not in text:
    raise SystemExit("Graphviz include not found in AFLNet")
source.write_text(text)

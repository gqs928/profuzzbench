#!/usr/bin/env python3
import json
import sys
from pathlib import Path

from fuzz_target import TestOneInput
import telnetlib3

seeds = Path(sys.argv[1])
cases = []
for path in sorted(seeds.glob("*.bin")):
    data = path.read_bytes()
    TestOneInput(data)
    cases.append({"name": path.name, "bytes": len(data)})
result = {"passed": True, "target_version": telnetlib3.__version__,
          "import_file": telnetlib3.__file__, "cases": cases}
print(json.dumps(result, indent=2))

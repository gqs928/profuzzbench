#!/usr/bin/env python3
"""Build a normal-server Dragonfly entrypoint from the cached AFL build objects."""
from __future__ import annotations

import json
import os
import re
import shlex
import subprocess
from pathlib import Path


SOURCE = Path("/src/dragonfly")
BUILD = SOURCE / "build-opt"
MAIN_OBJECT = "src/server/CMakeFiles/dragonfly.dir/dfly_main.cc.o"
SMOKE_OBJECT = "/tmp/dfly_main_smoke.o"


def main() -> int:
    env = os.environ.copy()
    env["AFL_USE_ASAN"] = "1"
    commands = json.loads((BUILD / "compile_commands.json").read_text())
    entry = next(row for row in commands if row["file"].endswith("/src/server/dfly_main.cc"))
    compile_args = shlex.split(entry["command"])
    compile_args = [arg for arg in compile_args if arg != "-DUSE_AFL"]
    object_index = compile_args.index("-o")
    compile_args[object_index + 1] = SMOKE_OBJECT
    subprocess.run(compile_args, cwd=BUILD, env=env, check=True)

    lines = subprocess.check_output(
        ["ninja", "-t", "commands", "dragonfly"], cwd=BUILD, text=True
    ).splitlines()
    link = next(line for line in reversed(lines) if " -o dragonfly " in line)
    link = link.removeprefix(": && ").removesuffix(" && :")
    link = link.replace(MAIN_OBJECT, SMOKE_OBJECT, 1)
    link, count = re.subn(r"(?<=\s)-o dragonfly(?=\s)", "-o dragonfly-smoke", link, count=1)
    if count != 1:
        raise RuntimeError("could not redirect cached Dragonfly link output")
    subprocess.run(["bash", "-o", "pipefail", "-c", link], cwd=BUILD, env=env, check=True)
    target = BUILD / "dragonfly-smoke"
    if not target.is_file() or target.stat().st_size < 50_000_000:
        raise RuntimeError("smoke target was not linked as a Dragonfly executable")
    print(f"linked {target} ({target.stat().st_size} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

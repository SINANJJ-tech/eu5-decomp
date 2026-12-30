#!/usr/bin/env python3
"""Compiles every rebuilt function on its own. Needs clang 16 or newer on x86-64. Does not need the game and does not prove behaviour."""
import pathlib
import subprocess
import sys

root = pathlib.Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else pathlib.Path(__file__).resolve().parent.parent
bad = 0
files = sorted((root / "src").rglob("*.cpp"))
for f in files:
    r = subprocess.run(["clang++", "--target=x86_64-unknown-linux-gnu", "-std=c++20", "-O2", "-ffreestanding", "-nostdinc",
                        "-fno-exceptions", "-fno-rtti", "-Wall", "-Werror", "-fsyntax-only", str(f)], capture_output=True, text=True, timeout=60)
    if r.returncode:
        bad += 1
        print(f.relative_to(root), r.stderr[:600])
print(f"{len(files) - bad} of {len(files)} files compile")
sys.exit(bool(bad))

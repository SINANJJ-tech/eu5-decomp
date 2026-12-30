#!/usr/bin/env python3
"""Shows an open function from open_functions.csv in your own copy of the game, with numbered instructions.

    python3 tests/locate.py PATH/TO/eu5.exe NAME

The output is for your eyes only. Never paste it into an issue, a pull request or a file in this repository.
The numbers are the ones to use under "symbols" in tests/fingerprints.csv, see tests/README.md.
"""
import csv
import hashlib
import sys
from pathlib import Path

import check_behaviour as c

ROOT = Path(__file__).resolve().parent.parent


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    exe, name = sys.argv[1:]
    row = next((r for r in csv.DictReader(open(ROOT / "open_functions.csv", newline="")) if r["name"] == name), None)
    if not row:
        sys.exit(f"{name} is not in open_functions.csv")
    with open(exe, "rb") as f:
        if hashlib.sha256(f.read()).hexdigest() != c.GAME_SHA256:
            sys.exit(f"Wrong game version. The open functions are from {c.GAME_VERSION}.")
    import engine as g
    pe = g.load_game(exe)
    key = (int(row["size"]), row["sha256"])
    at = c.find(pe, {key}).get(key)
    if at is None:
        sys.exit("Not found in the game file.")
    print("For your own use only. Do not publish this output.\n")
    for n, op in enumerate(g.Decoder(64, pe.bytes(at, key[0]), ip=g.IMG + at)):
        outside = ""
        if op.op0_kind == g.K.NEAR_BRANCH64 and not g.IMG + at <= op.near_branch_target < g.IMG + at + key[0]:
            outside = "   <- outside function, needs a name"
        elif op.is_ip_rel_memory_operand:
            outside = "   <- game data, needs a name"
        print(f"{n:4}  {op.ip:x}  {op}{outside}")


if __name__ == "__main__":
    main()

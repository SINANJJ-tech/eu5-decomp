#!/usr/bin/env python3
"""Tests the rebuilt functions against the original in your own copy of the game.

    python3 tests/check_behaviour.py PATH/TO/eu5.exe [FUNCTION ...] [--cases N] [--jobs N]

The game is only read, never started or changed. Each function is found by the SHA-256 of its machine code, so no
addresses are published. Needs Linux on x86-64, Python 3.10 or newer, clang and lld 16 or newer, and:
    pip install -r tests/requirements.txt
"""
import argparse
import csv
import hashlib
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
GAME_VERSION = "1.4.8"
GAME_SHA256 = "650c922ea6275d90ca960c6fc8821aa7fe7e7d22b893180277e7f1d7746384d5"
BASE = 0x30000000
FLAGS = ("-std=c++20 -O2 -ffreestanding -nostdinc -fno-exceptions -fno-rtti -fno-stack-protector -fno-pic -mcmodel=large "
         "-fno-unwind-tables -fno-asynchronous-unwind-tables -mno-red-zone -ffunction-sections").split()


def find(pe, wanted):
    """{(size, hash): offset} using the exe's own function table, then a slower scan for what is missing there."""
    found = {}
    sizes = {size for size, _ in wanted}
    table, length = pe.pdata
    raw = pe.bytes(table, length)
    for i in range(0, len(raw) - 11, 12):
        start, end, _ = struct.unpack_from("<III", raw, i)
        if end - start in sizes:
            key = (end - start, hashlib.sha256(pe.bytes(start, end - start)).hexdigest())
            if key in wanted:
                found.setdefault(key, start)
    missing = wanted - set(found)
    if missing:
        name, start, size, offset, stored = next(x for x in pe.sec if x[0] == ".text")
        code = pe.bytes(start, stored)
        for size in {s for s, _ in missing}:
            hashes = {h for s, h in missing if s == size}
            for at in range(0, len(code) - size, 16):
                h = hashlib.sha256(code[at:at + size]).hexdigest()
                if h in hashes:
                    found.setdefault((size, h), start + at)
    return found


def build(name, file, symbols):
    """Compiles one rebuilt function and points its external names at the matching places in the game."""
    with tempfile.TemporaryDirectory() as tmp:
        d = Path(tmp)
        (d / "link.ld").write_text("".join(f"{k} = {v:#x};\n" for k, v in symbols.items()) + f"""SECTIONS {{ . = {BASE};
 .text : {{ *(.text.{name}) *(.text*) }} .rodata : {{ *(.rodata* .lrodata*) }}
 .data : {{ *(.data*) *(.bss*) *(.ldata*) *(.lbss*) *(COMMON) }}
 ASSERT(SIZEOF(.data) == 0, "static storage") ASSERT({name} == {BASE}, "wrong entry") }}
""")
        for cmd in (["clang++", "--target=x86_64-unknown-linux-gnu", *FLAGS, "-c", str(ROOT / file), "-o", "a.o"],
                    ["ld.lld", "--oformat=binary", "-T", "link.ld", "-e", name, "a.o", "-o", "a.bin"]):
            r = subprocess.run(cmd, cwd=d, capture_output=True, text=True)
            if r.returncode:
                raise ValueError(f"{cmd[0]} failed: {r.stderr[:500]}")
        return (d / "a.bin").read_bytes()


def one(job):
    exe, row, start, cases = job
    import engine as g
    pe = g.load_game(exe)
    body = pe.bytes(start, int(row["size"]))
    ops = list(g.Decoder(64, body, ip=g.IMG + start))
    symbols = {}
    for item in filter(None, row["symbols"].split(";")):
        # NAME=N+K means: the place that instruction N of the original refers to, plus K bytes.
        name, n, plus = re.fullmatch(r"(\w+)=(\d+)([+-]\d+)", item).groups()
        op = ops[int(n)]
        near = op.op0_kind == g.K.NEAR_BRANCH64
        if not near and not op.is_ip_rel_memory_operand:
            return row["name"], "error", "fingerprints.csv does not fit this function"
        symbols[name] = (op.near_branch_target if near else op.ip_rel_memory_address) + int(plus)
    g.ONEARG = {symbols[n] for n in row["one_argument"].split(";") if n}
    try:
        image = build(row["name"], row["file"], symbols)
        f, corpus, _ = g.qualify({"rva": hex(start)}, body)
        r = g.fulltest(f, image, corpus, cases)
    except g.Skip as x:
        return row["name"], "error", "the test cannot judge this function: " + str(x)
    except ValueError as x:
        return row["name"], "error", str(x)
    if r["first_failure"]:
        return row["name"], "FAILED", f"case {r['case']}: {r['first_failure']}"
    text = f"{r['pairs']} cases, {r['number_arguments']} with plain numbers as arguments, {r['edges']} of {r['of']} branch directions"
    if not r["number_arguments"]:
        return row["name"], "partly", text + ". The original cannot handle zero or other plain numbers as arguments here, so those cases did not run"
    return row["name"], "passed", text


def main():
    a = argparse.ArgumentParser(description="Test rebuilt functions against your own copy of the game.")
    a.add_argument("exe")
    a.add_argument("names", nargs="*")
    a.add_argument("--cases", type=int, default=2000)
    a.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    o = a.parse_args()
    if not os.path.isfile(o.exe):
        sys.exit(f"Not found: {o.exe}")
    for tool in ("clang++", "ld.lld"):
        if not shutil.which(tool):
            sys.exit(f"{tool} is missing. Install clang and lld.")
    try:
        import engine as g
    except ImportError as x:
        sys.exit(f"{x}. Run: pip install -r tests/requirements.txt")
    with open(o.exe, "rb") as f:
        digest = hashlib.file_digest(f, "sha256").hexdigest() if hasattr(hashlib, "file_digest") else hashlib.sha256(f.read()).hexdigest()
    if digest != GAME_SHA256:
        sys.exit(f"Wrong game version. These functions are from {GAME_VERSION} (Windows, Steam). Your eu5.exe is a different file:\n"
                 f"  expected SHA-256 {GAME_SHA256}\n  yours            {digest}")
    rows = list(csv.DictReader(open(HERE / "fingerprints.csv", newline="")))
    if o.names:
        unknown = set(o.names) - {r["name"] for r in rows}
        if unknown:
            sys.exit("No fingerprint for: " + ", ".join(sorted(unknown)))
        rows = [r for r in rows if r["name"] in o.names]
    at = find(g.load_game(o.exe), {(int(r["size"]), r["sha256"]) for r in rows})
    lost = [r["name"] for r in rows if (int(r["size"]), r["sha256"]) not in at]
    if lost:
        sys.exit("Not found in the game file: " + ", ".join(lost))
    bad = partly = 0
    with ProcessPoolExecutor(o.jobs) as ex:
        jobs = [(o.exe, r, at[int(r["size"]), r["sha256"]], o.cases) for r in rows]
        for name, state, text in ex.map(one, jobs):
            bad += state not in ("passed", "partly")
            partly += state == "partly"
            print(f"{state:7} {name}: {text}", flush=True)
    print(f"{len(rows) - bad - partly} of {len(rows)} functions passed" + (f", {partly} only partly tested" if partly else ""))
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()

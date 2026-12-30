#!/usr/bin/env python3
"""Fail if the tree holds things that must not be published. Reads files only; never runs them.

Usage: check_content.py [ROOT]
"""
import os
import re
import sys

ALLOWED = {".cpp", ".h", ".hpp", ".md", ".py", ".json", ".yml", ".yaml", ".html", ".css", ".js", ".txt", ".csv", ".cmake"}
ALLOWED_NAMES = {".gitignore", ".gitattributes", "LICENSE"}
MAX_BYTES = 1_000_000
CODE = {".cpp", ".h", ".hpp"}
REG = r"%?(?:[re]?(?:[abcd]x|[sd]i|[sb]p)|[abcd][lh]|(?:si|di|sp|bp)l|r(?:[89]|1[0-5])[dwbl]?|[xy]mm\d{1,2})\b"
MEM = r"(?:(?:byte|[dqtf]?word|xmmword|ymmword)\s+(?:ptr\s+)?)?(?:[c-gs]s:)?\[[^\]\n]{2,60}\]"
OPS = (r"v?(?:mov|cmov|cvt|p?cmp|u?comis|p?xor|p?and|p?or|p?add|p?sub|p?test|i?mul|i?div|sqrt|min|max|shuf|punpck|unpck|"
       r"lea|adc|sbb|sh[lr]|sa[lr]|ro[lr]|bt|bs[fr]|xchg|xadd|lock|rep)[a-z0-9]{0,6}")
# One machine instruction on a line. In front of it may stand quote or comment marks, a number, an address and bytes.
# tests/locate.py prints such lines.
INSTRUCTION = (r"(?im)^[^\w\n]{0,20}(?:\d{1,5}[^\w\n]{1,10})?(?:(?:0x)?[0-9a-f]{4,16}h?[^\w\n]{1,10})?(?:[0-9a-f]{2} +){0,15}"
               rf"(?:{OPS}\s+(?:{REG}|{MEM})\s*,\s*(?:{REG}|{MEM}|[-$]?[0-9])"
               rf"|(?:push|pop|call|jmp|inc|dec|neg|not|i?mul|i?div|set[a-z]{{1,3}})\s+(?:{REG}|{MEM})[^\w\n]*(?:<-.*)?$"
               r"|(?:call|jmp|j[a-z]{1,3})\s+(?:short\s+|near\s+)?(?:0x)?[0-9a-f]{6,16}h?\b)")
ANY_TEXT = [
    (r"/home/[a-z0-9_-]+/|/Users/[A-Za-z0-9_.-]+/|[A-Z]:\\Users\\", "a path from someone's computer"),
    (r"-----BEGIN [A-Z ]*PRIVATE KEY-----|\bgh[pousr]_[A-Za-z0-9]{30,}|\bsk-[A-Za-z0-9_-]{20,}", "a key or token"),
    (r"(?:\b[0-9A-Fa-f]{2} ){12,}", "a run of raw bytes"),
    (r"(?im)^\s*(?:0x)?(?:14[0-9a-f]{7}|0{7}14[0-9a-f]{7}):?\s+\S", "a disassembly listing"),
    (INSTRUCTION, "disassembly, such as the output of tests/locate.py"),
]
CODE_TEXT = [
    (r"\b(?:__asm(?:__)?|_emit|asm)\b\s*(?:volatile\s*)?[({]|__declspec\s*\(\s*naked", "inline assembly"),
    (r"\b(?:FUN|DAT|LAB|PTR|SUB|sub|loc|unk|qword|dword)_[0-9A-Fa-f]{6,}\b", "a decompiler placeholder name"),
    (r"\bundefined[1248]?\b\s*\*?\s*\w|\bparam_\d+\b|\b[a-z]{1,3}Var\d+\b", "raw decompiler output"),
    (r"\b0x0*14[0-9A-Fa-f]{7}\b", "a hard-coded game address"),
    (r"(?:0x[0-9A-Fa-f]{2}\s*,\s*){24,}", "a table of raw bytes"),
]


def check(root, skip=(".git",)):
    bad = []
    for folder, dirs, files in os.walk(root):
        dirs[:] = sorted(d for d in dirs if d not in skip)
        for name in list(dirs):
            if os.path.islink(os.path.join(folder, name)):
                bad.append((os.path.relpath(os.path.join(folder, name), root), 0, "a link instead of a folder"))
        for name in sorted(files):
            path = os.path.join(folder, name)
            rel = os.path.relpath(path, root)
            ext = os.path.splitext(name)[1].lower()
            if os.path.islink(path):
                bad.append((rel, 0, "a link instead of a file"))
                continue
            if ext not in ALLOWED and name not in ALLOWED_NAMES:
                bad.append((rel, 0, "a file type that is not allowed"))
                continue
            if os.path.getsize(path) > MAX_BYTES:
                bad.append((rel, 0, "a file over 1 MB"))
                continue
            with open(path, "rb") as f:
                raw = f.read()
            try:
                text = raw.decode("utf-8")
            except UnicodeDecodeError:
                text = "\0"
            if "\0" in text:
                bad.append((rel, 0, "binary data"))
                continue
            for pattern, what in ANY_TEXT + (CODE_TEXT if ext in CODE else []):
                m = re.search(pattern, text)
                if m:
                    bad.append((rel, text.count("\n", 0, m.start()) + 1, what))
    return bad


if __name__ == "__main__":
    # Running the tests leaves __pycache__ behind. Git ignores it, so a local run does too. The check on GitHub names a folder and does not.
    found = check(sys.argv[1]) if len(sys.argv) > 1 else check(".", (".git", "__pycache__"))
    for rel, line, what in found:
        print(f"{rel!r}{':' + str(line) if line else ''}: contains or is {what}")
    print("FAILED: %d problem(s)" % len(found) if found else "OK")
    sys.exit(bool(found))

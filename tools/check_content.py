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
ANY_TEXT = [
    (r"/home/[a-z0-9_-]+/|/Users/[A-Za-z0-9_.-]+/|[A-Z]:\\Users\\", "a path from someone's computer"),
    (r"-----BEGIN [A-Z ]*PRIVATE KEY-----|\bgh[pousr]_[A-Za-z0-9]{30,}|\bsk-[A-Za-z0-9_-]{20,}", "a key or token"),
    (r"(?:\b[0-9A-Fa-f]{2} ){12,}", "a run of raw bytes"),
    (r"(?im)^\s*(?:0x)?(?:14[0-9a-f]{7}|0{7}14[0-9a-f]{7}):?\s+\S", "a disassembly listing"),
]
CODE_TEXT = [
    (r"\b(?:__asm(?:__)?|_emit|asm)\b\s*(?:volatile\s*)?[({]|__declspec\s*\(\s*naked", "inline assembly"),
    (r"\b(?:FUN|DAT|LAB|PTR|SUB|sub|loc|unk|qword|dword)_[0-9A-Fa-f]{6,}\b", "a decompiler placeholder name"),
    (r"\bundefined[1248]?\b\s*\*?\s*\w|\bparam_\d+\b|\b[a-z]{1,3}Var\d+\b", "raw decompiler output"),
    (r"\b0x0*14[0-9A-Fa-f]{7}\b", "a hard-coded game address"),
    (r"(?:0x[0-9A-Fa-f]{2}\s*,\s*){24,}", "a table of raw bytes"),
]


def check(root):
    bad = []
    for folder, dirs, files in os.walk(root):
        dirs[:] = sorted(d for d in dirs if d != ".git")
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
    found = check(sys.argv[1] if len(sys.argv) > 1 else ".")
    for rel, line, what in found:
        print(f"{rel!r}{':' + str(line) if line else ''}: contains or is {what}")
    print("FAILED: %d problem(s)" % len(found) if found else "OK")
    sys.exit(bool(found))

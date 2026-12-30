import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))
from check_content import check


class Content(unittest.TestCase):
    def run_on(self, name, data):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, name), "wb") as f:
                f.write(data)
            return check(d)

    def test_accepts_readable_code(self):
        self.assertEqual(self.run_on("a.cpp", b"int loyalty(int base) {\n  // GUESS: name\n  return base + 0x10;\n}\n"), [])

    def test_rejects(self):
        cases = {
            "game.exe": b"MZ",
            "bin.txt": b"a\0b",
            "latin.txt": b"\xff\xfe",
            "asm.cpp": b"void f(){ __asm { nop } }",
            "ghidra.cpp": b"int FUN_" + b"140001000();",
            "undef.cpp": b"undefined8 x;",
            "param.cpp": b"int f(int param_1);",
            "addr.cpp": b"auto p = 0x14" + b"0001000;",
            "bytes.md": b"48 89 5c 24 08 " * 3 + b"57 ",
            "list.txt": b"14" + b"0001000: mov eax, ebx",
            "path.md": b"/home/" + b"someone/x",
            "big.txt": b"a" * 1_000_001,
        }
        for name, data in cases.items():
            with self.subTest(name):
                self.assertTrue(self.run_on(name, data))

    def test_rejects_every_kind_of_locate_line(self):
        # Made-up instructions in the format that tests/locate.py prints. Split up so that this file passes the check itself.
        for op in ("mov| [rsp+8],rbx", "push| rdi", "sub| rsp,20h", "mov| rax,[29B4C51h]   <- game data, needs a name",
                   "je| short 00000000029B3C63h", "call| 0000000002CE5E79h   <- outside function, needs a name", "call| rax",
                   "movzx| eax,byte ptr [rcx+24h]", "movss| xmm0,dword ptr [13BD6FBFh]   <- game data, needs a name", "sete| al"):
            op = op.replace("|", "")
            for line in (f"   3  29b3c4a  {op}", f"> 3 29b3c4a {op}", f"// {op}", f"    {op}", f"29b3c4a: {op}"):
                for name in ("notes.md", "a.cpp", "a.txt"):
                    with self.subTest(line=line, name=name):
                        self.assertTrue(self.run_on(name, f"Some text\n{line}\n".encode()))

    def test_accepts_similar_text(self):
        for text in ("Call 29 functions, then test all of them.", "12 2026 and add 5, or 6", "| 110 | 16 |", "not a, b",
                     "call resolve(id);", "push the branch", "Name=12+0;Other=3+0", "int ax = 3, bx = 4;"):
            with self.subTest(text):
                self.assertEqual(self.run_on("a.md", text.encode()), [])

    def test_rejects_link(self):
        with tempfile.TemporaryDirectory() as d:
            os.symlink("/etc/hostname", os.path.join(d, "a.txt"))
            self.assertTrue(check(d))


if __name__ == "__main__":
    unittest.main()

# EU5 Decomp

Rebuilding the gameplay code of Europa Universalis V (PC, version 1.4.8) as readable C++ that behaves like the original.

A function counts as **passing** when the test script gets the same results from it as from the original on every input tried. That is strong evidence, not proof. **Byte-exact** means the compiled code is identical to the game's. A trial on 20 functions made 6 byte-exact, one of them not fully proven, and was not continued. Progress counts behaviour tests.

**Status:** the first rebuilt functions are in [src](src/README.md), and more are being prepared. The script that tests them against the game is not here yet. For now you can review the C++ and help with the tools, the website and the instructions. Rebuilding more functions opens once the test script is here.

Progress: https://sinanjj-tech.github.io/eu5-decomp/

- To help, read [CONTRIBUTING.md](CONTRIBUTING.md).
- If you use an AI agent, point it at [AGENTS.md](AGENTS.md).

## What is not here

No game files, art, text, executables, machine code, disassembly or raw decompiler output, and nothing you can play. You need your own legal copy of the game to work on functions.

This is an unofficial fan project for research, modding and preservation. It is not affiliated with or endorsed by Paradox Interactive. Europa Universalis is a trademark of its owner.

# EU5 Decomp

Rebuilding the gameplay code of Europa Universalis V (PC, version 1.4.8) as readable C++ that behaves like the original.

The project has two goals. First, every gameplay function passes the behaviour tests. In the long run, the game's functions should also be byte-exact, as in the Fallout 4 and New Vegas decompilations.

A function counts as **passing** when the test script gets the same results from it as from the original on every input tried. That is strong evidence, not proof. **Byte-exact** means the compiled code is identical to the game's. The two are counted separately. The website shows both. 50 of the 155 functions published here are byte-exact. The source of the other byte-exact functions is not published.

**Status:** the first rebuilt functions are in [src](src/README.md), and more are being prepared. You can [test most of them](tests/README.md) with your own copy of the game, improve them, or work on the tools, the website and the instructions. You can also [rebuild a new function](CONTRIBUTING.md#rebuild-a-new-function): [open_functions.csv](open_functions.csv) lists the ones waiting for someone.

Progress: https://sinanjj-tech.github.io/eu5-decomp/

- To help, read [CONTRIBUTING.md](CONTRIBUTING.md).
- If you use an AI agent, point it at [AGENTS.md](AGENTS.md).

## What is not here

No game files, art, text, executables, machine code, disassembly or raw decompiler output, and nothing you can play. You need your own legal copy of the game to work on functions.

This is an unofficial fan project for research, modding and preservation. It is not affiliated with or endorsed by Paradox Interactive. Europa Universalis is a trademark of its owner.

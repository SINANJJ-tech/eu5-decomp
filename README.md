# EU5 Decomp

The goal is to rebuild every function of Europa Universalis V (PC, version 1.4.8) as C++ that compiles to exactly the same machine code as the original.

On 1 January 2027, 28.5% of the machine code was **byte-exact**: 137,740 of 290,337 functions. Of those, 5,979 have their own source and the rest are repeats and variants. Another 0.8% matches only with a stand-in, a small piece of code we made up because we can't work out the original there yet. That part is not included in the 28.5%. (Corrected on 1 January 2027: 29.8% was too high, because it included five start-up routines that belong with the stand-ins. They are in neither number until they have been checked again. The 25.1% shown before that should have been 24.6%.) The [website](https://sinanjj-tech.github.io/eu5-decomp/) has the current numbers.

**Behaviour tests** are a side job. A function passes when it gives the same results as the original on every input tried. That is strong evidence, not proof. The tests matter less now, because code with the same bytes also behaves the same. They are still used where exact matching doesn't work, mainly for the part built with Microsoft's tools (about 6.7% of the program) and some very large functions. The two counts overlap, so don't add them.

50 of the 191 functions published here are byte-exact. The source of the other byte-exact functions and the tools for exact matching are not published, so jobs for helpers use the behaviour test for now.

## What is still missing, even at 100%

- Readable names and types. Exact code can still be hard to read, and many names are guesses.
- A working game. All the functions still have to be put together into one program that runs.
- The part built with Microsoft's tools, which can't be matched exactly so far.

The game's own graphics, sound and maps can't be shared, so you will always need your own copy.

## Status and helping

The first rebuilt functions are in [src](src/README.md), and more are being prepared. You can [test most of them](tests/README.md) with your own copy of the game, improve them, or work on the tools, the website and the instructions. You can also [rebuild a new function](CONTRIBUTING.md#rebuild-a-new-function): [open_functions.csv](open_functions.csv) lists the ones waiting for someone.

- To help, read [CONTRIBUTING.md](CONTRIBUTING.md).
- If you use an AI agent, point it at [AGENTS.md](AGENTS.md).

## What is not here

No game files, art, text, executables, machine code, disassembly or raw decompiler output, and nothing you can play. You need your own legal copy of the game to work on functions.

This is an unofficial fan project for research, modding and preservation. It is not affiliated with or endorsed by Paradox Interactive. Europa Universalis is a trademark of its owner.

# Rebuilt functions

Functions of Europa Universalis V 1.4.8 as readable C++. [FUNCTIONS.csv](../FUNCTIONS.csv) lists them.

- **passing**: gave the same results as the original in every test case tried. The functions they call were replaced by stand-ins, so this is strong evidence for each function alone, not proof.
- `independently_confirmed`: a second check reached the same result. "no" means that has not happened yet.
- `run_in_game` and byte-exact: none of these files has run inside the game, and none is byte-exact.
- `readable`: "reviewed" means the version before the final tidy-up was read and judged readable. "script check only" means nobody has read it yet.
- `// GUESS:` marks a guessed name. Class names come from the game's own type information. Method names are guesses.
- Things declared `extern "C"` but not defined are other parts of the game. The files compile but do not link into a program.
- Every header stands alone. Shared types are repeated and can differ between files, so do not include two of them together.

`python3 tests/compile_all.py` checks that everything compiles. The behaviour test needs your own copy of the game and is not included yet.

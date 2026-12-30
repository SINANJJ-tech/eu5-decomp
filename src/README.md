# Rebuilt functions

Functions of Europa Universalis V 1.4.8 as readable C++. [FUNCTIONS.csv](../FUNCTIONS.csv) lists them.

- **passing**: gave the same results as the original in every test case tried. The functions they call were replaced by stand-ins, so this is strong evidence for each function alone, not proof.
- `independently_confirmed`: "yes" means a second, independent check reached the same result. "no" means that check has not confirmed it yet.
- `run_in_game` and byte-exact: none of these files has run inside the game. 50 of the 155 functions are byte-exact exactly as published here, checked on 30 December 2026. Which ones will be marked in FUNCTIONS.csv.
- `readable`: "reviewed" means the code was read and judged readable. So far only AI reviewers have done this.
- `behaviour_test`: "yes" means you can test it yourself with your own copy of the game. "no" means that test cannot judge it. After the final tidy-up, it was compared with the version that had already passed. `recheck_after_cleaning` says how.
- `// GUESS:` marks a guessed name. Class names come from the game's own type information. Names of save tokens, such as "country", come from the game's own token table where a comment says so. Method names are guesses.
- Things declared `extern "C"` but not defined are other parts of the game. The files compile but do not link into a program.
- Every header stands alone. Shared types are repeated and can differ between files, so do not include two of them together.

`python3 tests/compile_all.py` checks that everything compiles. `tests/check_behaviour.py` compares the functions with the original, see [tests/README.md](../tests/README.md).

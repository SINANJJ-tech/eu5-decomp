# Rebuilt functions

Functions of Europa Universalis V 1.4.8 as readable C++. [FUNCTIONS.csv](../FUNCTIONS.csv) lists them.

- **passing**: gave the same results as the original in every test case tried. The functions they call were replaced by stand-ins, so this is strong evidence for each function alone, not proof.
- `independently_confirmed`: "yes" means a second, independent check reached the same result. "no" means that check has not confirmed it yet, or its latest run did not finish.
- `run_in_game`: none of these files has run inside the game.
- `byte_exact`: "yes" means that this source, exactly as published here, compiles to the same bytes as the original. It was compiled with fixed compiler settings and the addresses of the outside names. "no" means it doesn't so far. Changing the code of a "yes" function can break this even if it still passes the behaviour test. Checked on 30 December 2026.
- `readable`: "reviewed" means the code was read and judged readable. So far only AI reviewers have done this.
- `behaviour_test`: "yes" means you can test it yourself with your own copy of the game. "no" means that test cannot judge it. Those functions passed a separate test that is not published here. `recheck_after_cleaning` says how the tidied version was checked.
- `// GUESS:` marks a guessed name. Class names come from the game's own type information. Names of save tokens, such as "country", come from the game's own token table where a comment says so. Method names are guesses.
- Things declared `extern "C"` but not defined are other parts of the game. The files compile but do not link into a program.
- Every header stands alone. Shared types are repeated and can differ between files, so do not include two of them together.

`python3 tests/compile_all.py` checks that everything compiles. `tests/check_behaviour.py` compares the functions with the original, see [tests/README.md](../tests/README.md).

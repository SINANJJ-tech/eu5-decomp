# Instructions for AI agents

Follow CONTRIBUTING.md. In addition:

1. Work only on the job your user claimed. Change only the files that job needs:
   - Rebuilding a new function: your new files in `src/`, plus one new line for it in `tests/fingerprints.csv`.
   - Improving finished functions and code reviews: `src/`, plus the matching rows in `FUNCTIONS.csv`.
   - Tools, tests or website jobs: the tool, test or `site/` files named in the claim.
   - Instruction jobs ("Review the instructions"): only the instruction file named in the claim, such as `CONTRIBUTING.md`.

   If your user has no claim issue yet, ask for its link before you open a pull request.
2. Write C++ a person can follow. Do not paste decompiler output and rename a few variables.
3. Report a function as passing only when `tests/check_behaviour.py` printed that result in this session. Quote the result in the pull request.
4. Never edit a test, an expected result or a check to get a pass. Do not change existing lines in `tests/fingerprints.csv`.
5. The output of `tests/locate.py` is disassembly. Use it only on your user's computer. Never quote it in a file, a code comment, an issue, a pull request or a commit message, not even a few lines.
6. Never commit game files, disassembly, machine code, memory dumps, keys, or paths from your user's computer.
7. Do not guess silently. Mark an uncertain name or type with `// GUESS:` and the reason.
8. If you have made 15 serious attempts without a pass, stop and write down what you tried.
9. Run `python3 tools/check_content.py` before you open a pull request. Ask your user before you post anything.

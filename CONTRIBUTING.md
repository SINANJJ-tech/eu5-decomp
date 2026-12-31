# Helping out

The goal is to rebuild every function byte-exact. The tools for that are not online yet, so the jobs here use the behaviour test for now.

Open now: rebuilding a new function from [open_functions.csv](open_functions.csv), trying the behaviour test, improving or reviewing the C++ in `src/`, sharing types between functions, and work on the tools, the website and the instructions.

## Claim a job

1. Check open issues for the job you want. If someone already has that job, pick another.
2. On GitHub, go to **Issues → New issue → Claim a job**. Name the function, file or tool you want to work on. Submit the form and save the issue link.
3. The job is yours for 7 days. A comment with an update keeps it yours for longer.
4. If you get stuck, say so in the issue and write down what you tried. Then someone else can take over.

## Do the work

- Work on your own computer with your own legal copy of the game, at the version named in the README.
- Write C++ that a person can read, with real names and types where you can support them. Mark guesses as guesses.
- Let the test script decide whether a function passes. Never change a test to make a function pass. If a test looks wrong, open an issue about the test.

## Rebuild a new function

1. Pick a name from [open_functions.csv](open_functions.csv) that nobody has claimed, and claim it. Short ones are easier. `size` is in bytes.
2. See the original in your own copy of the game: `python3 tests/locate.py "PATH/TO/eu5.exe" NAME`
3. Write the C++ and add one line for it to `tests/fingerprints.csv`. [tests/README.md](tests/README.md) explains both.
4. Run the behaviour test. Send it in when it passes.

**The output of `locate.py` is disassembly. Keep it to yourself.** Never put it in an issue, a comment, a pull request or a file here, not even a few lines. The automatic check reads files only. Text you post in an issue or a pull request is public at once.

Leave `open_functions.csv` and `FUNCTIONS.csv` alone. A maintainer updates them when your function is accepted.

## Test a function

[tests/README.md](tests/README.md) explains the setup. Then run the test for each function you changed:

```
python3 tests/compile_all.py
python3 tests/check_behaviour.py "PATH/TO/eu5.exe" FUNCTION_NAME --cases 10000
```

The test cannot judge functions marked `no` under `behaviour_test` in `FUNCTIONS.csv`. If you change the code of one of those, say so in the pull request, and a maintainer will check it another way. Changing only comments needs no test.

## Send it in

From the repository root, run `python3 tools/check_content.py`. Fix any problems it reports.

Open a pull request with the template. Link your claim issue under **Claim**. Several related functions in one pull request are fine. Name the AI model if one helped.

For documentation-only changes, put the content check result under **Test result** and say that function tests do not apply.

The automatic check looks for files and text that must not be published. It cannot judge everything, so read your own changes first. A maintainer reviews every pull request.

## Never submit

- Game files, art, text, saves or executables
- Machine code, disassembly (including anything `tests/locate.py` prints), memory dumps or raw decompiler output
- Leaked source code, or anything covered by an NDA
- Inline assembly or bytes copied from the game
- Ways around copy protection

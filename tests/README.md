# Testing a rebuilt function

You need your own Windows copy of the game, version 1.4.8, as downloaded by Steam. Nothing from the game is included here.

The test runs on Linux (x86-64) with Python 3.10 or newer and clang and lld 16 or newer. It only reads `eu5.exe`. It never starts or changes the game.

```
pip install -r tests/requirements.txt
python3 tests/check_behaviour.py "PATH/TO/eu5.exe"
python3 tests/check_behaviour.py "PATH/TO/eu5.exe" AddFertilityEffect_Execute --cases 10000
```

A different game version stops with a message.

## Rebuilding an open function

1. Pick a name from `open_functions.csv` and claim it.
2. `python3 tests/locate.py "PATH/TO/eu5.exe" NAME` shows the original with numbered instructions. Keep that output to yourself. It must never go into an issue, a pull request or this repository.
3. Write `src/AREA/YourName.h` and `.cpp` like the files that are already there: `extern "C"` and `EU5_ABI` on the main function, and an `extern "C"` declaration for every game function or game value it uses.
4. Add a line to `tests/fingerprints.csv`: your function name, the file, the size and SHA-256 from `open_functions.csv`, and the symbols. `Country_ResolveById=12+0` means that this name stands for the place instruction 12 refers to. Separate several with `;`. Leave `one_argument` empty.
5. Run `check_behaviour.py` with your function name and `--cases 10000`.

## How it works

The script finds the original function by its size and the SHA-256 of its machine code (`fingerprints.csv`). It runs the original in an emulator on random inputs, and the functions it calls are replaced by stand-ins that return varied values and change memory. Some of the runs put zero, -1 and other plain numbers into every argument register, even where the script sees no argument. Your C++ must make the same calls with the same arguments, write the same bytes and return the same result. Before that, the test has to reach every branch of the original and notice deliberately wrong versions of it.

`symbols` in `fingerprints.csv` says where each external name comes from: `Name=12+0` means the place that instruction number 12 of the original refers to.

The result also says how many cases used plain numbers as arguments. If the original can't handle them, those cases don't run and the function is reported as "partly" tested.

**Limits.**
- Not compared: bytes left over in a reused local buffer, some stack arguments, floating-point arguments, and spare argument registers when the called function is unknown.
- A pass is strong evidence for one function alone. It is not proof, and it does not show that the function works inside the running game.
- Functions marked `no` under `behaviour_test` in `FUNCTIONS.csv` cannot be judged by this script. They were checked in another way.

`compile_all.py` only checks that every file compiles and does not need the game.

# Testing a rebuilt function

You need your own Windows copy of the game, version 1.4.8, as downloaded by Steam. Nothing from the game is included here.

The test runs on Linux (x86-64) with Python 3.10 or newer and clang and lld 16 or newer. It only reads `eu5.exe`. It never starts or changes the game.

```
pip install -r tests/requirements.txt
python3 tests/check_behaviour.py "PATH/TO/eu5.exe"
python3 tests/check_behaviour.py "PATH/TO/eu5.exe" AddFertilityEffect_Execute --cases 10000
```

A different game version stops with a message.

**How it works.** The script finds the original function by its size and the SHA-256 of its machine code (`fingerprints.csv`). It runs the original in an emulator on random inputs, and the functions it calls are replaced by stand-ins that return varied values and change memory. Your C++ must make the same calls with the same arguments, write the same bytes and return the same result. Before that, the test has to reach every branch of the original and notice deliberately wrong versions of it.

`symbols` in `fingerprints.csv` says where each external name comes from: `Name=12+0` means the place that instruction number 12 of the original refers to.

**Limits.**
- Not compared: bytes left over in a reused local buffer, some stack arguments, floating-point arguments, and spare argument registers when the called function is unknown.
- A pass is strong evidence for one function alone. It is not proof, and it does not show that the function works inside the running game.
- Functions marked `no` under `behaviour_test` in `FUNCTIONS.csv` cannot be judged by this script. They were checked in another way.

`compile_all.py` only checks that every file compiles and does not need the game.

# OI Tasks in VS Code

Open the repository root in Windows VS Code. Keep the C++ file you want to run focused.
The local **OI Tasks** extension fills newly created empty C++ files while the workspace
is open. Edit [template.cpp.txt](template.cpp.txt) to change future starters.

| Shortcut | Action |
| --- | --- |
| Ctrl+Shift+B | Compile with Ubuntu GCC, GNU C++20 and `-O2` into the problem's `.build/` folder |
| Ctrl+F5 | Compile and run in Ubuntu with terminal input |
| F5 | Debug with MSYS2 GDB and breakpoints |
| F6 | Run the sample tests |
| Shift+F6 | Run samples with AddressSanitizer, UndefinedBehaviorSanitizer and checked STL containers, or read terminal input if there are no samples |
| F7 | Compare the solution against a brute force implementation on 1,000 generated tests |

Use `dbg(value)` to print to standard error during F5 and Shift+F6.
The **Tasks: Run Task** menu also lists the OI commands.

## Running a solution

Click inside `main.cpp`, press **Ctrl+F5** or select **Run Without Debugging**,
and wait for `Running main.cpp — enter input below`. Type the input in the
**OI: Run** terminal and press Enter. A prompt ending in `$` means Bash is
waiting for a command. To compile and run from that prompt at the repository root, use

```bash
python3 .vscode/oi.py run "Liczby Względnie Pierwsze/main.cpp"
```

## Samples

Save `.in` files beside the solution or under `tests/`. With up to five inputs in total,
F6 and Shift+F6 print the output for any input without a matching `.out` file.
These previews don't count as passes. With six or more inputs, missing answers are failures.

For pairs such as `01.in` and `01.out`, the runner compares tokens exactly and ignores
whitespace differences. The default timeout is three seconds per program per test.
Interactive runs have no timeout.

## Stress tests

Put `gen.cpp` and `brute.cpp` beside the solution. In the generator's `solve()`,
read an integer seed with `cin`, initialize a generator such as `mt19937 rng(seed)`,
and print one valid input. The same seed is available in `argv[1]`.
The brute force program should read that input and print the correct answer.

Press F7 from the solution. The first failure saves `failed.in`, `expected.out`
and `actual.out` under `.oi-failure/<seed>/` in the problem folder.
To repeat seed 42, run this from the repository root in Ubuntu.

```bash
python3 .vscode/oi.py stress "Liczby Względnie Pierwsze/main.cpp" --seed 42 --count 1 --timeout 5
```

## Local setup

The tasks use the Ubuntu WSL distribution with `g++` and `python3`. The workspace
terminal sources your usual Bash profile and restores the folder selected in VS Code.
IntelliSense and F5 use MSYS2 UCRT64 at `C:/msys64/ucrt64`. F5 runs from the
repository root. The debugger maps the virtual path `C:/oi/source.cpp` back to
the active source so Windows GDB can stop in folders with Polish characters.

On a new Windows machine, install the Microsoft C/C++ extension and the local
[OI Tasks extension](extensions/oi-tools) from the workspace recommendations.

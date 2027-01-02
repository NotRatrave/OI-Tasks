# OI Tasks on a Windows laptop

Open the **OI-Tasks** folder in a local Windows VS Code window. Keep the
repository on the Windows drive. The tasks start Ubuntu through WSL for you.
The builds, debugger and IntelliSense use C++23.

## Set up with Codex

Paste this into Codex on the laptop.

> Read SETUP.md and set up this repository on this Windows laptop. Check what
> is already installed, install the missing tools and extensions, then run the
> checks below in a fresh scratch folder. Leave my solutions, tests and
> repository settings untouched. Tell me which checks passed and which steps
> need me to click something, enter a password or restart Windows.

## 1. Ubuntu for builds, runs and tests

In **Windows PowerShell**, run `wsl.exe --list --verbose`. The workspace uses
the exact distribution name `Ubuntu`. If it is already listed, skip installation.
Otherwise run this in an administrator PowerShell window. [WSL installation guide](https://learn.microsoft.com/en-us/windows/wsl/install)

```powershell
wsl.exe --install -d Ubuntu
```

Restart if prompted. Launch `wsl.exe -d Ubuntu` and finish creating the Linux
account. In the **Ubuntu shell**, install the compiler and Python.

```bash
sudo apt update
sudo apt install build-essential g++-14 python3
g++-14 --version
```

The runner prefers `g++-14` and falls back to `g++`. On a distribution without
the `g++-14` package, install `build-essential python3` and check that
`g++ --version` reports GCC 14 or newer. Leave the system compiler default alone.

## 2. Windows compiler and debugger for IntelliSense and F5

The workspace looks for `g++.exe` and `gdb.exe` in `C:\msys64\ucrt64\bin`.
If both are present and `C:\msys64\ucrt64\bin\g++.exe --version` reports
GCC 14 or newer, skip to the Path check below.

Install [MSYS2](https://www.msys2.org/) at `C:\msys64` if needed. Open
**MSYS2 UCRT64** and run `pacman -Syu`. If it asks you to close the terminal,
reopen it and repeat the update. [MSYS2 update guide](https://www.msys2.org/docs/updating/)

Install the two UCRT64 packages in that same shell.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb
```

Add `C:\msys64\ucrt64\bin` to your Windows **user Path** if missing. Keep
the other entries. Restart VS Code after changing Path so the debugger can
find the runtime DLLs. [VS Code MinGW guide](https://code.visualstudio.com/docs/cpp/config-mingw)

## 3. VS Code extensions

1. Install **C/C++** by Microsoft in VS Code on Windows. You can also run
   `code --install-extension ms-vscode.cpptools` in PowerShell. [VS Code CLI](https://code.visualstudio.com/docs/configure/command-line)
2. Install **OI Tasks** from this repository. Press **Ctrl+Shift+P**, run
   **Developer: Install Extension from Location...** and select the
   [`.vscode/extensions/oi-tools`](.vscode/extensions/oi-tools) folder containing
   `package.json`. This extension adds the C++ template and keyboard shortcuts.
3. Run **Developer: Reload Window**. The extension requires a trusted workspace.
   Check that **OI Tasks** and **C/C++** are enabled in the Extensions view.

## 4. Check the setup

Create a new, empty folder named `setup-check` in the repository. If that
name is taken, use another one. Create `main.cpp` there in VS Code. It should
fill with the [starter template](.vscode/template.cpp.txt). Put these lines
inside its empty `solve()` and save.

```cpp
static_assert(__cplusplus >= 202302L, "Check the compiler version and C++23 mode");
int i;
cin >> i;
vector<int> v{42};
cout << v[i] << '\n';
```

Save `test.in` next to it with a single `0`. Focus `main.cpp` before using
the shortcuts. On some laptops you also need to hold **Fn**.

| Check | Expected result |
| --- | --- |
| **F6** and **Shift+F6** | Both print `42` for `test.in`. |
| **Ctrl+F5** | Type `0` in the run terminal and press Enter. It prints `42`. |
| **F5** | GDB stops at a breakpoint you set. Enter `0` in the debug terminal when the program reads input. |
| Change `test.in` to `1`, save and press **F6** | The bounds check reports signal 6. **Shift+F6** also identifies the invalid index. |

Codex can run both sample checks from **PowerShell** at the repository root
for each input. Substitute your scratch folder's name if needed. A failure
on input `1` is intentional.

```powershell
wsl.exe -d Ubuntu --exec python3 .vscode/oi.py test setup-check/main.cpp
wsl.exe -d Ubuntu --exec python3 .vscode/oi.py check setup-check/main.cpp
```

Remove only the scratch folder you created when finished. See the
[shortcut and test guide](.vscode/README.md) for normal use and F7 stress tests.

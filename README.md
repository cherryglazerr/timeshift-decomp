# TimeShift PC decompilation

Byte-matching decompilation of the PC version of TimeShift (Saber Interactive, 2007).
The goal: C++ source that compiles with Visual C++ 2005 SP1 to the same bytes as the
original `TimeShift.exe`, so it can later be ported to 64-bit and modded.

This repository holds **only our own work**: source, tools and notes.
It never holds the game, its assets, Microsoft's compiler or libraries, Havok or FMOD.

- Original exe: 11,431,936 bytes, SHA-256 `78ac1602411b39ab31f22203eb45df0236c35e8b1c59e33fabc969b617953613`
- Compiler: cl 14.00.50727.762 (Visual C++ 2005 SP1), static CRT (SP1)
- Project doc and plan: the "TimeShift PC Decompilation: Project Doc" in Claude Docs

## Progress

![Matching progress for the Saber code region](progress.svg)

| Saber region (0x401000-0x9bd000) | Functions | % | Bytes | % |
| --- | ---: | ---: | ---: | ---: |
| matched | 734 | 3.36% | 28,449 | 0.59% |
| &nbsp;&nbsp;hand-written | 317 | 1.45% | 20,312 | 0.42% |
| &nbsp;&nbsp;generated | 417 | 1.91% | 8,137 | 0.17% |
| matched_hint / matched_asm | 1 | 0.00% | 39 | 0.00% |
| near / attempted | 101 | 0.46% | 15,241 | 0.31% |
| unstarted / other | 20,978 | 96.17% | 4,798,351 | 99.10% |
| total | 21,814 | | 4,842,080 | |

"Generated" = matched functions written by `gen\gen.py` (class in `data\genclasses.csv`, a
`Gen_fn_` name, or a `src\genN.cpp` / `src\ltcg\genN_gl.cpp` record); the generator started
on 2026-11-26. "Other" is identified 11, ltcg 10, patched 1. Numbers as of 2026-12-01; regenerate the chart
(and print these numbers) with:

```
python tools\progress.py
```

## Folders

| Folder | What it is |
| --- | --- |
| `src/` | Our reconstructed C++ source, one file per original source file where known |
| `tools/` | Python and batch tools (below) |
| `data/` | Ghidra function list, library match list, and `status.csv` (progress per function) |
| `docs/` | Notes. Start with `docs/first-function.md` |
| `config.ini` | Where things are on this computer |

Outside the repo, in `C:\timeshift-work\`: `original\TimeShift.exe`, `libs\sp1\`, `ghidra\`, `build\`.

## One-time setup on Windows

1. **Install Python.** Go to python.org/downloads, download the newest Python 3, run it, and **tick "Add python.exe to PATH"** on the first screen before clicking Install Now. Open a new Command Prompt and type `python --version`; it should print a version.
2. **Unzip this starter into your repo.** Copy everything from the zip into `C:\timeshift-decomp`, keeping the folder structure. Replace `.gitignore` when asked.
3. **Check `config.ini`.** Open it in Notepad. Confirm `exe` points at your exe. For `vcvars`, open File Explorer at `C:\Program Files (x86)\Microsoft Visual Studio 8\VC\bin\` and check `vcvars32.bat` is there. If not, search for it and paste the real path.
4. **Test the compare tool on a function we already know matches.** In Command Prompt:
   ```
   cd C:\timeshift-decomp
   python tools\dump.py a5f61c 32
   ```
   You should see hex bytes. If you see "Cannot find the exe", fix `config.ini`.
5. **Test the compiler:**
   ```
   tools\build.bat docs\hello.cpp
   ```
   It should create `C:\timeshift-work\build\hello.obj`. Then:
   ```
   python tools\matchcheck.py C:\timeshift-work\build\hello.obj ? 00401040
   ```
   The `?` means "list the function names in this object". You should see `?hello@@YAHHH@Z` (that is hello's compiler-decorated name).

## The tools

| Command | What it does |
| --- | --- |
| `python tools\dump.py ADDR [SIZE]` | Show the original bytes at an address |
| `tools\build.bat src\x.cpp` | Compile with the project flags; writes `.obj` and a `.asm` listing with machine code |
| `python tools\matchcheck.py OBJ FUNC ADDR [--size N]` | Compare your compiled function with the original |
| `python tools\matchcheck.py OBJ FUNC --find` | Search the exe for where your function is |
| `python tools\verify.py src\x.cpp [--record]` | Build a file and check every `// @match ADDR SIZE NAME` function in it; `--record` saves wins to the tracker |
| `python tools\flagsearch.py SRC FUNC ADDR` | Try many compiler flag combinations to find the real ones |
| `python tools\status.py summary` / `next` / `set` | Track progress in `data\status.csv` |

`matchcheck` ignores bytes the linker patches in later (call targets, addresses) because they
differ in every build. All other bytes must be identical. Exit code 0 means exact match.

## Verified

`matchcheck` and `status` were tested on the SP1 runtime startup function, which is byte-identical
to the exe: exact match, a deliberate one-byte shift is rejected, `--find` locates it. The compiler
parts (`build.bat`, `flagsearch.py`) have not been run yet, because they need Visual Studio.
Expect to fix small path problems the first time.

## Saving progress

```
git add .
git commit -m "Match FUN_0059e940"
git push
```
Check `git status` before committing; if an `.exe`, `.dll` or `.lib` shows up, stop and do not commit it.

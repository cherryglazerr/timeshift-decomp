# Finding the compile flags with a first function

We do not know the compiler flags Saber used. The fastest way to learn them is to
match one small, simple function and see which flags make the bytes agree.

## Candidates (smallest unstarted Saber functions)

Run `python tools\status.py next 20 40` for more. Bytes from the original exe:

| Address | Size | Bytes | What it looks like |
| --- | --- | --- | --- |
| 0059e940 | 12 | `56 8b f1 e8 .. .. .. .. 5e c2 08 00` | a member function that calls another, `ret 8` (two stack arguments) |
| 0070f470 | 12 | `56 8b f1 e8 .. .. .. .. 5e c2 08 00` | same shape |
| 0049ef50 | 12 | `51 c6 41 20 00 ff 15 .. .. .. .. c3` | clears a byte at `this+0x20`, then calls an imported function |

The ones starting `8b 80` or `8b 89` take their argument in a non-standard register. Those are
often whole-program-optimised (LTCG) code and may be impossible to match alone; skip them for now.

## Steps

1. `python tools\dump.py 0059e940 16` and look at the bytes. Check them with the project doc or ask Claude to turn them into assembly.
2. Write the C++ in `src\try1.cpp` (a class with a `__thiscall` member function that calls another with a stored value).
3. `tools\build.bat src\try1.cpp`
4. `python tools\matchcheck.py C:\timeshift-work\build\try1.obj ?your_function@... 0059e940 --size 12`
   (use name `?` first to list the real names in the object).
5. If it does not match, run `python tools\flagsearch.py src\try1.cpp NAME 0059e940`.
6. When one matches, record it: `python tools\status.py set 0059e940 matched ClassName::Method`, write the flags into `AGENTS.md` and `config.ini`, and commit.

Note: call targets and import addresses are ignored by the compare, so you do not need
the callee to exist yet; declare it in a header.

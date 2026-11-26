# AGENTS.md

Instructions for AI agents (Claude Code) and humans working in this repo.

## Project

Byte-matching decompilation of `TimeShift.exe` (PC, Saber Interactive, 2007, 32-bit x86).
Success for a function = the compiled bytes equal the original bytes, ignoring address slots
the linker fills (relocations). Verify with `tools/matchcheck.py`. Never claim a match without running it.

## Target facts (verified)

- exe: 11,431,936 bytes, SHA-256 78ac1602411b39ab31f22203eb45df0236c35e8b1c59e33fabc969b617953613; image base 0x400000; PE timestamp 2007-11-01 14:51 UTC; no PDB. File offset in .text = VA - 0x400000.
- Compiler: MSVC 14.00.50727 (VS2005 SP1), cl 14.00.50727.762; linker 8.00.50727. Static CRT; SP1 libs match the exe (RTM libs match worse).
- About one third of objects are built with /GL (LTCG). Inlining in those depends on the whole program, so per-function matching may be impossible for them. Track such functions separately.
- Compile flags (config.ini): `/c /O2 /Ob2 /Oy /GS /Gy /EHsc /MT /arch:SSE /fp:fast`. Every recorded match builds with exactly these; LTCG modules add `/GL` and link with `/LTCG /OPT:NOREF /OPT:NOICF` (tools/ltcgbuild.bat). `/arch:SSE /fp:fast` were found in batch3 (see the findings log); /O2 vs /Ox, /Ob2 and /GS are still not proven by any function.
- Imports include d3d9, d3dx9_34, ddraw, dinput8, binkw32 (Bink DLL), ws2_32, wsock32, dbghelp, msacm32, winmm.
- Source paths seen in strings: D:\TimeShiftPCPatch_1\ (phys3d\src\hk_engine.cpp, lib_3dpart\fmod\src\..., src.sys\ap\ap_dlalloc.cpp). Class prefixes from RTTI include m3d, vid, snd.

## Address map (boundaries are estimates)

| Region | Contents |
| --- | --- |
| 0x401000-0x9bd000 | Saber game code (21,814 functions, 4.84 MB): THE TARGET |
| 0x9bd000-0x9cb000 | gap, unidentified |
| 0x9cb000-~0xa5d000 | FMOD, compiled from source by Saber |
| 0xa5d68a-0xa90189 | C runtime (CRT): mostly already identified in data/timeshift_library_functions_sp1.csv; do not rewrite |
| 0xa91000-0xb07000 | unidentified |
| 0xb07000-~0x10fa000 | Havok physics and other libraries (no source) |
| 0x10fa000-0x10fbfff | HATRED patch, 12 functions, added after release; cannot match. FUN_004a5190 has a jump at 0x4a5196 into it |

Known names: WinMain = FUN_004fd1f0; FUN_004fcb20 is the probable game main; FUN_007f4eb0 = operator new; FUN_00a5e730 = strchr; ___tmainCRTStartup = 0xa5f61c; entry = 0xa5f7fc.
Three CRT functions differ from the SP1 lib by one constant each and are unexplained: __wdupenv_s_helper (0xa68202), __wdupenv_s (0xa683ff), __mbctoupper_l (0xa7d60f).

## Size rule (verify.py, ltcgcheck.py in both modes, reverify.py)

A match counts only when all three hold; otherwise it is a failed attempt and is never recorded:
1. The `@match` SIZE equals the size in data/status.csv, or is smaller and the original bytes from ADDR+SIZE to ADDR+status size are all 0xCC/0x90 padding (at most 15 bytes).
2. Our compiled function, without trailing 0xCC/0x90 padding, is exactly SIZE bytes. It is never cut down to SIZE (until 2026-11-22 it was, which hid two 2-byte-short `@match` sizes).
3. Tail rule: the original bytes from ADDR+SIZE to the next 16-byte boundary are 0xCC/0x90 padding, and the last instruction of the original range is a terminator (`ret`, `ret imm16`, `jmp`, `int3`) or a `call` followed by padding. The instruction check applies even when the range ends exactly on a 16-byte boundary.
If status.csv's size is wrong (Ghidra sometimes sizes too short, e.g. 00635220), fix status.csv with evidence first; never shrink `@match` SIZE to fit. reverify.py reports a record that breaks the rule as SIZE MISMATCH, and prints an info line for records whose `cl` is empty or differs from the current build's cl.

## LTCG build: files compiled without /GL (nogl)

`tools\ltcgbuild.bat` compiles every `src\ltcg\*.cpp` with /GL. Files listed in `src\ltcg\nogl.txt` (one path per line, relative to src\ltcg, `#` comments; this file is the only place they are named) are compiled with the project flags but without /GL and linked into the same LTCG exe. They stand for code in non-LTCG modules of the game, which the LTCG inliner cannot see or inline (e.g. `nogl\nogl_stubs.cpp` for 00572e40). They go through the same guardrail scan as src\ltcg.

## Per-file flags (`// @flags`) and the raw column

- A source may carry one `// @flags FLAGS` line before its first `@match` (not in an `#include`). FLAGS may only use `/arch:SSE /arch:SSE2`, `/fp:precise /fp:fast /fp:strict`, `/O1 /O2 /Ox /Os /Ot`, `/Ob0 /Ob1 /Ob2`, `/Oi /Oi-`, `/Oy /Oy-`, `/GS /GS-`, `/Gy /Gy-`, `/GF /GF-`. Anything else, a second line, a line after the first `@match`, or an empty line is a scan violation.
- The declared set replaces every allowed flag in config.ini for that file; the rest (`/c /EHsc /MT`) stays. So `// @flags /O2 /Ob2 /Oy /GS /Gy` builds without `/arch:SSE /fp:fast` (the way to try modules like 0077e890's).
- build.bat and ltcgbuild.bat compile each file with its own set (tools\cfg.py SOURCE resolves it) and write the exact cl flags to `NAME.flags` next to the object (`build_dir\ltcg\NAME.flags`, `nogl_NAME.flags` for nogl files; /GL included). The verify tools record that string in verified.csv (LTCG adds ` | link /LTCG /OPT:NOREF /OPT:NOICF`). reverify.py reports FLAGS CHANGED when a rebuild's flags differ from the record.
- The LTCG link accepts objects with mixed flag sets (scratch test: `/O1 /fp:precise` with `/O2 /arch:SSE /fp:fast`, both /GL; no error or warning).
- `ltcgcheck.py FILE` always rebuilds first unless `--exe` is given (single-function mode `NAME ADDR` does not rebuild).
- The scan counts raw-offset constructs per function: `char pad...[` arrays, `(char *)X + N` casts with an offset, and `*(T *)(...)` dereferences (comments ignored; counted only inside the function's own segment, from its `@match` line to the next one; code before the first `@match` and included headers do not count). `--record` writes `yes`/`no` to the `raw` column of verified.csv; reverify.py prints the number of raw records as an info line. It changes no status. Records made before 2026-11-24 have an empty `raw` until re-recorded. Until the 2026-11-24 tools round, constructs before the first `@match` or in includes counted for every function in the file (src/ltcg/batch5b.cpp's MemFree stand-in made all its functions raw); they no longer do.
- `@match` lines: a line counts only when, after leading whitespace, it starts with `//` followed by `@match`. A `@match` token anywhere else is ignored, so a parked line such as `// (near, parked) @match ...` is no longer checked.

## Files outside the repo (never commit)

`C:\timeshift-work\original\TimeShift.exe`, `C:\timeshift-work\libs\sp1\libcmt.lib` and `libcpmt.lib`, `C:\timeshift-work\ghidra\`, `C:\timeshift-work\build\`.
`C:\timeshift-work\libs\sdk\user32.lib` and `winmm.lib`: minimal import libraries for the LTCG link (the VS2005 install has only kernel32.lib), made with `lib /machine:x86 /def:user32.def` from one-line .def files (`LIBRARY user32.dll` / `EXPORTS SendMessageA@16`; `LIBRARY winmm.dll` / `EXPORTS timeGetTime@0`). src/ltcg/batch5c.cpp names them with `#pragma comment(lib, ...)`.
Paths are set in `config.ini`.

## Rules

1. NEVER commit the exe, assets, any .dll/.lib/.obj/.pdb, Havok, FMOD or XDK files, or Microsoft compiler files. Check `git status` before every commit.
2. Work on Saber code only. Skip CRT, middleware and patch regions unless told otherwise.
3. Start with small, non-LTCG functions; do leaf functions before callers.
4. One function per commit when possible. Commit message: `Match ClassName::Method (00xxxxxx)`.
5. After each result run `python tools/status.py set ADDR STATUS NAME` so `data/status.csv` stays true.
6. If a function will not match after a reasonable effort, set status `attempted` or `near` with a note on what differs. Do not leave unverified code marked `matched`.
7. Do not edit `data/timeshift_functions.csv` (Ghidra export). Update status only in `data/status.csv`.
8. Keep a short note of every non-obvious finding (compiler quirks, struct layouts) in this file or in `docs/`.
9. Only the verify tools may mark a match. `matched`/`matched_hint` need a record in `data/verified.csv`, which `verify.py --record` / `ltcgcheck.py --record` write from a fresh build (source SHA-256 + compiled-byte SHA-256). `status.py set ... matched` refuses without one.
10. No inline assembly or placed code: `__asm`, `_asm`, `_emit`, `naked`, `__declspec(allocate)`, `#pragma section` / `code_seg` (also as `__pragma`), and long byte-array initialisers or escaped byte strings (16+ literals/escapes) are rejected unless the line carries `// ASM_ALLOWED: reason`; such functions record as `matched_asm`. `noinline` is rejected unless the line carries `// HINT: reason`; such functions record as `matched_hint`. Neither is ever plain `matched`. A tag before the first `@match` line or inside an `#include` applies to the whole file.
11. At most 6 failed attempts per function (each verify run counts once per address, in `data/attempts.csv`); the tools then set it to `near`. Move on. A failed run counts only when the function's own source segment (its `@match` line to the next `@match` line, CRLF normalised) differs from the segment at its last counted attempt (`src_hash` column), so re-running unchanged source never counts. This holds in verify.py and in both ltcgcheck.py modes; in `NAME ADDR` mode the segment for ADDR is looked up in src\ltcg\*.cpp and the nogl.txt files.
12. Run `python tools\reverify.py` at the end of each batch; it must say "All good" before committing.
13. The verify tools, `data/verified.csv` and the lock itself are protected by `.claude/settings.json` (deny rules + `.claude/hooks/guard_tools.py`). Only the user lifts that block.
14. Typed members only, never fixed offsets: code reaches data through declared struct members, never through casts such as `*(int *)((char *)this + 0x28)`.
15. Every type is declared once, in `src/types/`, one header per type (`src/types/NAME.h`, guard `TYPES_NAME_H`). Sources include the headers; they never define a struct, class or union themselves. When two functions use the same type, they share one header (add members to it, never a second copy). Types that exist only for the LTCG harness (the `*Roots` objects) live in `src/types/harness/`. Win32 base types are headers too (`WinTypes.h`, `LARGE_INTEGER.h`, ...); the imported functions are declared in `src/win32_api.h`. A bare forward declaration (`struct Child;`) is not a second declaration.
16. Unknown fields are typed members named `unk_OFFSET` (lowercase hex of the field's offset, at least two digits: `unk_04`, `unk_1ac`), never padding (`char pad[N]`). An unknown range is `int unk_OFFSET[N]` when it is 4-aligned and a multiple of 4 bytes, else `unsigned char unk_OFFSET[N]`; split it into single members as soon as one field in it is known. Comment each known member with its offset (`// +0x28`).
17. Generated placeholder classes (gen\gen.py) live in `src/types/gen/`, one header per class, named `Gen_<address>` (the class's vtable address, lowercase hex, 8 digits; guard `TYPES_GEN_<ADDRESS>_H`). Every one is listed in `data/genclasses.csv` (placeholder, vtable address, source batch, uncertain), so a later rename is a single mapping plus a re-record of the functions that use it. When several deleting destructors call the same destructor, that destructor belongs to a placeholder base `Gen_<destructor address>` with an empty vtable column (its vtable is unknown), and each class is `Gen_<vtable> : Gen_<destructor>` with an implicit destructor. `uncertain` is `yes` when the deleting destructor is not in slot 0 or 1 of the vtable the generator found (or the class is listed in gen\gen.py's UNCERTAIN_SDD): the real vtable may start later, at an address code never stores. Directly called free functions are `Gen_fn_<address>`, declared in `src/gen_fn.h`. Slots of RTTI classes use the real class names (`src/types/<ns>_<NAME>.h`, vfNN placeholders, bases from RTTI); the generator never edits a hand-written header. Generated sources are `src/genN.cpp` and `src/ltcg/genN_gl.cpp` (+ `src/ltcg/nogl/genN_stubs.cpp`); every variant the generator tried is logged in `data/genlog.csv`.

## Commands (run from the repo root, Windows Command Prompt)

| Command | Use |
| --- | --- |
| `python tools\status.py next N MAX MIN` | list unstarted Saber functions by size |
| `python tools\show.py ADDR` | tracker row + Ghidra decompile/disassembly (from `decomp_dir`) or bytes |
| `python tools\dump.py ADDR SIZE` | raw original bytes (disassembly if `capstone` is installed) |
| `python tools\verify.py src\FILE.cpp [--record] [--brief]` | build the file and check every `// @match ADDR SIZE NAME_PART Friendly::Name` line; `--record` writes `data\verified.csv` + status; `--brief` = table + first differing instruction with 3 of context |
| `python tools\reverify.py` | rebuild every source, re-check every matched/matched_hint function (end of each batch) |
| `python tools\matchcheck.py OBJ NAME ADDR --size N` | detail for one function: your bytes vs original |
| `python tools\flagsearch.py SRC NAME_OR_ALL ADDR --size N [--extra "..."]` | try many compiler flag combinations |
| `python tools\status.py set ADDR STATUS [NAME] [NOTE]` | update `data\status.csv` |
| `python tools\callgraph.py` | caller map from decomp_dir to `C:\timeshift-work\callgraph.csv` (never commit) |
| `python tools\rtti.py [--top N] [--pilots N]` | parse MSVC RTTI into `data\classes.csv` (Saber) and `data\classes_middleware.csv` (Havok, FMOD, CRT/std, DirectX): bases, vtable, slots, sizes and status counts from status.csv; prints top classes and pilot candidates |
| `python tools\names.py [--examples N]` | name suggestions from strings the code references (`Class::Method`, `__FUNCTION__`, log prefixes, script bindings) into `data\names.csv`; never applied to status.csv |
| `python tools\rich.py [EXE]` | parse the exe's Rich header (comp ids, builds, object counts, checksum); flags builds other than 50727; analysis only |
| `python tools\progress.py` | draw `progress.svg` (Saber region, stacked bars by functions and by bytes) from data\status.csv + data\verified.csv and print the numbers for the README table; analysis only |
| `python tools\ltcg_scan.py` | fill the `ltcg_suspect` column of `data\status.csv` (status untouched) |
| `tools\ltcgbuild.bat` | build `src\ltcg\*.cpp` with /GL, link with /LTCG into `build_dir\ltcg\ltcg.exe` + map |
| `python tools\ltcgcheck.py src\ltcg\FILE.cpp [-v] [--brief] [--record]` | compare linked LTCG functions with the original (capstone, address operands masked); rebuilds first unless `--exe` is given |

Ghidra output is exported to `decomp_dir` (config.ini, outside the repo, NEVER commit it: it is derived from the game). One file per function, `00463880.txt`.

## Recognising whole-program (LTCG) functions: skip them, set status `ltcg`

- Ghidra shows `in_EAX`, `in_EDX`, `unaff_ESI`, `unaff_EDI`, `unaff_EBX`.
- A register is loaded just before a call that Ghidra shows with no arguments, and that register was saved with `push` (e.g. `push edi / mov edi,[esp+8] / call`).
- `mov eax,esi / call` before a call with no other setup (eax passed as an argument).
- Functions that read `eax` as `this`.
Do not spend more than a couple of attempts on a function that looks like this.

## Patterns that matched

- Flag setters: `if (on) flags |= mask; else flags &= ~mask;` (int `on`), also 16-bit.
- A bool helper with two exits matters: `bool IsEmpty() const { if (p == 0) return true; return *p == 0; }` used as `if (flag == 0 || !IsEmpty()) return a;` reproduced `sete al / test al,al`. Writing the condition inline did not.
- Unknown ranges as `int unk_OFFSET[N]` members place known fields at the right offsets (rule 16; `char pad[N]` is no longer allowed).
- `memcpy(dst, src, n * 8)` produced the three-adds shift with the current flags.
- Bitfields: `mov eax,[f] / shr eax,N / and eax,1` = an `unsigned x:1` bitfield read into an int. `mov eax,[f] / shr eax,N / test al,1` = the same bitfield returned through an inline `bool IsX() const { return x; }`. Testing the bitfield directly gives `test byte ptr [f],mask` instead.
- One shared `xor eax,eax / ret` at the end means nested ifs with a single `return 0`. Early returns at each test give a separate `xor/ret` per test.
- Container append: `push 1 / push &v / push count / call Insert` with the count loaded into edx came from an inline `PushBack(const T &v) { Insert(count, &v, 1); }`. Calling Insert directly put the count in ecx.
- A parameter's stack slot reused for a local (`mov [esp+8],eax / lea eax,[esp+8]`) appears when the local is declared after the early-return test.

## Workflow per function

1. `python tools/status.py next 20 128` to choose; `python tools/dump.py ADDR SIZE` to see the bytes.
2. Write C++ under `src/`, mirroring the original source path when known. Put every new type in `src/types/` first (rules 14-16), reusing the existing header when the type is already known.
3. `tools\build.bat src\file.cpp`, then `python tools\matchcheck.py C:\timeshift-work\build\file.obj NAME ADDR --size SIZE`.
4. Iterate on the C++ until `EXACT MATCH` (`python tools\verify.py src\file.cpp --brief`), at most 6 attempts; otherwise record why (`near` + note).
5. `python tools\verify.py src\file.cpp --record`, then `python tools\reverify.py` at the end of the batch, then commit.

## Status values

unstarted, identified, attempted, near, matched, matched_hint, matched_asm, library, middleware, patched, ltcg.

- `matched`: exact match from plain source, recorded in data/verified.csv.
- `matched_hint`: exact match that needs a `// HINT:` construct (noinline standing in for a whole-program inlining decision).
- `matched_asm`: exact match that needs an `// ASM_ALLOWED:` construct (inline asm, code sections, raw code bytes).
- Only `matched` counts in `status.py summary`; status.py never raises a recorded status (matched_asm < matched_hint < matched).

## Findings log

- 2026-11-21: first matches. Flags `/c /O2 /Ob2 /Oy /GS /Gy /EHsc /MT` with cl .762 reproduced 9 small functions exactly (4 trivial ones, SetFlag, SetPtrField, GetVec, CopyInt, CopyFloat). These are too small to prove /GS, /EHsc, /Ob2 or /Gy; confirmed so far: optimised build, frame pointer omitted, ordinary thiscall/stdcall.
- 0059e940 (12 bytes: push esi / mov esi,ecx / call / pop esi / ret 8) does not come out of cl with any plain C++ we tried. The original keeps `this` in esi across the call for no visible reason. Probable cause: LTCG custom calling convention. Treat functions like this (and 0070f470, same shape) as LTCG and skip.
- Functions that use eax as `this` (e.g. `mov eax,[eax+3Ch]`) are likely LTCG too.
- 2026-11-21: matched so far with the guessed flags: 4 trivial, SetFlag, SetPtrField, GetVec, CopyInt, CopyFloat, SetFlag16, two flag-guarded getters (00486790, 004a3750), SetCell (00463880), Copy (004b0470).
- SSE: 00403810 (and 0048b780) use SSE instructions. 00403810 is `push ebp / mov ebp,esp / and esp,-16 / sub esp,16 / movss xmm0,[ebp+8] / sqrtss xmm0,xmm0 / movss [esp],xmm0 / fld [esp] / ... ret 4`. `sqrtf(x)` with /arch:SSE, /arch:SSE2, /Oi, /fp:fast always gave x87 `fld / fsqrt / ret` (7 bytes). The aligned frame suggests an `__m128` local, so try SSE intrinsics (`_mm_sqrt_ss`) in `src/try10.cpp`.
- Method: for each function paste Ghidra's decompile, write the C++, mark it with `// @match ADDR SIZE NAME_PART Friendly::Name`, run `python tools\verify.py src\file.cpp --record`.

- 2026-11-22 batch1 (src/batch1.cpp): 6 matched (Random::Next 00623280, CloseNetSocket 007b1c90, four Stamped setters 007c8c00/007c8e20/007c9030/007c9220). Notes:
  - Of the 40-byte unstarted functions, about 2 in 3 were LTCG. 007f5290 (the free/release routine) takes its argument in eax, so any caller doing `mov eax,X / call 007f5290` or `jmp 007f5290` is LTCG.
  - A 64-bit flag word updated with `flags |= c` compiles as `mov eax,[hi] / or [lo],c / mov [hi],eax` (the high half is reloaded and stored back). Seeing that pattern means an `unsigned __int64` field. It is 8-aligned, so pad the struct to match.
  - Imports: 0xd11310 QueryPerformanceCounter, 0xd11544 timeGetTime, 0xd114b0 SendMessageA. 0x00a95e74 is a `jmp [0xd115b8]` thunk (ws2_32 by ordinal, probably closesocket). Declare it without dllimport so the call goes through `call rel32`.
  - Unsolved (status near): 005c8880/005c88b0 have an aligned frame (`push ebp / and esp,-8 / push ecx`) around a 64-bit flag update. 007e4f60 reserves 12 bytes where we reserve 8. 00768390 differs only in register choice. None of these changed with /O1, /Ox, /Ob1, /GS-, /Oy-, /arch:SSE(2) or /fp:fast.

- 2026-11-22 LTCG pilot (tools/ltcgbuild.bat, tools/ltcgcheck.py, src/ltcg/):
  - **Whole-program functions can be byte-matched with our toolchain.** cl .762 /GL + link 8.00 /LTCG picked the same custom convention as the game for 00665c80 SlotStore::DeleteAll (`this` in eax, ESI/EDI saved): exact match from plain C++, no tricks. The same flags as non-LTCG (`/O2 /Ob2 /Oy /GS /Gy /EHsc /MT`) plus /GL. Compiling it with /O1 breaks it.
  - What doesn't carry over is the **inlining decision**. In a 3-function program LTCG inlines the helper into both callers (00504b00, 0067ec90). Moving the helper to its own .cpp or building the callers with /Ob1 doesn't change that. With `__declspec(noinline)` on the helper, the callers match exactly (`mov eax,[esi+24h] / pop esi / jmp helper`). Treat noinline as a stand-in for a whole-program decision (macro `LTCG_NOT_INLINED`) and keep such callers at status `near` until a better approach is found, for example linking enough real code that the inliner decides the same way.
  - Each src\ltcg\NAME.cpp defines `void LTCG_ROOTS_NAME()`. Reach top-level functions through a `volatile` member-function pointer so their own convention stays standard; call helpers only directly, so LTCG is free to change their convention.
  - ltcgcheck masks a 32-bit operand only when it looks like an address in both exes (a constant like 0x1000000 lies inside the game's image range). src/ltcg/selftest.cpp re-checks two non-LTCG matches as a harness test.
  - ltcg_scan: 8,400 of 21,814 Saber functions (38.5%) show callee-side signs, rising from about 14-22% at 32 bytes and below to about 50% above 256 bytes. This undercounts: only 12 of 38 hand-marked `ltcg` functions are caught, because callers that pass values in eax/edx/esi show no sign. `align8` frames (2,338) are among the signs, so the batch1 near misses 005c8880/005c88b0 may be LTCG.
  - .bat files written with LF line endings fail under cmd with "is not recognized"; write them with CRLF.

- 2026-11-22 guardrails + batch2 (src/batch2.cpp): 10 of 10 matched (00910120, 0092fdc0, 009335f0, 00935760, 00939640, 0093ee30, 00949300, 0096f740, 0097eb50, 009849a0). Six matched on the first build; the other four took a second build with variants. All existing matches were re-verified and backfilled into data/verified.csv (31 in total). Notes:
  - Source hashes normalise CRLF to LF, because a git checkout on Windows rewrites line endings.
  - In the Bash tool, `\\` inside a heredoc arrives as `\`, even in a quoted `<<'EOF'`. In Python snippets use `chr(92)` or edit with the Edit tool.
  - guard_tools.py blocks any shell command that names a protected file and also contains a write word (`open(`, `rm`, `cp`, ...). Run edits and `python tools\verify.py` as separate commands.
  - `00402a90` calls operator new (007f4eb0) with the size in eax, so it is in an LTCG module, yet its own entry is standard thiscall and its caller 0092fdc0 matched without /GL.
  - src/try10.cpp: `_mm_cvtss_f32` is not in the VS2005 headers; `_mm_store_ss` builds. 00403810 still differs (xmm1 + xorps).

- 2026-11-22 batch3 (30 functions, 100-300 bytes, callees before callers; src/ltcg/batch3a.cpp, batch3b.cpp, batch3c.cpp, src/batch3.cpp, src/pending/):
  - **The game is built with `/arch:SSE /fp:fast`.** All 30 recorded obj matches still match with those two flags added (with `/arch:SSE2 /fp:fast`, GetVec 004326b0 breaks). 11 functions in this batch match exactly only with them (5 plain, 6 LTCG). config.ini is locked, so they are parked as `near` with sources in `src/pending/` (see its README). Adding the flags to config.ini (and to the LTCG build) would let them be recorded.
  - Under /fp:fast, parentheses matter: `((y1 - y0) * (x - x0)) / d + y0` matched; without the inner parentheses cl moves the division earlier.
  - fabs is an inline integer mask: `inline float FAbs(float f) { *(unsigned int *)&f &= 0x7fffffff; return f; }` (stores to the stack, then `and [esp],7fffffff`).
  - LTCG propagates `this` for single-instance objects: the constructor and members of the global quantisation table (00630890, 00630b00) address the global directly, and the constructor ends `mov eax, offset g / ret`. Write them as normal members; the LTCG link reproduces it.
  - LTCG adds an `and esp,-8` frame unless every caller is known to keep the stack 8-aligned. Harness roots that call such a function directly need their own aligned frame (a `volatile double` local); see 00572e40.
  - `strcmp(s, "") == 0` compiles to `mov ecx,1 / xor edx,edx / repe cmpsb`. `memcmp(a, b, 16) == 0` returned as `int` (not bool) gives the dword loop plus byte tail of 005adca0.
  - Binary search with inline strcmp (0058a930) and an id compare (005adca0) matched under LTCG first time; LTCG picked `this`/args in eax/ecx itself.
  - status.csv sizes can be short: 00635220 is 172 bytes, not 165.
  - Unexplained walls: (a) an extra reserved 4-byte stack slot (`push ecx` or `sub esp,N+4`) in 004274c0 and 004215f0; not the SSE flags and not LTCG alignment; same as batch1 007e4f60. (b) The original keeps small 3-iteration loops rolled (004041f0, 0048d2d0); cl unrolls them under every shape and flag set tried. (c) Normalize 00403e00/00403eb0 has a `push ebp / mov ebp,esp` frame without alignment; `__m128` locals give `and esp,-16`.
  - Guardrail gap: `ltcgcheck.py NAME ADDR` (single-function mode, also with --exe/--map) does not add to data/attempts.csv; only file mode does. Batch3 counted those runs by hand.
  - Known globals: 00fcab34 session (mode at +0x3c; 2 and 4 = remote, 3 = another mode); 00fcab38 messenger (Send at vtable +0x3c); 00ec0138 / 00ec0144 unit X / Y vectors; 00d7037c = 1e-6f; 01096c68 the global Random; 01095f64 a Vec3 used as base direction and spawn position.
  - Shell: guard_tools.py also blocks commands whose text (even a comment or a status note) contains a tool name plus a write word such as "copy"; write such files with the Write tool.

- 2026-11-23 batch4 (src/batch4.cpp, src/ltcg/batch4a-e.cpp, src/ltcg/batch4_script.cpp): 21 new matches (11 plain, 10 LTCG).
  - SSE intrinsics are real source: 00403810 is `_mm_store_ss(&r, _mm_sqrt_ss(_mm_load_ss(&x)))`; `_mm_set_ss` adds an `xorps`.
  - LTCG harness rules: (1) call roots through a `volatile` object pointer (`T *volatile g_obj; (g_obj->*fn)()`), not `((T *)0)->*fn`, or LTCG treats `this` as a constant address. (2) Globals the game passes by address must escape (`T *volatile ref = &g;`), or LTCG proves nothing can alias them and drops the reloads (00689de0). (3) LTCG merges equal float constants across files: a `const float g_eps = 1e-6f` in one file renames the `1e-6f` literal in another, which conflicts with the recorded `__real@...` name. Use literals.
  - LTCG conventions seen: arguments 1-2 in eax/ecx, the rest on the stack; a member function keeps callee-pop (`ret N`) and a free function does not (0061d6b0); a leaf can return its float in xmm0 (0061fb80). **Unsolved:** in our link LTCG passes the stack argument in ebx/bl where the game pushes it (00631dd0, 007a0a10, 007ba520). Busy registers at the harness call site did not change it.
  - The refcount in a non-primary base causes the double null test (`test eax / lea esi,[eax+4] / test esi`). A two-exit `static int Unref(RefCounted *)` gives `setle al / test eax,eax` (0047c430, 00417240).
  - Register/CSE choices follow inline helpers: `IsLocalRow(x)` fixed 00962b80; `int team = pl->team;` as its own statement before a `Get()` branch fixed a hoisted load (00850d40).
  - Loops: a 3-iteration `for` with a heavy body (divide + clamp) stays rolled in cl, so 0062fdb0's unrolled original was written out by hand. A small body (004041f0) stays rolled only as a `do/while`.
  - Scheduling: copying inputs to locals first makes cl load everything before any store (00620850). `a = b = c = 0` stores right to left (0062a420). Declaring the destination reference before the source swaps the pointer increments (0061d6b0).
  - An explicit member-wise `operator=` with plain members matched 009605d0; if the 8-byte element type has its own `operator=`, the copy loop counts up instead of down.
  - status.csv size short again: 0061d6b0 is 209 bytes (second `ret 4` at 0061d77e), not 206.
  - 01095f64 is `g_baseDir` (00572e40, also used by 00689de0).
  - 007ba630 has a /GS cookie (`char buf[64]`), so a match would prove /GS. It is near: it depends on the ebx convention above.
  - Walls: the `push ecx` reserved slot also shows in 0075e410, an LTCG constructor using the eh vector constructor iterator (not a struct temporary, not a member destructor). 007a3b90: cl threads past a mode byte it just stored, while the original re-reads it. 0055a090: the original recomputes `(start + i) % cap` for every component.
  - The guard also blocks one Bash command that both edits a source (python heredoc) and runs tools\verify.py; run them separately.

- 2026-11-23 batch5 (src/types/, src/batch5.cpp, src/ltcg/batch5a-d.cpp): types round (rules 14-16; 67 matches re-recorded unchanged), then 9 new matches: 2 plain (007bbf90, 007c3970) and 7 LTCG (Part A's six and 007aca20).
  - Part A, the 37 hand-marked `ltcg` functions, one attempt each: 6 matched (00404b20, 00519160, 00501f90, 004f3960, 0054c5d0, 00754420), 31 set to `attempted`. The 38th of AGENTS' "38 hand-marked" was 00665c80, matched in the pilot.
  - **The game's global operator delete is inlined everywhere and forwards to the allocator's free 007f5290 (pointer in eax).** src/ltcg/batch5b.cpp models it (`operator delete` -> `MemFree`, a stand-in body); the existing LTCG matches did not change. Calls `mov eax,X / call 007f5290` or `jmp 007f5290` are `delete X`; 004024f0 / 00646060 / 006dbfa0 are container destructors ending in that tail jump.
  - Part A walls: our LTCG inlines small helpers the game kept (inline `ReleaseResources`, generated `operator=`, the class destructor inside a scalar deleting destructor), devirtualises when the harness has one definition (00585a20), and picks other registers for several custom conventions. Do not reach an LTCG function under test through a member pointer when the game gives it a custom convention (005094e0).
  - **Part C: making 00631dd0 / 007a0a10 / 007ba520 address-taken through plain (non-volatile) global function-pointer tables changes nothing**: same custom convention, trailing argument still in ebx/bl, one copy in the map. Note the game's callees *receive* that argument on the stack and load it into ebx themselves (`push ebx / mov ebx,[esp+8]`).
  - **Not every module uses /arch:SSE.** cl emits `cmov` for min/max clamps only with /arch:SSE (checked with a scratch compile); 0077e890 has `cmp / jle / mov` for all its clamps, so its module was built without /arch:SSE. With config.ini locked to one flag set such functions cannot match; look for missing cmov in near misses.
  - 00682a20: the EH frame with its /GS cookie (`mov eax,[__security_cookie] / xor eax,esp / push eax`) and frame size come out exactly with the project flags; the rest hits the GlobalLock wall (cl threads the mode it just stored; the game re-reads it), as in 007a3b90.
  - Inline helpers returning `int` give the game's `neg / sbb / neg` (009967e0) and `mov ecx,1 ... setne` (007a0da0, with `return SeqLess(b, a) != 0;`). A bool helper gives `setne` / byte registers instead.
  - Helpers on a member sub-object (KeyMaskArray inside BindingIter) make cl reload the sub-object's fields after stores to sibling members, as the game does.
  - 007c3970 matched once the run loop kept the game's variable roles (run start advanced by the skip loop, then copied back to the walking index); a single index or a fresh start/end pair gave other registers.
  - 007bbf90 is a DIK -> DIK remap table (int[256] at +0x12a8, indexed by DIK code); src/types/DikCode.h names the codes.
  - `unsigned short` bitfields read through an inline bool give `mov al,dl / shr al,1 / test al,1`; with `unsigned char` bitfields cl tests the byte directly (00682a20, 00971280).
  - status.csv sizes were short (Ghidra stops before a tail jump or a second return): 004024f0 / 00646060 / 006dbfa0 43, 0077d390 49, 00631dd0 202, 007a0a10 180, 00682a20 427, 009ae070 437. All fixed from the code end.
  - Tools: `ltcgcheck.py FILE` without `--record` did not rebuild and compared a stale exe (one batch5 run was lost to this); fixed in the flags round, it now always rebuilds unless `--exe` is given. The guard also blocks status notes containing words like "deleting", "copy" or "moves" when the command names status.py; put such calls in a script file. The VS2005 install has no user32/winmm import libraries (see files outside the repo).

- 2026-11-24 flags round (tools only): per-file `// @flags`, exact flags per build in verified.csv, FLAGS CHANGED in reverify, rebuild on `ltcgcheck.py FILE`, `raw` column (see "Per-file flags" above). The first reverify flagged the four src/try2.cpp records (00402f80, 0046bb70, 004f8c20, 00631a10), recorded on 2026-11-22 without `/arch:SSE /fp:fast`; they still match with the current flags and were re-recorded (hashes unchanged).

- 2026-11-24 RTTI (tools/rtti.py): 623 type descriptors, 741 locators/vtables. 176 Saber classes (168 with a vtable, 1,937 slots, 211 KB of slot functions, 11 slots matched); 447 middleware/library classes. Notes:
  - 00a5d631 is `_purecall` (`push [__pPurecall]` / `_decode_pointer` / `push 19h` / `_amsg_exit`); every pure virtual slot points there. rtti.py leaves it out of its counts.
  - Vtable slots are read until a non-code pointer or an address the code references (the next table); vtables are back to back in .rdata, separated by their locator pointers.
  - The Saber `dsDATA_TYPE*` classes have their methods at 0x9c8890-0x9ca0d0, inside the "gap" region (0x9bd000-0x9cb000), so part of the gap is Saber code.
  - Havok base classes (hkReferencedObject, hkBaseObject, hkEntityListener, hkVehicle*...) have slot functions at 0x912000-0x92b000, inside the region marked saber: probably inline virtuals of Havok headers emitted in Saber modules. Treat that range with care.
  - Not checked yet: whether some Saber modules were built with /GR- (vtables with no locator pointer before them would show it).

- 2026-11-24 batch6, class pilot txmTEXTURE (vtable 00db5554; src/types/txmTEXTURE.h, src/txm_texture.cpp, src/ltcg/txm_texture_gl.cpp): 22 of 32 class functions matched (20 of 24 virtual slots, the destructor and the scalar deleting destructor). src/txm_texture.cpp is built plain and is also listed in src/ltcg/nogl.txt (`..\txm_texture.cpp`), so that the LTCG link has the whole vtable. Notes:
  - **/GS shadows pointer parameters**: in a function with a /GS buffer, cl copies pointer arguments to registers or slots below the buffer at entry. An original that loads its arguments first thing (vf06 00763300, vf09 00764540) has pointer parameters; declared as `int`, they are loaded lazily and nothing matches.
  - Flag words: separate `or [m],X` / `and [m],~Y` instructions come from inline `Set(mask)` / `Clear(mask)` members (txmFLAGS). Bitfield stores or `|=`/`&=` written inline are merged into load/and/or/store. The reads (`shr / test al,1`) come from `bool IsX() const { return (bits >> N) & 1; }`.
  - **MemFree stand-in (batch5b.cpp) rules**: the game passes the pointer to 007f5290 in eax and its LTCG knows the free never throws. A stand-in that keeps `p` across calls gets edi. A stand-in that calls nogl code is not provably nothrow, so callers with an EH frame store an extra `-1` state before freeing a temporary (Create 007633e0). The stand-in now uses `p` only first, calls nothing outside /GL, and is big enough not to be inlined. batch5b's own 13 `@match` lines were never recorded (failed Part A attempts), so a 0-of-13 there is not a regression.
  - LTCG gave a varargs /GL stand-in (StrFormat 009ca6f0) a register argument; keep stand-ins of other modules in nogl files even when varargs.
  - A refcounted string destructor matched as `SharedRep *r = rep; if (--r->refs == 0) delete r;` (load before the vptr store); SharedRef got this as its destructor. SharedRef and RegHandle (00402a90, the empty-string init) are probably both dsTSTRING<char>; merge them before the constructor 007630e0.
  - Workflow: `ltcgcheck.py FILE` counts an attempt for every failing `@match` line, so park the lines you are not working on.
  - Walls (batch6): vf09's descriptor (txmDESC) zeroes +0x1c..+0x2c with a second zero register (int, unsigned, pointer and nested-ctor variants give one register; float gives xorps, or fldz without /arch:SSE). 007641b0 inlines 00763ff0 in 4 of 6 calls (LTCG inlining budget), which blocks vf08.

- 2026-11-24 batch7, classes net::GAMESPY_TRANSPORT (src/net_gamespy_transport.cpp, src/ltcg/net_gamespy_transport_gl.cpp) and snd::BUFFER_FMOD (src/ltcg/snd_buffer_fmod_gl.cpp), plus txmTEXTURE part C. 29 new matches: GAMESPY 15 (11 plain slots; base TRANSPORT's slot 17 and deleting destructor; GAMESPY's deleting destructor and destructor as matched_hint), BUFFER_FMOD 14 (all reconstructed slots but KeyOff, plus both destructors). Part C: 0 of 3 attempted. Notes:
  - **Method names from strings**: BUFFER_FMOD's thread check logs `__FUNCTION__` ("snd::BUFFER_FMOD::Term" ...), so every slot's real name is in the exe. Look for such strings before naming slots vfNN.
  - Range checks `test eax,eax / jl` then `cmp eax,N / jae` come from `i < 0 || i >= sizeof(a) / sizeof(a[0])` (the size_t count makes only the second test unsigned); `i >= 32` merges both into one unsigned compare.
  - `*out = NetAddr();` (value-initialised temporary) zeroes through `xor eax,eax`; member-wise `= 0` stores immediates. A field-by-field copy addresses the enclosing element (`add eax,ecx` + offsets); a struct copy addresses the member (`lea`).
  - Flag words: an inline `bool IsX() const { return (flags & 1) != 0; }` gives `test byte ptr [m],1` and keeps later shift accessors reloading the word; testing `flags & 1` inline lets cl reuse one load. Writes are `flags |= mask` (one `or` for two bits).
  - bool results: `return f() ? false : true;` (or an if/return true/return false helper) gives `test eax,eax / sete al`; `f() == 0`, `!f()` and `r == 0` give `neg / sbb / add eax,1`.
  - The game keeps OwnedArray's methods out of line everywhere (004024f0, 00646060, 006dbfa0, 00780670, 007806b0); the small LTCG link inlines them. Explicit specialisations with `__declspec(noinline)` + `// HINT:` inside the dependent @match segments (a tagged redeclaration per dependent function) keep the tag local.
  - LTCG folds an argument that is constant at the only call site (RemoveFront(1)); a second harness caller keeps the parameter, but then it arrives in ebx (the ebx wall).
  - **String type**: RegHandle is the base (pointer, Register = 00402a90, no destructor: Tracker 0092fdc0 and HandlePair 00501f90 have no unwind code) and SharedRef derives from it (destructor, CStr, constructors). Merging them into one type with a destructor gave Tracker/HandlePair EH funclets.
  - NetAddr is `{unsigned int ip; unsigned short port;}` under `#pragma pack(2)` (6 bytes). ws2_32 ordinals: 00a95e56 htonl (8), 00a95e5c ntohl (14).
  - The GameSpy GT2 SDK sits inside the "saber" region (at least the 007dxxxx routines GAMESPY_TRANSPORT calls); treat it as middleware. Its routines take arguments in esi/edi/eax, so the slots that call them were not attempted.
  - Tools: to park a failing line, remove the `@match` token (the regex matches anywhere in the line); parked lines widen the previous segment, so a later tag can spill into it. Check recorded functions with the re-verify tool, not a file run of the LTCG checker: a file run counts an attempt for every unrecorded failing line in it (batch5a/5b lines were counted this way in batch6 and batch7).
  - status.csv size short again: 00780670 is 49 bytes (tail jmp), not 46.
  - Walls: KeyOff 007beb90 (game loads the stream into eax, ours esi; same size); GAMESPY constructor 0077f7b0 (no `and esp,-8` frame in our link); txmTEXTURE constructor (game passes this on the stack); 00763ff0 (game passes path in ecx).

- 2026-11-24 tools round: attempts count only when the function's source segment changed (`src_hash` in data/attempts.csv); `@match` only at the start of a `//` comment line; tail rule (last original instruction is a terminator); raw counted only inside a function's own segment; reverify prints a table of flag sets by address range. data/attempts.csv cleaned: 34 rows inflated by repeated or mistaken runs set to 1 (every one had at least one real attempt): the 7 unrecorded batch5a and 13 unrecorded batch5b functions (Part A attempts, then counted again by later file runs), the 9 BUFFER_FMOD functions of the run after the failed sed, the 4 GAMESPY functions and vf09 00764540 of the parked-line mistake. Statuses were not changed. All 127 records pass the tail rule and keep every `@match` line.

- 2026-11-24 names (tools/names.py, data/names.csv; analysis only): 504 suggestions (303 Saber functions, 186 vcall thunks, 15 elsewhere); all 13 BUFFER_FMOD names already in status.csv agree. Notes:
  - `__FUNCTION__` strings exist only for snd::SYSTEM_FMOD / snd::BUFFER_FMOD / snd::INFO_ITERATOR_IMPL (67 functions in total, 52 Saber at high confidence). Only 74 strings in the exe contain `::`.
  - Most names come from script bindings: the registrar calls 008f8af0 with `push 0xd72b10 / push HANDLER / push "Name(arg : type)"`. HANDLER is a function, or a vcall thunk `mov eax,[ecx] / jmp [eax+N]` (a virtual method, slot N/4 of the registering class); a null handler means a script event declaration. The registrar itself is not the named function.
  - Havok timer strings carry a `Tt` / `Lt` prefix (`TthkWorld::getClosestPoints`).

- 2026-11-24/25 batch8, classes vidPASS (vtable 00db84b4) and d3dPASS_BASE (00db8584) (src/types/vidPASS.h, d3dPASS_BASE.h, vidDEFINE*.h; src/ltcg/vid_pass_gl.cpp, nogl/vid_pass_stubs.cpp): 26 new records (25 matched, d3dPASS_BASE::vf13 matched_hint). Part C (ebx wall) experiment: see below. Notes:
  - The pass module is LTCG (deleting destructors free through 007f5290 in eax; vidDEFINE_SET constructor this in esi, assignment this in eax / source in esi; vidPASS constructor 007a5ed0 this in edi; define registration 007a5480 set in eax). vidPASS::passes[15] at 0107ff00 holds the 15 passes; 007a6410 creates them (inlined derived constructors, not attempted).
  - vidPASS (0x634 bytes) = vptr + vidDEFINE_SET: 192 named shader defines {name, kind} and two 192-bit masks (kind 1 = vertex shader, 2 = pixel shader). vidPASS::Init (007a6de0) registers defines 104-166, d3dPASS_BASE adds 0-7. vidDEFINE_MASK (16 bytes by value) is a define set; slot 23/24 map it to a 64-bit vertex key; CountPermutations (007a7c70) visits every subset of a list of define ids.
  - Flags: vf16 (007a8170) uses SSE code, and every match holds with /arch:SSE /fp:fast or without, so the module uses the default flags. vf01's `setge / sub / and` clamp stays unexplained (cmov with SSE, a branch without, folded as a ternary).
  - An array member with a non-inline element constructor: the game calls the vector constructor iterator (004022b0, out of line); our small LTCG link inlines it. The element constructor (007a5ec0) must not be visible in the TU, or cl inlines it as well (it is in nogl/vid_pass_stubs.cpp).
  - Find (007a6da0) matched as `found = 0; ... found = passes[i]; break; ... return found;` (the game keeps the zero in ebx). The generated vidDEFINE_SET::operator= copies the second mask through a base register only when the masks are struct members (vidDEFINE_BITS).
  - LTCG inlining decisions again: 007a5560 / 007a5600 are out of line in the game (noinline + HINT made vf13 match). A callee in another /GL module whose register use the caller relies on (vf16 keeps edx across 0061cce0) must be modelled as /GL code, not as a nogl stub.
  - A per-file `// @flags` experiment counts an attempt for every function of the file that has no counted attempt yet (the segments are new to attempts.csv), even ones that match with the normal flags.
  - Globals: 010363ec is the renderer (vidRENDERER; batch5c.cpp calls the same address g_keySeek), 01033a7c the texture binder (vidTEXTURE_MGR; batch5b.cpp's g_trackUsers), 00ec8188 an identity Mat4, 0061cce0 Mat4::SetTranspose (SSE), 005a5cc0 ColorF::SetARGB (x87 module).
  - status.csv sizes short again: 007a6da0 58 (not 50), 007a7390 179 (not 176).
  - Part C (ebx wall, 2 counted runs): hypothesis 1 (real virtual method of a class whose vtable the harness instantiates) was already in place for 0077fdc0 ReadPacket, and its callee RemoveFront still got n in ebx; a real virtual is fully standard by construction, and 007a0a10 (this in eax) / 00631dd0 (free function) cannot be virtual. Hypothesis 2 (a caller in a nogl file): 007806b0 RemoveFront and 007a0a10 Receive then take the trailing argument on the stack, but the whole convention becomes standard (this in ecx; Receive's seq on the stack too), while the game keeps this/first arguments in registers and only the trailing one on the stack. Neither reproduces the game. Pattern across 9 cases now (007806b0, 00631dd0, 007a0a10, 007ba520, 007a63c0, 007a7c70 and their callers): the game's LTCG never passes an argument in ebx, ours always chooses ebx for the last register argument; possibly a different code generator (c2.dll) at the game's link.

- 2026-11-25 batch9 (tools/rich.py; src/types/d3dPASS_FOG/DISTORTION/IMAGE_FILTER/ADVANCED_HDR/CUSTOM.h, FOG_COMBO_ENUM_CALLBACK.h; src/ltcg/d3d_pass_gl.cpp, nogl/d3d_pass_stubs.cpp): 25 new LTCG matches. Notes:
  - **Rich header** (checksum valid): Utc1400_CPP 50727 x1070 objects, Utc1400_LTCG_CPP 50727 x691, Utc1400_C 50727 x198, Masm800 50727 x65, Linker800 50727, Cvtres800 50727, Implib800 50727 x6; older tools only in libraries: Utc1310_C/CPP builds 3077/4035 (8 objects, VS2003), Implib710 4035 x33 (VS2003-era import libs, probably the DirectX/Bink SDK), Cvtomf600 8447 x1, AliasObj800 50327 x5 (the version VS2005 ships). The header stores the build (50727), not the revision, so .762 vs RTM cannot be read from it. 691 of 1761 C++ objects (39%) are /GL, matching the ltcg_scan estimate (38.5%).
  - The five passes derive from vidPASS directly (RTTI), not from d3dPASS_BASE. Each has its own define ids from 0 (nested enums in the class headers). The small inline virtuals (GetName, vf09, deleting destructors) sit at 007a6xxx in the vidPASS module (emitted with the factory 007a6410 that constructs every pass); FOG's methods are in that module too, the other four classes have their own modules at 007cd770-007cf5f0. Constructors exist only inlined in 007a6410.
  - vf09 compares `name[0]` with the pass kind (fog 8, custom 14, distort 16, image_filter 17, adv_hdr 20); vf12 asks the layer list for the layer of that kind (vidLAYER_LIST::Find 0093cae0, thiscall on the list). vidPASS_STATE: +0x0c define mask, +0x1c flags (ushort). vidLAYER: +0x14 mode (signed char), +0x2c fillFlags.
  - The permutation callback base is RTTI `vidDEFINE_PROCESSOR` (was vidSHADER_COUNTER; renamed, vid_pass_gl.cpp re-recorded). Its slot 0 is a virtual destructor; FOG_COMBO_ENUM_CALLBACK (and GRASS/TREE_LEAF/DECAL *_ENUM_CALLBACK) derive from it.
  - **Literal-dependent store order**: in the Inits (inline vidDEFINE_SET::Add) cl sometimes stores the kind before the name. A plain cl compile shows it too, for the same Add sequence, depending only on the string (HDR's 16 Adds and IMAGE_FILTER's first 16 come out name-first, CUSTOM's from the 2nd Add kind-first); the game is name-first throughout. Probably a scheduler tie-break that depends on the translation unit; four Inits near.
  - Branch layout: `if (x) { many calls } else { one call }` reproduced 007cf5f0; Ghidra prints it as an early return with the test inverted.
  - A 6-iteration `for` over bits (`if (flags & (1 << i)) mask.Set(i)`) unrolls into the game's `mov eax,1<<i / test byte ptr [m],al / or [d],eax` (007cd830).
  - Part B (RemoveFront 007806b0; 2 runs): a scan of the exe for call/jmp rel32 and pointers finds one call (0077fe66 in ReadPacket) and ReadPacket is reached only through the GAMESPY_TRANSPORT vtable. With only that real caller, our LTCG folds n=1 out of the function (this in esi, plain `ret`); taking RemoveFront's address keeps n on the stack exactly as the game (`mov ebx,[esp+8]`, `ret 4`) but makes `this` a plain ecx argument. The game keeps n=1 a pushed parameter with a single call site and passes `this` in edi: its LTCG neither folded the constant nor used a register for the trailing argument.
  - Counting artifacts (data/attempts.csv is protected; for the user): re-recording batch5b/5c after the rename counted one attempt for each of their 22 unrecorded lines whose rows had no `src_hash` (005094e0 and 0077d390 changed for real); unparking a line changed the previous function's segment (007cd770 counted twice); diagnostic single-function runs on near functions whose segment changed with the rename counted 007a50f0 (+3) and 007a7c70 (+1). A row with an empty `src_hash` counts on any run.
  - Process: before treating a differing function as a regression, check data/verified.csv. 007a7c70 and 007a50f0 are `near` (ebx wall), not matched.

- 2026-11-25 batch10 (src/batch10.cpp, src/ltcg/batch10_gl.cpp, src/ltcg/nogl/batch10_stubs.cpp; headers inpINPUT, apDEBUG_CLIENT/apDEBUG_MSG_QUEUE, cfg_CFG_MNG, cfg_USER, PARAM_TYPE_ID/PARAM_TYPE/SETTING_TYPE, txmMANAGER, cgmWED_SYS/cgmWED_TS/cgmWED_TABLE, con_CONSOLE_CALLBACK): boilerplate sweep of 12 classes, 52 new matches (37 plain, 15 LTCG) from 56 function attempts; 1 near.
  - **No PGO.** The Rich header has no POGO comp ids (Utc1400_POGO_I/O_C/CPP; all 691 /GL objects are Utc1400_LTCG_CPP), the exe has no pgort/.pgd/.pgc/PogoSafeMode strings, no PGO sections (.text .rdata .data CONST .tls .rsrc HATRED), one empty debug-directory entry, and no cold-code outlining: 0 conditional jumps in the Saber region leave their function's 16-aligned block by more than 4 KB. The 75 nearby block-leaving jcc are Ghidra artifacts (jump tables disassembled as code, switch cases that happen to start on a 16-byte boundary); the 529 far branches are all unconditional tail jumps to function entries.
  - Deleting destructors are boilerplate under LTCG: all 12 matched first time (inline empty virtual destructors, implicit derived destructors storing the base vtable, and destructors defined out of line, kept in a nogl file so LTCG calls them). Abstract bases get their `??_G` emitted through harness subclasses (src/types/harness/Batch10Roots.h).
  - **PARAM_TYPE_ID** (vtable 00d2094c) is the script/setting parameter type: Construct, Destruct, Get(v, dst, dstType, flags), Set(src, srcType, v, flags), Copy, Equals, GetPtr, GetTypeId (bool 1, int 2, unsigned long 3, float 4, const char * 5, dsTSTRING 7), virtual destructor. PARAM_TYPE<T> members are explicit specialisations per T. The early free-function matches 00402f80, 00403220, 00415a20 and 004f8c20 are PARAM_TYPE<int/float/bool> slots.
  - **The game's placement new has no matching placement delete**: `new (p) SharedRef` with `<new>` gets an EH frame; a plain `inline void *operator new(size_t, void *p) throw()` (src/placement_new.h) gives the game's null test without unwind code (00415690).
  - **SharedRef::Release loads rep once** (as the destructor does): the game's string assignment (00415b20, 006c69b0) is `mov eax,[esi] / add [eax],-1 / jne / call free`. Changed in src/types/SharedRef.h; no recorded function changed.
  - Near: cfg::CFG_MNG::vf09 (007e68f0) returns a string by value. Ours reserves a slot with `push ecx` and stores 0 to it: the EH "return value constructed" flag, because SharedRef has a destructor. The game's return type has the same constructor (rep = 0, Register 00402a90) but no destructor. Check this flag in the other `push ecx` reserved-slot walls (004274c0, 004215f0, 007e4f60, 0075e410).
  - apDEBUG_CLIENT has apDEBUG_MSG_QUEUE as a **virtual** base (at +0x08, behind a vbptr; secondary vtable 00dbc7e0). Its unknown slots are named mqNN so they don't clash with the client's own vfNN.
  - _inpINPUT (vtable 00db7034) is the class src/types/InputDevice.h models (007bbf90); merging InputDevice into an _inpINPUT : inpINPUT header would re-record batch5, so it is not done yet.
  - The scratch PGO scan and class picker are not tools; rerun them from the description above if needed.

- 2026-11-25 batch11 (src/batch11.cpp, src/intarray.cpp, src/elem48array.cpp; src/ltcg/snd_buffer_fmod_gl.cpp, src/ltcg/d3d_pass_gl.cpp, src/batch10.cpp): Part A 1 of 5, Part B 17 new matches (plus the callee Vec3::IsFinite 00635a00), 4 near.
  - **Return by value of a type with a destructor reserves an EH flag slot** (`push ecx` + a store of 0, for NRVO of the named local). A return type with the same constructor and no destructor (src/types/RegString.h) matched cfg::CFG_MNG::vf09 007e68f0. The rule does **not** explain the other reserved-slot walls: 004274c0, 004215f0, 007e4f60 and 0075e410 return void, `__int64` or nothing and have no class-type temporary. Scratch probes (no-destructor and destructor return types, POD/union returns, address-taken locals in inline helpers, an empty message destructor; /EHa /Zi /GS- /Oy- /RTCs /Ge) all keep our smaller frame. FOG_COMBO_ENUM_CALLBACK::Visit 007a5870 has the same `push ecx` wall.
  - **First per-file flag set in use**: IntArray::Insert 0046bba0 matched with `// @flags /O2 /Ob2 /Oy /GS /Gy` (no /arch:SSE /fp:fast). The game clamps with `cmp / jg / mov`; with /arch:SSE cl emits `cmovle`. Elem48Array::Insert 00939500, another instance of the same array template, has the same clamp (near only because of an ebx/ebp swap). Look for missing cmov in container code.
  - A shared failure exit written as `goto fail;` puts the failure block where the game has it, after the last check (_inpINPUT::vf04 00786590, vf27 007bcf70). With `return 0` at each test, or one combined `||` condition, cl places the shared block after the first one it emits.
  - A 16-bit flag word changed through inline Set/Clear members of its own small type (src/types/vidPASS_FLAGS.h) gives one RMW instruction per call and keeps nearby byte stores in source order (d3dPASS_DISTORTION::vf12 007ce220). The same helpers on the enclosing struct, or `|=`/`&=` on a plain `unsigned short`, merge into load/and/or/store.
  - `movsx / sub eax,1 / jne` on a byte field comes from `switch (x) { case 1: ... }`. `if (x == 1)` gives `cmp byte ptr [m],1`.
  - A POD struct of floats zeroed with `= {}` is stored through `xor eax,eax`; `= {0}` gives `xorps` (snd::BUFFER_FMOD::GetPosVel 007be8c0).
  - A 256-entry loop stays rolled as `if (...) a[i] = 1.0f; else a[i] = 0.0f;` (the ternary unrolls by 8), and `i <= 0xff` gives the game's `cmp eax,0FFh / jle` (_inpINPUT::vf24 007bc140).
  - LTCG: snd::BUFFER_FMOD::UpdatePosVel 007be6b0 (this in esi, one trailing stack argument) matched when called directly from the harness root. The ebx wall did not show up for this one-argument member.
  - Not attempted, with reasons: the d3dPASS vf18 slots (007a5c90, 007ce4d0, 007cd980, 007cf420) call a family of unreconstructed LTCG helpers that take constants in eax (007a1ba0, 007a1f00, 007706f0, ...). _inpINPUT::vf11 007bc6d0 converts floats with a bare `fistp` (current rounding mode); cl's `(int)` emits fnstcw/fldcw truncation, so the original is probably inline asm or a helper we cannot write. cfg::CFG_MNG::~CFG_MNG 007e6b00 calls 00401240, which takes `this` on the stack (`ret 4`). snd::BUFFER_FMOD::Init/Stop/UpdateVirtual depend on several unreconstructed LTCG callees (00776fa0, 007bee10 with this in esi, 007bd930, 0078c710, ...).
  - Types: InputDevice now derives from inpINPUT (it is _inpINPUT; offsets unchanged, 007bbf90 re-verified), with the DirectInput/XInput headers (IDirectInput8A, IDirectInputDevice8A, DIPROPDWORD, DIDEVICEOBJECTDATA, XINPUT_CAPABILITIES...). inpINPUT::vf07 takes (float, int). vidLAYER holds a per-kind union from +0x14 (fog params pointer vs mode byte) and from +0x1c (CUSTOM fill colour vs DISTORTION byte at +0x20). Range is polymorphic (slots 4 and 6) with the flags word in a union with its bitfields. IdSet is a hash set with a free-node list (IdNode, IdNodeList).
  - status.csv sizes short again (Ghidra stops early): 007661f0 162 (not 152), 007bc140 270 (not 261), 0046bba0 222 (not 219).
  - Walls: SetPosVel 007be770 (only the xmm register naming of the |v|^2 sum; an inline `Sq()` helper changes the load order but not the naming), IdSet::Remove 009491b0 (cl keeps the constant 1 in a register for four `+1` updates), Elem48Array::Insert 00939500 (this in ebx, game ebp), AdjGraph::GatherNode 009ae230 (group index and size swap ecx/edx, like Gather 009ae070).
  - Guard: a Bash command that creates a file with a heredoc and also runs a tools\ script is blocked as a whole. Write files with the Write tool or in their own command.

- 2026-11-26 batch12 (inlining flags; src/ltcg/batch12_scriptobj.cpp, src/ltcg/net_gamespy_transport_gl.cpp, src/ltcg/batch4d.cpp, src/types/OwnedArray.h): 3 new records (007ba520 matched; 0077f820 and 0077f860 raised from matched_hint to matched).
  - **`/Ob1` stops inlining only of functions that are not declared inline, and under LTCG the callee module's setting decides.** The script base constructor 0087f7f0 in its own `// @flags /O2 /Ob1 ...` file stays a call from /Ob2 callers (as in the game); in-class members, compiler-generated members (PoseState::operator= 007cd570) and the compiler's vector constructor iterator (vidDEFINE_SET 007a6030) are still inlined. `/Ob0` keeps everything out of line, including what the game inlines; no near-miss matched with it.
  - **noinline hints replaced by /Ob1 + out-of-class definitions**: OwnedArray's destructor and RemoveFront are now defined outside the class in src/types/OwnedArray.h (not implicitly inline) and net_gamespy_transport_gl.cpp is built with /Ob1: both GAMESPY destructors match with no `// HINT:`, and RemoveFront/~OwnedArray come out with the game's convention (array in edi/esi, n pushed, `ret 4`). Explicit specialisations of the in-class members were still inlined under /Ob1. With /Ob2 the same source inlines ~OwnedArray again (0077f860 161 bytes). /Ob1 does not suit every module: on vid_pass_gl.cpp it breaks 10 matches, and txmTEXTURE's partial inlining (4 of 6 calls to 00763ff0) needs /Ob2.
  - **The ebx wall depends on the whole link, not on the function.** Bisecting the LTCG build over the commits: 007a0a10 Receive is 163 bytes (bit in bl) up to batch7 and 180 bytes with bit pushed, the game's convention, from batch8 (ded556c), whose only change to the link was adding vid_pass_gl.cpp and nogl/vid_pass_stubs.cpp. 007ba520 (pkt) and 00631dd0 (n) changed the same way. The batch8/9 notes on these functions were written without rerunning them. 007ba520 then matched with one early `return 1` per test (shared failure block after the first test, as in batch11's goto-fail finding). Receive and FindNearest are at the attempt limit with small differences left (see status notes).
  - Walls: 00780670/007806b0 read the element's buffer with `lea eax,[ebx+eax+8] / mov eax,[eax]` where ours folds the load; the packet destructor in a separate /Ob2 module or a buffer sub-object with its own destructor did not reproduce it. The derived script constructors differ in store order (vptr stored first in ours, after the first member in the game; ScriptPair2 keeps a dead vptr store in the game).
  - Shell: Git Bash turns a `/Ob1` argument into a path (`C:/Program Files/Git/Ob1`); PowerShell expands `$OwnedArray` inside double quotes. Quote mangled names with single quotes in PowerShell.

- 2026-11-26 batch13 (re-check, Part B retries, /Ob sweep, cgmSEARCH; src/ltcg/cgm_search_gl.cpp, src/m3d_obb.cpp): 11 new records: 006c69b0, 007a0a10, 00477bf0, 004830d0, 00483c30, 00504b00, 0067ec90, 008ef060, 008eef70, 008ef230 (and DeleteAll 00665c80 re-recorded with /Ob1).
  - **Re-check without counting**: a read-only script (scratch) that imports `ltcgcheck.compare` / `matchcheck.check` compared all 100 near/attempted/ltcg functions with a source line (active or parked) against the current builds. Only 006c69b0 NameHolder::SetName had moved to a match (batch10's SharedRef::Release). Do not use `ltcgcheck.py NAME ADDR` for parked lines: with no `@match` segment the hash is the empty-segment hash, which differs from the stored one and counts an attempt.
  - **Fields stored before the vptr come from a second base class.** Base constructors run before the derived vptr store, so a derived constructor that stores +0x50 (or +0x50/+0x54) before its vtable pointer has those fields in a non-polymorphic second base (ScriptRefBase / ScriptRefIndex): 00477bf0, 004830d0, 00483c30 matched.
  - **LTCG callee-pop means a declared convention.** 007a7c70 CountPermutations ends `ret 24h` with every argument on the stack and an `and esp,-8` frame: declared `static int __stdcall` and address-taken in the harness it gets both (registers still differ). vf22 callers then build the call as the game does (no `add esp`).
  - **/Ob sweep** (per file: current flags, then a `// @flags` line with /Ob1, then /Ob0; files with unmatched lines tested in non-interacting groups, gains confirmed alone): only src/ltcg/pilot1.cpp gains (1 -> 3: OwnerA/OwnerB::Shutdown 00504b00/0067ec90, the pilot's original inlining wall) and loses nothing; it now builds with /Ob1 and needs no noinline. /Ob1 on d3d_pass_gl loses 5, on vid_pass_gl 2 (+5 in d3d_pass_gl), on batch5b everything (it holds the operator delete stand-in, which then is no longer inlined anywhere). /Ob0 loses matches in every file tried. Files with all lines matched cannot gain and were only covered by the all-files run.
  - AckWindow::Receive 007a0a10 matched with `lastBit++` after the two stores: the first loop test then compares memory (`cmp byte ptr [eax+1adh],bl`).
  - cgmSEARCH (vtable 00dc8bbc) is LTCG and uses /arch:SSE; Find passes the float 0 to Compare with `fldz` (how cl pushes a float constant), so `fldz` alone does not mean an x87 module. `operator delete[]` now has a stand-in next to `operator delete` in batch5b.cpp.
  - status.csv size short again: 008ef290 is 380 bytes (not 377).
  - Walls: ScriptPair 0048b780/0048b7e0 (flag OR placed before the vptr store; game keeps a dead vptr store), 007a6030 (a native vector constructor iterator in a nogl file does not stop the /GL copy from being inlined), 007a63c0 FindIndex (game `ret 4`), 007a50f0 (one zero register), 00780670/007806b0 (lea/mov element read), 0077fdc0, 00631dd0, 006e4d30, 008ef290, 00629b90 (see status notes).

- 2026-11-26 batch14 (boilerplate sweep, second round; src/batch14.cpp, src/ltcg/batch14_gl.cpp, src/ltcg/nogl/batch14_stubs.cpp): 15 untouched classes chosen from data/classes.csv (ltcg_suspect 0, then most unstarted own methods under 100 bytes; coverage taken from status.csv because the matched/unstarted columns of classes.csv are stale): snd::PLAYING_ITERATOR_IMPL, sslDATA_TYPE_REFOBJ, cgmQUERY, snd::INFO_ITERATOR_IMPL, d3dOCCLUSION_QUERY, m3dSPL, apLOG_CON_CB, cfg::STORAGE_PC, cgmTANG_SPACE, vidOBJ_SPLIT, vidODQ, vidODQ_VERT, vidODQ_SKIN_INDICES, vidODQ_NORM, vidODQ_VERT_COLOR. 60 new matches (45 plain, 15 LTCG; 1,476 bytes) from 62 functions tried, 2 near; 70 function attempts.
  - **A polymorphic class with an `__int64` member gets its vptr padded to 8** under default packing (members move by 8). vidODQ has an int at +0x04 and the 64-bit flag word at +0x08 behind its vptr, so src/types/vidODQ.h is `#pragma pack(push, 4)`. Stamped (batch1) is slot 0 of the vidODQ_GRASS_* queries and now derives from vidODQ (offsets unchanged; batch1/selftest records re-verified).
  - **An implicit destructor stores no vtable of its own class.** apLOG_CON_CB's deleting destructor (007e6fa0) frees the member at +0x0c and then stores only the base vtable: the class has no user destructor and the block is an OwnedBuffer member. A `~apLOG_CON_CB() { delete[] buffer; }` body added a dead store of the class's own vptr.
  - **`delete[] this` on a polymorphic class** compiles to `if (this) { if (count == 0) free(this-4); else this->vector_deleting_dtor(3); }` (vidOBJ_SPLIT 0079d780; rendOBJ_SPLIT 0079d6b0 has the same body).
  - **operator new stand-in**: src/ltcg/batch14_gl.cpp defines the global operator new under /GL (same rules as the batch5b MemFree stand-in), so clone slots get the game's `mov eax,size / call 007f4eb0` (snd iterators 00787f40, 00787e50). No earlier record referenced operator new; all records still match.
  - A by-value parameter address-taken in an inline helper (`Range::WriteInt(int v) { Write(&v, 4, 4); }`) keeps the value in a register until the call and stores it in a dead argument slot (apLOG_CON_CB::vf05 007e71b0). Writing `Write(&r, ...)` with the local made the local live in memory from the start.
  - A shared `return result;` after `if (hr == 0) {...} else if (hr < 0) {...}` gives the game's `mov ecx,[r] / ... / mov eax,ecx` (d3dOCCLUSION_QUERY::vf04 007c7db0); `return r;` inside the branch loads straight into eax.
  - **Allocator wrappers (non-LTCG modules; settled after batch14 from all 837 callers of 007e45e0/007e4700, data/symbols.csv updated):** 007e45e0 is `operator delete` (`??3@YAXPAX@Z`), 007e45f0 is `operator delete[]` (`??_V@YAXPAX@Z`) and 007e4700 is Saber's C-style free (placeholder name `apFree`, src/ap_alloc.h). All three have the same body (`mov eax,[esp+4] / jmp 007f5290`). Evidence: 145 of 007e45e0's 269 call sites free `this` after the deleting-flag test of a scalar deleting destructor and 83 are `delete obj` after a destructor call; none of 007e4700's 1,449 sites do (855 release refcounted blocks, 413 free member buffers). Every non-LTCG `delete[]` of an array with destructors (`__ehvec_dtor` 00a5db95 on `p`, then free `p-4`: 00902e10, 0095d940, 0098ce60, 0098cf30, 009a4180) frees through 007e45f0. 69 of the 92 callers of the malloc 007e4620 also call 007e4700. The libcmt `free`/`malloc`/`realloc`/`calloc` are linked separately (00a62aa4, 00a62bf6, 00a5f0f4, 00a7fc0d). The only vector deleting destructor found, 0079dd20, is LTCG and frees through 007f5290 directly. Range::Clear 009350e0 and ResUser::ReleaseHandle 009849a0 now call `apFree` (re-recorded).

    | Address | Body | Callers | Role |
    | --- | --- | --- | --- |
    | 007e45a0 | `mov eax,[esp+4] / jmp 007f4eb0` | 2 | another operator new form |
    | 007e45b0 | `mov eax,30d400h / jmp 007f4eb0` | 0 | fixed-size allocation |
    | 007e45c0 | `mov eax,[esp+4] / jmp 007f4eb0` | 110 | `operator new` |
    | 007e45d0 | same (callers compute the size with a `mul / seto / or` overflow guard, push two extra zeros) | 12 | `operator new[]` |
    | 007e45e0 | `mov eax,[esp+4] / jmp 007f5290` | 247 | `operator delete` |
    | 007e45f0 | same | 13 | `operator delete[]` |
    | 007e4600, 007e4610 | same | 0 | further delete forms |
    | 007e4620 | malloc: size 0 becomes 1, `jmp 007f4eb0` | 92 | malloc |
    | 007e4640 | aligned malloc (size, alignment; calls 007e47b0) | 4 | aligned malloc |
    | 007e4660 | calloc (count, size; `jmp 007f5950`) | 11 | calloc |
    | 007e4680 | realloc: null pointer = malloc, size 0 = free (007f5290), else 007f48d0 | 252 | realloc |
    | 007e46c0 | aligned realloc (block header pointer at `p-8`) | 2 | aligned realloc |
    | 007e4700 | `mov eax,[esp+4] / jmp 007f5290` | 590 | free (`apFree`, placeholder) |
    | 007e4710 | null test, `mov eax,[p-8] / jmp 007f5290` | 7 | aligned free |

    00905810 (sslDATA_TYPE_REFOBJ's scalar deleting destructor, frees through 007e45e0) is still unstarted.
  - Names: 0xd19f08 is the string "object" (sslDATA_TYPE_REFOBJ::GetName); 010963ac a `__fastcall` function pointer used by apLOG's "Pick" command; 00ecbdb0 the scratch-buffer provider of the vidODQ queries (slot 16); 00933f60 is a Range method (string write); 007e4af0 / 007e4b00 InterlockedIncrement / InterlockedDecrement wrappers on a refcount at +0.
  - Near: vidODQ_VERT::vf00 007acd20 and vidODQ_NORM::vf00 007ace90 read the mesh flag bit as an int (`movzx / [shr al,1] / and eax,1 / je`); an int accessor on an `unsigned char` bitfield is folded into `test byte ptr`. Not retried (batch cap).
  - Skipped: d3dOCCLUSION_QUERY deleting destructor 007c7cc0 (destructor 007c7cf0 takes this on the stack, known wall; set near), apLOG_CON_CB vf01/vf02 (007ebae0 called with edx/edi) and vidOBJ_SPLIT's vector deleting destructor 0079dd20 (destructor called with this in esi) set to ltcg.
  - Process: the batch cap counted every function compared after a change, including re-runs after header-only fixes that the tools do not count (their segments did not change): 8 failed runs in data/attempts.csv, 70 in the batch ledger.

- 2026-11-26 generator feasibility study (scratch\gen_classify.py, read-only):
  - **Most Saber modules have no RTTI (/GR-).** Of the 1,556 vtable starts that code stores (`mov dword ptr [reg(+d8)],imm32` with an imm32 in .rdata that points at code), 1,386 have no RTTI locator in the dword before them; every one of the 161 vtables of an RTTI class (slot 0 known from data/classes.csv) has one. Their vtables lie back to back after string data with no separator. Classes in those modules have no name or hierarchy in the exe; their identity is the vtable address that constructors and destructors store. This answers the RTTI note's "Not checked yet: /GR-".
  - **ltcg_suspect misses about 1,050 LTCG scalar deleting destructors.** Of the 1,215 unstarted scalar deleting destructors under 100 bytes, about 1,050 free `this` with `mov eax,esi / call 007f5290` (operator delete inlined: an LTCG module), while the ltcg_scan column marks only 2 of them. A caller passing a value in eax is invisible to its callee-side signs.
  - Of the deleting destructors that call a destructor, 344 pass `this` on the stack (the 007c7cc0 wall) and 386 in ecx (303 LTCG, 83 plain).

- 2026-11-26 generator stage 1, first run gen1 (gen\gen.py; src/gen1.cpp, src/ltcg/gen1_gl.cpp, src/ltcg/nogl/gen1_stubs.cpp, src/types/gen/, data/genlog.csv, data/genclasses.csv): template A (thiscall scalar deleting destructors) 20 of 20 matched with the first variant (10 plain through 007e45e0, 10 LTCG through 007f5290); template B had no eligible function (see below). Notes:
  - **A caller outside /GL of the operator new stand-in breaks its eax convention.** With src/gen1.cpp (plain factories calling `new`) listed in nogl.txt, LTCG gave operator new a standard cdecl entry (`push size / call / add esp,4`) and the batch14 clone slots 00787e50 / 00787f40 stopped matching. Nothing outside /GL in the LTCG link may call operator new (or any other stand-in whose register convention a record depends on); the generator no longer links its plain source there.
  - Eligibility (unstarted, < 100 bytes, not an RTTI slot or vtable, referenced from exactly one .rdata slot whose vtable start code stores, no existing symbol): template A 74 (20 plain, 54 LTCG); 252 more are excluded because several deleting destructors call the same destructor (derived classes with implicit destructors; they need a shared base class, not in stage 1), 32 have no .rdata reference. Template B: 217 are slots of RTTI classes and 1 is in an RTTI vtable (left to the normal batches); of the other 23, 19 are called directly (no vtable), 3 sit in two vtables and 1 has no code-stored vtable start, so none has a single `Gen_<vtable>` class.
  - The vtable start is the nearest code-stored start at or before the slot. Three of the 20 classes come out with the deleting destructor at slot 1, 2 or 14 (00919780, 0042f590, 0083a2b0): the true start may be a vtable that code never stores (back-to-back vtables without locators), so those `Gen_` addresses may name a neighbouring vtable. The bytes do not depend on it.

- 2026-11-26 guard false positives (request for the next tools round; the guard was not changed). Both blocked read-only commands as "names a protected file and contains a write/move/delete operation":
  1. `\bdel\b` (and `\brm\b`, `\bcp\b`, `\bmv\b`, `\bcopy\b`, `\bmove\b`, `\bren\b`, `\bln\b`) matches inside hyphenated words, because `-` is a word boundary: a grep naming tools/tslib.py with the label `'scalar-del-dtor'` in the same command. Fix: match these as command words only, i.e. preceded by start of command, whitespace after a shell separator (`;`, `&&`, `||`, `|`, `(`, a newline) or `xargs`/`sudo`/`cmd /c`, and followed by whitespace or end: `(?:^|[;&|(\n]\s*|\bxargs\s+|\bcmd\s+/c\s+)(?:del|rm|cp|mv|copy|move|ren|rename|ln)(?=\s|$)`.
  2. `\bopen\s*\(` matches a read-only Python `open(path)` / `open(path, newline='')` in a snippet, when the same command also names a protected path (here `grep ... tools/match.py; python -c "... open('data/classes.csv', newline='') ..."`). Fix: treat `open(` as a writer only when its mode argument contains `w`, `a`, `x` or `+` (`open\s*\([^)]*,\s*(?:mode\s*=\s*)?['"][^'"]*[wax+]`), and only when the opened path is itself protected; keep `write_text`, `.write(`, `shutil`, `os.replace` as they are.
  Test cases (expected result): `grep -n x tools/tslib.py; echo scalar-del-dtor` allow; `grep -n x tools/match.py; python -c "open('data/classes.csv', newline='')"` allow; `python -c "open('data/verified.csv','w')"` block; `python -c "open('data/verified.csv', mode='a')"` block; `del data\verified.csv` block; `cd tools && del verify.py` block; `git status; rm data/attempts.csv` block; `echo tools/verify.py > x; cat x` allow (no writer); `python tools/verify.py src/x.cpp --record` allow (running a tool).

## Open questions

- What reserves the unused 4-byte stack slot in 004274c0, 004215f0, 007e4f60, 0075e410 and 007a5870 (not a by-value return with a destructor, batch11).
- Which part of the link decides whether our LTCG passes a trailing argument in ebx or on the stack. It changed for 007a0a10, 007ba520 and 00631dd0 when batch8 added vid_pass_gl.cpp (batch12 bisect); earlier experiments (address-taking, nogl or virtual callers, batch5/8/9) changed nothing. Batch13: no near miss in the current link still shows it; 007a63c0 and 007a7c70 turned out to be callee-pop (`ret N`) questions instead.
- What decides cl's store order for `defs[id].name = ...; defs[id].kind = ...` (literal-dependent, batch9).
- The real name of the C-style free wrapper 007e4700 (placeholder `apFree`, src/ap_alloc.h) and its malloc/realloc siblings 007e4620-007e4710; settled that it is neither `operator delete` (007e45e0) nor `operator delete[]` (007e45f0) (batch14 follow-up).
- Which modules were built without /arch:SSE: 0077e890, and the array template module of IntArray::Insert 0046bba0 (matched with `// @flags`, batch11) and Elem48Array::Insert 00939500.

- Whether /O2 (vs /Ox) and /GS are right: no function so far proves them. /Ob is per module: net_gamespy_transport_gl.cpp matches only with /Ob1, vid_pass_gl.cpp and the txmTEXTURE module only with /Ob2 (batch12).
- Share of Saber code built with LTCG (lower bound 38.5%, see the ltcg_scan finding).
- How to reproduce LTCG inlining decisions without the whole program (see the LTCG pilot finding).
- How to link Havok and FMOD for an eventual full build.
- The three unexplained CRT mismatches and the 0xa91000-0xb07000 region.

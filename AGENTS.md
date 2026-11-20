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
- Compile flags: UNKNOWN. Find them with `tools/flagsearch.py` and record the result here.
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

## Files outside the repo (never commit)

`C:\timeshift-work\original\TimeShift.exe`, `C:\timeshift-work\libs\sp1\libcmt.lib` and `libcpmt.lib`, `C:\timeshift-work\ghidra\`, `C:\timeshift-work\build\`.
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

## Workflow per function

1. `python tools/status.py next 20 128` to choose; `python tools/dump.py ADDR SIZE` to see the bytes.
2. Write C++ under `src/`, mirroring the original source path when known.
3. `tools\build.bat src\file.cpp`, then `python tools\matchcheck.py C:\timeshift-work\build\file.obj NAME ADDR --size SIZE`.
4. Iterate on the C++ until `EXACT MATCH`, or give up and record why.
5. Update status, commit.

## Status values

unstarted, identified, attempted, near, matched, library, middleware, patched.

## Findings log

- 2026-11-21: first matches. Flags `/c /O2 /Ob2 /Oy /GS /Gy /EHsc /MT` with cl .762 reproduced 9 small functions exactly (4 trivial ones, SetFlag, SetPtrField, GetVec, CopyInt, CopyFloat). These are too small to prove /GS, /EHsc, /Ob2 or /Gy; confirmed so far: optimised build, frame pointer omitted, ordinary thiscall/stdcall.
- 0059e940 (12 bytes: push esi / mov esi,ecx / call / pop esi / ret 8) does not come out of cl with any plain C++ we tried. The original keeps `this` in esi across the call for no visible reason. Probable cause: LTCG custom calling convention. Treat functions like this (and 0070f470, same shape) as LTCG and skip.
- Functions that use eax as `this` (e.g. `mov eax,[eax+3Ch]`) are likely LTCG too.
- Method: for each function paste Ghidra's decompile, write the C++, mark it with `// @match ADDR SIZE NAME_PART Friendly::Name`, run `python tools\verify.py src\file.cpp --record`.

## Open questions

- Exact compile flags (find with flagsearch).
- Share of Saber code built with LTCG.
- How to link Havok and FMOD for an eventual full build.
- The three unexplained CRT mismatches and the 0xa91000-0xb07000 region.

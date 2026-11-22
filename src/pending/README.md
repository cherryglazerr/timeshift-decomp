# Pending matches (need `/arch:SSE /fp:fast`)

These sources match the original exactly, but only when `/arch:SSE /fp:fast` is added to the
compile flags. `config.ini` is locked, so they cannot be verified or recorded yet, and their
status is `near` with a note. No tool builds this folder automatically.

| File | Functions | Build |
| --- | --- | --- |
| `batch3_sse.cpp` | 00403830 MapRange, 004038b0 MapRangeClamped, 0062acd0 PlaneNormal, 006228a0 Box::EmitCorners | plain (verify.py) |
| `batch3_sse_b.cpp` | 00619070 MapRangeSafe | plain (verify.py) |
| `ltcg_sse/batch3_sse.cpp` | 00630890 QuantTable::QuantTable, 00630b00 QuantTable::Setup, 0064f3d0 NetClient::GetErrorText, 0064f5d0 GetNetErrorText, 00635220 Mat3::Mul, 00572e40 HeadingCtl::SetHeading | /GL + /LTCG; `ltcg_sse/nogl_stubs.cpp` must be compiled **without** /GL |

When the flags are added to `config.ini`:

1. Move `batch3_sse*.cpp` to `src/` and run `python tools\verify.py src\FILE.cpp --record`.
2. Move `ltcg_sse/batch3_sse.cpp` to `src/ltcg/`. The LTCG build compiles everything there
   with /GL, so `nogl_stubs.cpp` needs a way to be built without /GL (or a real non-LTCG
   definition of RotateVec 004041f0) before `ltcgcheck.py --record`.

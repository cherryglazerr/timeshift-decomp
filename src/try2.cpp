// Second experiment: four tiny functions that appear many times in the exe.
// extern "C" keeps the names simple (no C++ name decoration).
// @match 0046bb70 1 _e1 empty_cdecl
// @match 00402f80 3 _e2@4 empty_stdcall_1arg
// @match 00631a10 3 _z1 return_0
// @match 004f8c20 6 _o1 return_1
extern "C" {
void __cdecl   e1()        {}            // original bytes: c3
void __stdcall e2(int a)   {}            // original bytes: c2 04 00
int  __cdecl   z1()        { return 0; } // original bytes: 33 c0 c3
int  __cdecl   o1()        { return 1; } // original bytes: b8 01 00 00 00 c3
}

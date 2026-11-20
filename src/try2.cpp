// Second experiment: four tiny functions that appear many times in the exe.
// extern "C" keeps the names simple (no C++ name decoration).
extern "C" {
void __cdecl   e1()        {}            // original bytes: c3
void __stdcall e2(int a)   {}            // original bytes: c2 04 00
int  __cdecl   z1()        { return 0; } // original bytes: 33 c0 c3
int  __cdecl   o1()        { return 1; } // original bytes: b8 01 00 00 00 c3
}

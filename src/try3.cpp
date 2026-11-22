// Third experiment: five small real functions that exercise the compiler.
// Each "@match" line says: original address, size in bytes, part of the decorated name.

#include "types/F.h"
#include "types/C.h"
#include "types/G.h"

// @match 004133b0 27 SetFlag@F@@ F::SetFlag
// Original: cmp [esp+8],0 / je / mov eax,[esp+4] / or [ecx],eax / ret 8 / mov edx,[esp+4] / not edx / and [ecx],edx / ret 8
void F::SetFlag(unsigned mask, int on) {
    if (on) flags |= mask; else flags &= ~mask;
}

// @match 00449d90 20 SetPtrField@C@@ C::SetPtrField
// Original: mov eax,[ecx+28h] / test eax,eax / je / mov ecx,[esp+4] / mov [eax+90h],ecx / ret 4
void C::SetPtrField(int v) {
    if (p) p->field = v;
}

// @match 004326b0 24 GetVec@G@@ G::GetVec
// Original: copies three 4-byte values from this+8, this+0xC, this+0x10 into the output, ret 4
void G::GetVec(Vec3* out) {
    *out = v;
}

// @match 00403220 15 CopyInt@@ CopyInt
// Original: mov eax,[esp+4] / mov ecx,[eax] / mov edx,[esp+8] / mov [edx],ecx / ret 8
void __stdcall CopyInt(int* a, int* b) { *b = *a; }

// @match 00415a20 15 CopyFloat@@ CopyFloat
// Original: mov eax,[esp+4] / fld [eax] / mov ecx,[esp+8] / fstp [ecx] / ret 8
void __stdcall CopyFloat(float* a, float* b) { *b = *a; }

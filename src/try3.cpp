// Third experiment: five small real functions that exercise the compiler.
// Each "@match" line says: original address, size in bytes, part of the decorated name.

struct Vec3 { float x, y, z; };

// @match 004133b0 27 SetFlag@F@@ F::SetFlag
// Original: cmp [esp+8],0 / je / mov eax,[esp+4] / or [ecx],eax / ret 8 / mov edx,[esp+4] / not edx / and [ecx],edx / ret 8
struct F {
    unsigned flags;
    void SetFlag(unsigned mask, int on);
};
void F::SetFlag(unsigned mask, int on) {
    if (on) flags |= mask; else flags &= ~mask;
}

// @match 00449d90 20 SetPtrField@C@@ C::SetPtrField
// Original: mov eax,[ecx+28h] / test eax,eax / je / mov ecx,[esp+4] / mov [eax+90h],ecx / ret 4
struct B { char pad[0x90]; int field; };
struct C {
    char pad[0x28];
    B* p;
    void SetPtrField(int v);
};
void C::SetPtrField(int v) {
    if (p) p->field = v;
}

// @match 004326b0 24 GetVec@G@@ G::GetVec
// Original: copies three 4-byte values from this+8, this+0xC, this+0x10 into the output, ret 4
struct G {
    int pad[2];
    Vec3 v;
    void GetVec(Vec3* out);
};
void G::GetVec(Vec3* out) {
    *out = v;
}

// @match 00403220 15 CopyInt@@ CopyInt
// Original: mov eax,[esp+4] / mov ecx,[eax] / mov edx,[esp+8] / mov [edx],ecx / ret 8
void __stdcall CopyInt(int* a, int* b) { *b = *a; }

// @match 00415a20 15 CopyFloat@@ CopyFloat
// Original: mov eax,[esp+4] / fld [eax] / mov ecx,[esp+8] / fstp [ecx] / ret 8
void __stdcall CopyFloat(float* a, float* b) { *b = *a; }

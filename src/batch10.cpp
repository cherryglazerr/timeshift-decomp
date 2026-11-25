// batch10: default virtual methods of twelve Saber classes (boilerplate sweep), built
// without LTCG. The destructors and the methods that free memory are in
// src/ltcg/batch10_gl.cpp; slots not reconstructed are in src/ltcg/nogl/batch10_stubs.cpp.
// This file is also linked into the LTCG build without /GL (src/ltcg/nogl.txt).
#include "types/inpINPUT.h"
#include "types/apDEBUG_CLIENT.h"
#include "types/cfg_CFG_MNG.h"
#include "types/cfg_USER.h"
#include "types/PARAM_TYPE.h"
#include "types/SharedRef.h"
#include "types/txmMANAGER.h"
#include "types/cgmWED_TS.h"
#include "types/con_CONSOLE_CALLBACK.h"
#include "placement_new.h"

// ---------------------------------------------------------------------------
// inpINPUT (vtable 00db6df4)

// @match 00785680 3 ?vf03@inpINPUT@@ inpINPUT::vf03
void inpINPUT::vf03(int) {}

// @match 00785690 5 ?vf04@inpINPUT@@ inpINPUT::vf04
int inpINPUT::vf04(int, int) { return 0; }

// @match 007856e0 3 ?vf09@inpINPUT@@ inpINPUT::vf09
float inpINPUT::vf09() { return 0.0f; }

// @match 00785710 4 ?vf13@inpINPUT@@ inpINPUT::vf13
int inpINPUT::vf13() { return -1; }

// ---------------------------------------------------------------------------
// apDEBUG_CLIENT (vtable 00dbc7b0)

// @match 007ec7a0 5 ?vf00@apDEBUG_CLIENT@@ apDEBUG_CLIENT::vf00
int apDEBUG_CLIENT::vf00(int) { return 0; }

// @match 007ec800 5 ?vf06@apDEBUG_CLIENT@@ apDEBUG_CLIENT::vf06
int apDEBUG_CLIENT::vf06(int, int, int, int) { return 0; }

// ---------------------------------------------------------------------------
// cfg::CFG_MNG (vtable 00dbc588)

namespace cfg {

// @match 007e6880 5 ?vf03@CFG_MNG@cfg@@ cfg::CFG_MNG::vf03
int CFG_MNG::vf03(int) { return 0; }

// @match 007e6890 1 ?vf04@CFG_MNG@cfg@@ cfg::CFG_MNG::vf04
void CFG_MNG::vf04() {}

// @match 007e68d0 6 ?vf07@CFG_MNG@cfg@@ cfg::CFG_MNG::vf07
int CFG_MNG::vf07() { return 1; }

// @match 007e68f0 24 ?vf09@CFG_MNG@cfg@@ cfg::CFG_MNG::vf09
RegString CFG_MNG::vf09()
{
    RegString s;
    return s;
}

// ---------------------------------------------------------------------------
// cfg::USER (vtable 00dbc830)

// @match 007ed920 3 ?vf00@USER@cfg@@ cfg::USER::vf00
int USER::vf00() { return 0; }

}

// ---------------------------------------------------------------------------
// PARAM_TYPE<bool> (vtable 00d20974)

// @match 004f8e20 42 ?Get@?$PARAM_TYPE@_N@@ PARAM_TYPE<bool>::Get
template <> int PARAM_TYPE<bool>::Get(const void *v, void *dst, const PARAM_TYPE_ID *dstType, int)
{
    if (dstType->GetTypeId() == PARAM_INT) {
        int *out = (int *)dst;
        *out = *(const bool *)v;
        return 1;
    }
    return 0;
}

// @match 004f8e50 45 ?Set@?$PARAM_TYPE@_N@@ PARAM_TYPE<bool>::Set
template <> int PARAM_TYPE<bool>::Set(const void *src, const PARAM_TYPE_ID *srcType, void *v, int)
{
    if (srcType->GetTypeId() == PARAM_INT) {
        bool *out = (bool *)v;
        *out = *(const int *)src != 0;
        return 1;
    }
    return 0;
}

// @match 004f8e80 15 ?Copy@?$PARAM_TYPE@_N@@ PARAM_TYPE<bool>::Copy
template <> void PARAM_TYPE<bool>::Copy(const void *src, void *dst)
{
    bool *out = (bool *)dst;
    *out = *(const bool *)src;
}

// @match 004f8e90 41 ?Equals@?$PARAM_TYPE@_N@@ PARAM_TYPE<bool>::Equals
template <> int PARAM_TYPE<bool>::Equals(const void *a, const void *b, const PARAM_TYPE_ID *bType)
{
    if (bType->GetTypeId() == PARAM_BOOL)
        return *(const bool *)a == *(const bool *)b;
    return 0;
}

// @match 004f8ec0 7 ?GetPtr@?$PARAM_TYPE@_N@@ PARAM_TYPE<bool>::GetPtr
template <> void *PARAM_TYPE<bool>::GetPtr(void *v) { return v; }

// ---------------------------------------------------------------------------
// PARAM_TYPE<int> (vtable 00d2099c). Slot 0 is 00402f80 and slot 4 00403220 (src/try2.cpp,
// src/try3.cpp, matched as free functions in the first batches).

// @match 004031c0 41 ?Get@?$PARAM_TYPE@H@@ PARAM_TYPE<int>::Get
template <> int PARAM_TYPE<int>::Get(const void *v, void *dst, const PARAM_TYPE_ID *dstType, int)
{
    if (dstType->GetTypeId() == PARAM_INT) {
        int *out = (int *)dst;
        *out = *(const int *)v;
        return 1;
    }
    return 0;
}

// @match 004031f0 41 ?Set@?$PARAM_TYPE@H@@ PARAM_TYPE<int>::Set
template <> int PARAM_TYPE<int>::Set(const void *src, const PARAM_TYPE_ID *srcType, void *v, int)
{
    if (srcType->GetTypeId() == PARAM_INT) {
        int *out = (int *)v;
        *out = *(const int *)src;
        return 1;
    }
    return 0;
}

// @match 00403230 41 ?Equals@?$PARAM_TYPE@H@@ PARAM_TYPE<int>::Equals
template <> int PARAM_TYPE<int>::Equals(const void *a, const void *b, const PARAM_TYPE_ID *bType)
{
    if (bType->GetTypeId() == PARAM_INT)
        return *(const int *)a == *(const int *)b;
    return 0;
}

// @match 00402fa0 6 ?GetTypeId@?$PARAM_TYPE@H@@ PARAM_TYPE<int>::GetTypeId
template <> int PARAM_TYPE<int>::GetTypeId() const { return PARAM_INT; }

// ---------------------------------------------------------------------------
// PARAM_TYPE<unsigned long> (vtable 00d209c4)

// @match 005070c0 41 ?Equals@?$PARAM_TYPE@K@@ PARAM_TYPE<unsigned long>::Equals
template <> int PARAM_TYPE<unsigned long>::Equals(const void *a, const void *b, const PARAM_TYPE_ID *bType)
{
    if (bType->GetTypeId() == PARAM_ULONG)
        return *(const unsigned long *)a == *(const unsigned long *)b;
    return 0;
}

// @match 00506ef0 6 ?GetTypeId@?$PARAM_TYPE@K@@ PARAM_TYPE<unsigned long>::GetTypeId
template <> int PARAM_TYPE<unsigned long>::GetTypeId() const { return PARAM_ULONG; }

// ---------------------------------------------------------------------------
// PARAM_TYPE<float> (vtable 00d209ec). Slot 4 is 00415a20 (src/try3.cpp).

// @match 00415a00 16 ?Get@?$PARAM_TYPE@M@@ PARAM_TYPE<float>::Get
template <> int PARAM_TYPE<float>::Get(const void *, void *, const PARAM_TYPE_ID *dstType, int)
{
    dstType->GetTypeId();                       // no conversions from float
    return 0;
}

// @match 00415a30 50 ?Equals@?$PARAM_TYPE@M@@ PARAM_TYPE<float>::Equals
template <> int PARAM_TYPE<float>::Equals(const void *a, const void *b, const PARAM_TYPE_ID *bType)
{
    if (bType->GetTypeId() == PARAM_FLOAT && *(const float *)a == *(const float *)b)
        return 1;
    return 0;
}

// @match 00415650 6 ?GetTypeId@?$PARAM_TYPE@M@@ PARAM_TYPE<float>::GetTypeId
template <> int PARAM_TYPE<float>::GetTypeId() const { return PARAM_FLOAT; }

// ---------------------------------------------------------------------------
// PARAM_TYPE<dsTSTRING<char>> (vtable 00d20a14); the string is SharedRef here.

// @match 00415690 22 ?Construct@?$PARAM_TYPE@USharedRef@@@@UAEXPAX@Z PARAM_TYPE<dsTSTRING<char>>::Construct
template <> void PARAM_TYPE<SharedRef>::Construct(void *p)
{
    new (p) SharedRef;
}

// @match 00415ab0 51 ?Get@?$PARAM_TYPE@USharedRef@@@@ PARAM_TYPE<dsTSTRING<char>>::Get
template <> int PARAM_TYPE<SharedRef>::Get(const void *v, void *dst, const PARAM_TYPE_ID *dstType, int flags)
{
    int kind = dstType->GetTypeId();
    if (flags == 0 && kind == PARAM_CSTR) {
        const char **out = (const char **)dst;
        *out = ((const SharedRef *)v)->CStr();
        return 1;
    }
    return 0;
}

// @match 00415b80 7 ?GetPtr@?$PARAM_TYPE@USharedRef@@@@ PARAM_TYPE<dsTSTRING<char>>::GetPtr
template <> void *PARAM_TYPE<SharedRef>::GetPtr(void *v) { return v; }

// @match 004156d0 6 ?GetTypeId@?$PARAM_TYPE@USharedRef@@@@ PARAM_TYPE<dsTSTRING<char>>::GetTypeId
template <> int PARAM_TYPE<SharedRef>::GetTypeId() const { return PARAM_STRING; }

// ---------------------------------------------------------------------------
// txmMANAGER (vtable 00db55b8)

// @match 007661d0 21 ?vf01@txmMANAGER@@ txmMANAGER::vf01
void txmMANAGER::vf01(int)
{
    frame++;
    frameTime = 0.0f;
}

// @match 007661f0 162 ?vf02@txmMANAGER@@ txmMANAGER::vf02
int txmMANAGER::vf02()
{
    for (int i = 0; i < numTextures; i++) {
        if (textures[i] != 0) {
            txmTEXTURE *t = textures[i];
            if (t->flags.IsBit16() || t->flags.IsBit20())
                t->vf22();
        }
    }
    for (int i = 0; i < numTextures; i++) {
        if (textures[i] != 0) {
            txmTEXTURE *t = textures[i];
            if (!t->flags.IsBit16() && !t->flags.IsBit20())
                t->vf22();
        }
    }
    return 1;
}

// @match 00762fc0 3 ?vf09@txmMANAGER@@ txmMANAGER::vf09
void txmMANAGER::vf09(int, int, int) {}

// ---------------------------------------------------------------------------
// cgmWED_TS (vtable 00dc8c58)

// @match 008f2980 10 ?vf03@cgmWED_TS@@ cgmWED_TS::vf03
void cgmWED_TS::vf03() { table->vf01(); }

// @match 008f29a0 8 ?vf05@cgmWED_TS@@ cgmWED_TS::vf05
int cgmWED_TS::vf05(int) { return 3; }

// @match 008f29b0 36 ?vf06@cgmWED_TS@@ cgmWED_TS::vf06
int cgmWED_TS::vf06(int a, int b) { return table->entries[table->vf03(a, b)]; }

// @match 00747b00 6 ?GetName@cgmWED_TS@@ cgmWED_TS::GetName
const char *cgmWED_TS::GetName() { return "unnamed"; }

// @match 00747b10 9 ?vf08@cgmWED_TS@@ cgmWED_TS::vf08
float cgmWED_TS::vf08(int) { return 2000000.0f; }

// ---------------------------------------------------------------------------
// con::CONSOLE_CALLBACK (vtable 00dbc688)

namespace con {

// @match 007e9b20 5 ?vf05@CONSOLE_CALLBACK@con@@ con::CONSOLE_CALLBACK::vf05
int CONSOLE_CALLBACK::vf05(int, int, int, int) { return 0; }

// @match 004f9cb0 5 ?vf06@CONSOLE_CALLBACK@con@@ con::CONSOLE_CALLBACK::vf06
int CONSOLE_CALLBACK::vf06(int) { return 0; }

}

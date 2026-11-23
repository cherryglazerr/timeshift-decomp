// txmTEXTURE (vtable 00db5554): the functions that need the LTCG build. They free memory
// through the inlined global operator delete (007f5290 with the pointer in eax, modelled in
// batch5b.cpp) or call helpers with register arguments. The rest of the class is in
// src/txm_texture.cpp (linked here without /GL through src/ltcg/nogl.txt).
#include <string.h>
#include "../types/txmTEXTURE.h"

// Helpers of other modules (stand-in bodies in nogl/txm_stubs.cpp, not compared).
int __fastcall FindTextureFile(const char *dir, const char *path, const char *ext, char *out);  // 00983910
int __fastcall IsBlockFormat(int format);                                         // 009989f0
SharedRef StrFormat(const char *fmt, ...);                                       // 009ca6f0
int __fastcall ReadTextureFile(const char *dir, const char *path, const char *ext, char *out, int z);  // 00992d90
int __fastcall ParseTextureDesc(const char *text, txmDESC *d);                    // 0099c890

// ---------------------------------------------------------------------------
// 00763240 / 00763270: the destructor releases the name; the scalar deleting
// destructor inlines it.

// @match 00763240 42 ??_GtxmTEXTURE@@ txmTEXTURE::`scalar deleting destructor'
// @match 00763270 20 ??1txmTEXTURE@@ txmTEXTURE::~txmTEXTURE
txmTEXTURE::~txmTEXTURE()
{
}

// ---------------------------------------------------------------------------

// Smallest side of mip level `level` (shift count taken as a short).
static inline int MipMinDim(int w, int h, short level)
{
    int a = h >> level;
    int b = w >> level;
    return b < a ? b : a;
}

// @match 007633e0 365 ?Create@txmTEXTURE@@UAEHHHHH@Z txmTEXTURE::Create
int txmTEXTURE::Create(int w, int h, int m, int fmt)
{
    if (flags.IsLoaded()) {
        if (width == w && height == h && mips == m && (fmt == -1 || format == fmt))
            return 1;
        return 0;
    }
    mips = (signed char)m;
    format = (short)fmt;
    if (w > 0 && h > 0)
        vf17(&w, &h);
    width = (short)w;
    height = (short)h;
    if (IsBlockFormat(fmt)) {
        // block-compressed: drop mip levels smaller than 4 pixels
        int level = mips - 1;
        int side = MipMinDim(width, height, level);
        while (side < 4 && level > 0) {
            level--;
            side = MipMinDim(width, height, level);
        }
        mips = (signed char)(level + 1);
    }
    if (!vf18(StrFormat("%s", name.CStr())))
        return 0;
    flags.Set(TXM_LOADED);
    return 1;
}

// @match 00763300 219 ?vf06@txmTEXTURE@@ txmTEXTURE::vf06
// The pointer arguments are shadow-copied at entry (/GS), so dir/ext/out are pointers.
int txmTEXTURE::vf06(const char *dir, const char *ext, char *out)
{
    char file[64];
    char found[512];
    if (flags.FromFile()) {
        strcpy(file, name.CStr());
        strcat(file, "_posx");
        if (!FindTextureFile(dir, file, ext, found))
            return 0;
    } else if (!FindTextureFile(dir, name.CStr(), ext, found)) {
        return 0;
    }
    if (out != 0)
        strcpy(out, found);
    return 1;
}

// @match 00764540 202 ?vf09@txmTEXTURE@@ txmTEXTURE::vf09
int txmTEXTURE::vf09(const char *dir, const char *ext)
{
    txmDESC d;
    char text[264];
    if (!vf20(&d))
        return 0;
    ReadTextureFile(dir, name.CStr(), ext, text, 0);
    return ParseTextureDesc(text, &d) != 0;
}

// ---------------------------------------------------------------------------
// Stand-ins for the slots not reconstructed (not compared): 00763660, 00763810.
// The LTCG link needs the whole vtable.

int txmTEXTURE::vf07(int) { return 0; }
int txmTEXTURE::vf08(int, int) { return 0; }

// ---------------------------------------------------------------------------
// Harness.

txmTEXTURE *volatile g_txmTex;

void LTCG_ROOTS_txm_texture_gl()
{
    delete g_txmTex;                            // virtual: the scalar deleting destructor
    g_txmTex->txmTEXTURE::~txmTEXTURE();        // the destructor itself (as derived classes call it)
}

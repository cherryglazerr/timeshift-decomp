// txmTEXTURE (vtable 00db5554): the virtual methods built without LTCG.
// The constructor, destructors and the methods that call LTCG-convention helpers or
// free memory through the inlined operator delete are in src/ltcg/txm_texture_gl.cpp.
// This file is also linked into the LTCG build without /GL (src/ltcg/nogl.txt), so
// that the LTCG link has the whole vtable.
#include "types/txmTEXTURE.h"

// ---------------------------------------------------------------------------
// Default bodies (empty in this class, overridden by txmTEXTURE_SW / txmD3D_TEX).

// @match 00762da0 8 ?vf01@txmTEXTURE@@ txmTEXTURE::vf01
int txmTEXTURE::vf01(int, int, int, int) { return 1; }

// @match 00762db0 8 ?vf02@txmTEXTURE@@ txmTEXTURE::vf02
int txmTEXTURE::vf02(int, int, int, int) { return 1; }

// @match 00762dc0 5 ?vf03@txmTEXTURE@@ txmTEXTURE::vf03
int txmTEXTURE::vf03(int, int, int) { return 0; }

// @match 00762dd0 3 ?vf04@txmTEXTURE@@ txmTEXTURE::vf04
void txmTEXTURE::vf04(int) {}

// @match 00762e00 5 ?vf14@txmTEXTURE@@ txmTEXTURE::vf14
int txmTEXTURE::vf14(int, int) { return 0; }

// @match 00762e10 5 ?vf15@txmTEXTURE@@ txmTEXTURE::vf15
int txmTEXTURE::vf15(int) { return 0; }

// @match 00762e20 3 ?vf16@txmTEXTURE@@ txmTEXTURE::vf16
int txmTEXTURE::vf16() { return 0; }

// @match 00762e30 5 ?vf17@txmTEXTURE@@ txmTEXTURE::vf17
int txmTEXTURE::vf17(int *, int *) { return 0; }

// @match 00762e40 8 ?vf18@txmTEXTURE@@ txmTEXTURE::vf18
int txmTEXTURE::vf18(const SharedRef &) { return 1; }

// @match 00762e50 8 ?vf19@txmTEXTURE@@ txmTEXTURE::vf19
int txmTEXTURE::vf19(txmIMAGE *) { return 1; }

// @match 00762e60 5 ?vf20@txmTEXTURE@@ txmTEXTURE::vf20
int txmTEXTURE::vf20(txmDESC *) { return 0; }

// @match 00762e70 1 ?vf21@txmTEXTURE@@ txmTEXTURE::vf21
void txmTEXTURE::vf21() {}

// @match 00762e80 6 ?vf22@txmTEXTURE@@ txmTEXTURE::vf22
int txmTEXTURE::vf22() { return 1; }

// @match 00762e90 1 ?vf23@txmTEXTURE@@ txmTEXTURE::vf23
void txmTEXTURE::vf23() {}

// ---------------------------------------------------------------------------

// @match 00763640 21 ?vf13@txmTEXTURE@@ txmTEXTURE::vf13
int txmTEXTURE::vf13(txmDESC *d)
{
    return vf20(d) != 0;
}

// @match 007638a0 48 ?Unload@txmTEXTURE@@ txmTEXTURE::Unload
void txmTEXTURE::Unload()
{
    if (flags.IsLoaded()) {
        vf21();
        if (image != 0) {
            image->Release();
            image = 0;
        }
        flags.Clear(TXM_BIT25 | TXM_LOADED);
    }
}

// @match 007638d0 96 ?vf11@txmTEXTURE@@ txmTEXTURE::vf11
int txmTEXTURE::vf11(int a)
{
    if (!flags.IsLoaded())
        return 0;
    for (int i = 0; i < width; i++)
        for (int j = 0; j < height; j++)
            vf02(i, j, a, -1);
    return 1;
}

// @match 00763550 236 ?SetImage@txmTEXTURE@@ txmTEXTURE::SetImage
int txmTEXTURE::SetImage(txmIMAGE *img, int force)
{
    img->Prepare();
    if (!flags.IsLoaded() && !force && !Create(img->width, img->height, img->mips, img->format))
        return 0;
    if (force) {
        image->Release();
        image = img->Clone();
        flags.Set(TXM_IMAGE_SET);
        flags.Clear(TXM_BIT25 | TXM_BIT29);
        return 1;
    }
    if (!flags.IsLoaded() && !Create(img->width, img->height, img->mips, img->format))
        return 0;
    if (!vf19(img))
        return 0;
    flags.Clear(TXM_IMAGE_SET);
    image->Release();
    image = 0;
    if (flags.KeepsImage())
        image = img->Clone();
    flags.Set(TXM_BIT25);
    flags.Clear(TXM_BIT30);
    return 1;
}

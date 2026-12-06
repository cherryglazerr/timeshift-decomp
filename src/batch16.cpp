// Batch 16: medium functions (150-400 bytes) in plain modules, each started from
// tools\brief.py.
#include "types/L.h"
#include "types/P.h"
#include "types/Q.h"
#include "ap_alloc.h"
#include "types/LookupUser.h"
#include "types/LookupInfo.h"
#include "types/LookupSlot.h"
#include "types/sslLEX.h"
#include "types/gen/Gen_00d1e5d8.h"
#include "types/txmD3D_TEX.h"
#include "types/vidDRIVER.h"
#include "types/vidRENDERER.h"
#include "types/vidTEXTURE_MGR.h"
#include "types/FrameSink.h"
#include "types/d3dDRIVER.h"
#include "types/sslCT_FUNC.h"
#include "types/gen/Gen_0095e780.h"
#include "types/m3dBOX.h"
#include "types/BoundsOwner.h"
#include "gen_fn.h"

extern vidRENDERER *g_vidRenderer;              // 010363ec
extern vidTEXTURE_MGR *g_vidTextures;           // 01033a7c
extern FrameSink *g_frameSink;                  // 01096180
extern Vec3 g_baseDir;                          // 01095f64
void vid_00795550();                            // 00795550 (name unknown; no arguments)
void vid_0069d6d0();                            // 0069d6d0 (name unknown; resets a state block to 0xff)
#include "win32_api.h"

enum { D3DFMT_A8R8G8B8 = 21 };
#define D3DX_DEFAULT 0xffffffff
#define D3DCOLOR_XRGB(r, g, b) ((unsigned long)((0xffu << 24) | (((r) & 0xff) << 16) | (((g) & 0xff) << 8) | ((b) & 0xff)))
#include <string.h>

extern const char *const g_sslKeywords[];      // 00d1a840 (by token type, 3-26 used)

float __stdcall MapRange(float y0, float y1, float x0, float x1, float x);   // 00403830

// This module's own epsilon (a named const like g_one, not the shared __real@358637bd).
static const float g_mapEps = 1e-6f;           // 00d1f478
static const float g_minWeight = 0.01f;        // 00d1e4a8 (same kind of module constant)

// MapRange inlined with this module's constants (00403830 is the out-of-line copy).
inline float MapRangeLocal(float y0, float y1, float x0, float x1, float x)
{
    if (x1 < x0) {
        float t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    float d = x1 - x0;
    if (d < g_mapEps)
        return y0;
    return ((y1 - y0) * (x - x0)) / d + y0;
}

// ---------------------------------------------------------------------------
// 00984f40: free the data the object owns (rows[3] of its table unless bit 1 says it is not
// owned), reset it, then do the same for every child in the circular child list that has
// data of its own.

// (near, parked: cl hoists the loop-invariant `first` test out of the child loop; the game tests
// it at the loop top every iteration, +7 bytes)
// 00984f40 153 ?ReleaseData@L@@ L::ReleaseData
void L::ReleaseData()
{
    if (!p)
        return;
    if (!IsBit1())
        apFree(p->q->rows[3]);
    Touch();
    p->q->rows[3] = 0;
    unk_14 = 0;
    flags.Clear(2);
    L *first = children;
    L *c = first;
    int started = 0;
    while (first && (!started || c != first)) {
        if (c->IsBit28() && c->IsBit1())
            c->ReleaseData();
        c = c->next;
        started = 1;
    }
    p->Reset();
}

// ---------------------------------------------------------------------------
// 0096ff40: fade level of the looked-up entry: ramps up over fadeIn from the start, down over
// the last fadeIn before its length (unless bit 5), 1 in between, 0 when inactive.

// (near, parked: identical for 17 instructions, then fadeIn in xmm2 and zero in xmm1 where the game
// has them the other way round, and t stored before len: the xmm naming wall)
// 0096ff40 274 ?GetFade@LookupUser@@ LookupUser::GetFade
float LookupUser::GetFade()
{
    if (!IsActive())
        return 0.0f;
    LookupInfo *info = table->Find(key);
    float len;
    float t = time;
    float in = fadeIn;
    len = info->length;
    if (t < in)
        return MapRangeLocal(0.0f, g_one, 0.0f, in, t);
    float start = len - in;
    if (t > start && !IsBit5())
        return MapRange(1.0f, 0.0f, start, len, t);
    return g_one;
}

// ---------------------------------------------------------------------------
// sslLEX slot 2: classify the token: "true"/"false" give a boolean literal, a keyword gives its
// type.

// @match 00905e40 169 ?vf02@sslLEX@@ sslLEX::vf02
void sslLEX::vf02()
{
    if (strcmp(token->text, "true") == 0 || strcmp(token->text, "false") == 0) {
        type = 0x21;
        int b = strcmp(token->text, "true") == 0;
        ival = b;
        fval = (float)b;
        return;
    }
    for (int i = 3; i <= 0x1a; i++) {
        if (strcmp(token->text, g_sslKeywords[i]) == 0) {
            type = i;
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 2: set the mode (0 refreshes and sets the state bits, others clear them),
// then give every node whose item is not of kind 6 the value (mode == 2).

// @match 009250c0 173 ?vf02@Gen_00d1e5d8@@ Gen_00d1e5d8::vf02
void Gen_00d1e5d8::vf02(int m)
{
    if (m == 0) {
        Refresh();
        stateRef->state->bits |= 0x4002000;
        vf30(1);
    } else {
        stateRef->state->bits &= ~0x80000;
        stateRef->state->bits &= ~0x4002000;
    }
    mode = m;
    int isTwo = m == 2;
    for (int i = 0; i < nodes->info->count; i++) {
        int k = nodes->index[i];
        NodeItem *it = k < 0 ? 0 : nodes->items[k];
        values->values[i] = it->kind != 6 ? isTwo : 0;
    }
}

// ---------------------------------------------------------------------------
// txmD3D_TEX slot 14: fill a level with one colour (bytes 1-3 of color are r, g, b) by loading
// a single pixel stretched over the surface.

// @match 007c6de0 174 ?vf14@txmD3D_TEX@@ txmD3D_TEX::vf14
int txmD3D_TEX::vf14(int level, int color)
{
    if (!tex)
        return 0;
    if (flags.FromFile())
        return 0;
    IDirect3DSurface9 *surf;
    if (tex->GetSurfaceLevel(level, &surf) < 0)
        return 0;
    const unsigned char *c = (const unsigned char *)color;
    unsigned long pixel = D3DCOLOR_XRGB(c[1], c[2], c[3]);
    RECT rc;
    SetRect(&rc, 0, 0, 1, 1);
    long hr = D3DXLoadSurfaceFromMemory(surf, 0, 0, &pixel, D3DFMT_A8R8G8B8, 4, 0, &rc, D3DX_DEFAULT, 0);
    if (surf)
        surf->Release();
    return hr >= 0;
}

// ---------------------------------------------------------------------------
// vidDRIVER slot 22: end a frame: reset the render state, unbind the 16 texture stages, notify,
// restore the full viewport of the current target, clear the scene-begun bit.

// @match 00770210 178 ?vf22@vidDRIVER@@ vidDRIVER::vf22
void vidDRIVER::vf22()
{
    vid_00795550();
    vf47(0);
    vf48(0, 0);
    vf63(0, 0);
    vid_0069d6d0();
    for (int i = 0; i < 16; i++)
        g_vidRenderer->vf62(i, 0);
    g_frameSink->vf11();
    if (g_vidTextures)
        g_vidTextures->vf05();
    vf35(0, 0, curEntry->width, curEntry->height, 0.0f, 1.0f);
    flags.Clear(0x4000000);
}

// ---------------------------------------------------------------------------
// d3dDRIVER slot 2: create the depth textures on demand (a low-res one at half size, then the
// full-size one), bind the full one and keep the device's depth-stencil surface.

// @match 0079ce70 331 ?vf02@d3dDRIVER@@ d3dDRIVER::vf02
void d3dDRIVER::vf02()
{
    unsigned int texFlags;
    int format;
    if (!flags.Bit30())
        return;
    if (!depthTexLow) {
        if (g_vidRenderer->caps & 0x200) {
            texFlags = 0x13003;
            format = 0;
        } else {
            texFlags = 0x23003;
            format = 0x2d;
        }
        depthTexLow = g_vidTextures->Find("__DRV_REND_D24S_LOWRES__", texFlags, 1);
        if (depthTexLow && !depthTexLow->Create(curEntry->width / 2, curEntry->height / 2, 1, format)) {
            vidTEXTURE_MGR::Release(depthTexLow);
            depthTexLow = 0;
        }
    }
    if (!depthTex) {
        depthTex = g_vidTextures->Find("__DRV_REND_D24S__", 0x23003, 1);
        if (depthTex && !depthTex->Create(curEntry->width, curEntry->height, 1, 0x2d)) {
            vidTEXTURE_MGR::Release(depthTex);
            depthTex = 0;
        }
    }
    if (!depthTex)
        return;
    g_vidRenderer->vf34(0, depthTex, vidBIND_MODE(3));
    device->GetDepthStencilSurface(&depthSurface);
}

// ---------------------------------------------------------------------------
// sslCT_FUNC slot 3: the name as a string ("any" when there is no name source).

// (near, parked: the game inlines apSTRING's string constructor at both returns; cl .762 never
// inlines it here, plain or in the LTCG link, nor its pieces when split into small inline helpers,
// nor SharedRef's identical constructor. With __forceinline (not used) the body comes out right
// apart from the order of the empty / non-empty blocks.)
// 00910c70 253 ?vf03@sslCT_FUNC@@ sslCT_FUNC::vf03
apSTRING sslCT_FUNC::vf03()
{
    if (!nameSource)
        return apSTRING("any");
    return apSTRING(nameSource->GetName());
}

// ---------------------------------------------------------------------------
// Gen_0095e780 slot 27: evaluate kind 0 into out, then blend in every further kind whose weight
// is above 0.01, each by its share of the weight so far.

// @match 0096ea60 284 ?vf27@Gen_0095e780@@ Gen_0095e780::vf27
int Gen_0095e780::vf27(int arg, BlendPose *out)
{
    out->unk_2c = 0;
    if (vf18() <= 0)
        return 0;
    LookupOut a;
    vf19(0, &a);
    float total = a.weight;
    BlendPose tmp;
    vf23(arg, &a, out);
    for (int i = 1; i < vf18(); i++) {
        vf19(i, &a);
        if (a.weight > g_minWeight) {
            vf23(arg, &a, &tmp);
            float w = a.weight;
            total = w + total;
            out->Blend(&tmp, w / total);
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// m3dBOX slot 13: hand the two points and the box's eight corners (bottom face, then top) to
// 006322e0.

// @match 006227d0 200 ?vf13@m3dBOX@@ m3dBOX::vf13
int m3dBOX::vf13(const Vec3 *a, const Vec3 *b)
{
    Vec3 c[8];
    c[0].x = min.x;
    c[0].y = min.y;
    c[0].z = min.z;
    c[1].x = max.x;
    c[1].y = min.y;
    c[1].z = min.z;
    c[2].x = max.x;
    c[2].y = max.y;
    c[2].z = min.z;
    c[3].x = min.x;
    c[3].y = max.y;
    c[3].z = min.z;
    c[4].x = min.x;
    c[4].y = min.y;
    c[4].z = max.z;
    c[5].x = max.x;
    c[5].y = min.y;
    c[5].z = max.z;
    c[6].x = max.x;
    c[6].y = max.y;
    c[6].z = max.z;
    c[7].x = min.x;
    c[7].y = max.y;
    c[7].z = max.z;
    return Gen_fn_006322e0(b, a, c);
}

// ---------------------------------------------------------------------------
// 00984ac0: constructor of an unknown class (BoundsOwner) holding an m3dBOX at +0x4c.

// (near, parked: identical except where cl schedules `push esi` (the loop counter): right after the
// vptr store in ours, two stores before the loop in the game; declaring the index first changed nothing)
// 00984ac0 184 ??0BoundsOwner@@ BoundsOwner::BoundsOwner
BoundsOwner::BoundsOwner()
{
    unk_6c = 0;
    unk_00[0] = 0;
    unk_00[1] = 0;
    unk_00[2] = 0;
    unk_00[3] = 0;
    unk_00[4] = 0;
    unk_00[5] = 0;
    unk_00[6] = 0;
    unk_78 = 0;
    unk_7c = 0;
    unk_80 = 0;
    unk_1c[0] = 0;
    unk_1c[1] = 0;
    unk_1c[2] = 0;
    unk_1c[3] = 0;
    for (int i = 0; i < 3; i++) {
        unk_82[i] = 0;
        unk_88[i] = 1;
    }
    unk_2c[0] = 0;
    unk_2c[1] = 0;
    unk_2c[2] = 0;
    unk_2c[3] = 0;
    unk_2c[4] = 0;
    unk_2c[5] = 0;
    unk_2c[6] = 0;
    unk_2c[7] = 0;
    bounds.min = g_baseDir;
    bounds.max = g_baseDir;
    unk_8e = 1;
}

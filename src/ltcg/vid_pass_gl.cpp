// vidPASS (vtable 00db84b4) and d3dPASS_BASE (vtable 00db8584): the render pass base
// class and the "base" pass. Built with LTCG: the module is /GL (the deleting
// destructors free through 007f5290 with the pointer in eax; the vidDEFINE_SET
// constructor takes this in esi, its assignment this in eax; the vidPASS constructor
// takes this in edi; d3dPASS_BASE's define registration takes the set in eax).
#include <xmmintrin.h>
#include "../types/d3dPASS_BASE.h"
#include "../types/vidDEFINE_ID.h"
#include "../types/vidRENDERER.h"
#include "../types/vidTEXTURE_MGR.h"
#include "../types/ColorF.h"

extern vidRENDERER *g_vidRenderer;              // 010363ec
extern vidTEXTURE_MGR *g_vidTextures;           // 01033a7c
extern const Mat4 g_mat4Identity;              // 00ec8188

// vidDEFINE::vidDEFINE (007a5ec0, not in data/status.csv) is defined in another source
// (nogl/vid_pass_stubs.cpp): the game builds vidDEFINE_SET::defs through the vector
// constructor iterator, so the element constructor is not visible here.

// ---------------------------------------------------------------------------
// vidPASS: default bodies.

// @match 007a5f00 6 ?vf04@vidPASS@@ vidPASS::vf04
int vidPASS::vf04() { return 23; }

// @match 007a5f10 7 ?Reinit@vidPASS@@ vidPASS::Reinit
void vidPASS::Reinit() { Init(); }

// @match 007a5f20 1 ?vf07@vidPASS@@ vidPASS::vf07
void vidPASS::vf07() {}

// @match 007a5f30 3 ?vf08@vidPASS@@ vidPASS::vf08
int vidPASS::vf08() { return 0; }

// @match 007a5f40 8 ?vf10@vidPASS@@ vidPASS::vf10
int vidPASS::vf10(int, int, int) { return 1; }

// @match 007a5f50 5 ?vf11@vidPASS@@ vidPASS::vf11
int vidPASS::vf11(int, int) { return 0; }

// @match 007a5f60 3 ?vf14@vidPASS@@ vidPASS::vf14
void vidPASS::vf14(int, int, int, int) {}

// @match 007a5f70 6 ?vf15@vidPASS@@ vidPASS::vf15
int vidPASS::vf15() { return 1; }

// @match 007a5f80 3 ?vf17@vidPASS@@ vidPASS::vf17
void vidPASS::vf17(int, int, int, int, int) {}

// @match 007a5f90 3 ?vf20@vidPASS@@ vidPASS::vf20
void vidPASS::vf20(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) {}

// @match 007a5fa0 5 ?vf21@vidPASS@@ vidPASS::vf21
int vidPASS::vf21(vidDEFINE_PROCESSOR *, vidDEFINE_MASK, int, int) { return 0; }

// @match 007a5fb0 5 ?vf22@vidPASS@@ vidPASS::vf22
int vidPASS::vf22(vidDEFINE_PROCESSOR *, int) { return 0; }

// @match 007a5fc0 63 ?GetKeys@vidPASS@@ vidPASS::GetKeys
void vidPASS::GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int)
{
    keys->Add(GetKey(mask));
}

// @match 007a6000 7 ?GetKey@vidPASS@@ vidPASS::GetKey
unsigned __int64 vidPASS::GetKey(vidDEFINE_MASK) { return 0; }

// ---------------------------------------------------------------------------
// vidPASS: construction and the common defines.

// @match 007a6030 95 ??0vidDEFINE_SET@@ vidDEFINE_SET::vidDEFINE_SET
vidDEFINE_SET::vidDEFINE_SET()
{
    vsMask.w[0] = 0;
    vsMask.w[1] = 0;
    vsMask.w[2] = 0;
    vsMask.w[3] = 0;
    vsMask.w[4] = 0;
    vsMask.w[5] = 0;
    psMask.w[0] = 0;
    psMask.w[1] = 0;
    psMask.w[2] = 0;
    psMask.w[3] = 0;
    psMask.w[4] = 0;
    psMask.w[5] = 0;
}

// @match 007a7390 179 ??4vidDEFINE_SET@@ vidDEFINE_SET::operator=
// (generated: member-wise, vidDEFINE has its own operator=)

vidPASS::vidPASS()
{
}

// @match 007a6010 29 ??_GvidPASS@@ vidPASS::`scalar deleting destructor'
vidPASS::~vidPASS()
{
}

// @match 007a6de0 1442 ?Init@vidPASS@@ vidPASS::Init
void vidPASS::Init()
{
    defines = vidDEFINE_SET();
    defines.Add(VIDDEF_SDR_COMMON_VP_SCREEN_SPACE, "SDR_COMMON_VP_SCREEN_SPACE", VIDDEF_VS);
    defines.Add(VIDDEF_SDR_COMMON_VP_USE_SKIN, "SDR_COMMON_VP_USE_SKIN", VIDDEF_VS);
    defines.Add(VIDDEF_SDR_COMMON_VP_USE_SKIN_COMPOUND, "SDR_COMMON_VP_USE_SKIN_COMPOUND", VIDDEF_VS);
    defines.Add(VIDDEF_SDR_COMMON_VERT_WCS, "SDR_COMMON_VERT_WCS", VIDDEF_VS);
    defines.Add(VIDDEF_SDR_COMMON_PP_ALPHA_KILL, "SDR_COMMON_PP_ALPHA_KILL", VIDDEF_VS_PS);
    defines.Add(VIDDEF_SDR_COMMON_PP_ALPHA_BLEND, "SDR_COMMON_PP_ALPHA_BLEND", VIDDEF_PS);
    defines.Add(VIDDEF_SDR_COMMON_PP_LIGHTING_PASS, "SDR_COMMON_PP_LIGHTING_PASS", VIDDEF_PS);
    defines.Add(VIDDEF_SDR_COMMON_PP_ALPHA_TO_COVERAGE, "SDR_COMMON_PP_ALPHA_TO_COVERAGE", VIDDEF_PS);
    defines.Add(VIDDEF_SHADOWMAPPED, "SHADOWMAPPED", VIDDEF_PS);
    defines.Add(VIDDEF_SHADOWMAPPED_SMOOTH, "SHADOWMAPPED_SMOOTH", VIDDEF_PS);
    defines.Add(VIDDEF_SHADOWMAPPED_PARALLEL, "SHADOWMAPPED_PARALLEL", VIDDEF_PS);
    defines.Add(VIDDEF_SHADOWMAPPED_SPOT, "SHADOWMAPPED_SPOT", VIDDEF_PS);
    defines.Add(VIDDEF_SHADOWMAPPED_POINT, "SHADOWMAPPED_POINT", VIDDEF_PS);
    defines.Add(VIDDEF_SHADOWMAPPED_POINT_SPLIT, "SHADOWMAPPED_POINT_SPLIT", VIDDEF_PS);
    defines.Add(VIDDEF_AP_PC, "_AP_PC", VIDDEF_VS_PS);
    defines.Add(VIDDEF_AP_PS3, "_AP_PS3", VIDDEF_VS_PS);
    defines.Add(VIDDEF_AP_XENON, "_AP_XENON", VIDDEF_VS_PS);
    defines.Add(VIDDEF_SHADERMODEL_3_0, "_SHADERMODEL_3_0", VIDDEF_VS_PS);
    defines.Add(VIDDEF_DXN_COMPRESSION, "_DXN_COMPRESSION", VIDDEF_PS);
    defines.Add(VIDDEF_NV_HW, "_NV_HW", VIDDEF_VS_PS);
    defines.Add(VIDDEF_ATI_HW, "_ATI_HW", VIDDEF_VS_PS);
    defines.Add(VIDDEF_Z_SAMPLING, "_Z_SAMPLING", VIDDEF_PS);
    defines.Add(VIDDEF_Z_SAMPLING_DOT, "_Z_SAMPLING_DOT", VIDDEF_PS);
    defines.Add(VIDDEF_WEIGHT1, "_WEIGHT1", VIDDEF_VS);
    defines.Add(VIDDEF_WEIGHT2, "_WEIGHT2", VIDDEF_VS);
    defines.Add(VIDDEF_WEIGHT3, "_WEIGHT3", VIDDEF_VS);
    defines.Add(VIDDEF_WEIGHT4, "_WEIGHT4", VIDDEF_VS);
    defines.Add(VIDDEF_INDEX, "_INDEX", VIDDEF_VS);
    defines.Add(VIDDEF_NORM, "_NORM", VIDDEF_VS);
    defines.Add(VIDDEF_COL0, "_COL0", VIDDEF_VS);
    defines.Add(VIDDEF_COL1, "_COL1", VIDDEF_VS);
    defines.Add(VIDDEF_COL2, "_COL2", VIDDEF_VS);
    defines.Add(VIDDEF_TANG0, "_TANG0", VIDDEF_VS);
    defines.Add(VIDDEF_TANG1, "_TANG1", VIDDEF_VS);
    defines.Add(VIDDEF_TANG2, "_TANG2", VIDDEF_VS);
    defines.Add(VIDDEF_TANG3, "_TANG3", VIDDEF_VS);
    defines.Add(VIDDEF_TEX0, "_TEX0", VIDDEF_VS);
    defines.Add(VIDDEF_TEX1, "_TEX1", VIDDEF_VS);
    defines.Add(VIDDEF_TEX2, "_TEX2", VIDDEF_VS);
    defines.Add(VIDDEF_TEX3, "_TEX3", VIDDEF_VS);
    defines.Add(VIDDEF_TEX4, "_TEX4", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_VERT, "_COMPRESSED_VERT", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_NORM, "_COMPRESSED_NORM", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TANG_0, "_COMPRESSED_TANG_0", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TANG_1, "_COMPRESSED_TANG_1", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TANG_2, "_COMPRESSED_TANG_2", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TANG_3, "_COMPRESSED_TANG_3", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_WEIGHT, "_COMPRESSED_WEIGHT", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TEX_0, "_COMPRESSED_TEX_0", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TEX_1, "_COMPRESSED_TEX_1", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TEX_2, "_COMPRESSED_TEX_2", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TEX_3, "_COMPRESSED_TEX_3", VIDDEF_VS);
    defines.Add(VIDDEF_COMPRESSED_TEX_4, "_COMPRESSED_TEX_4", VIDDEF_VS);
}

// @match 007a7460 49 ?vf01@vidPASS@@ vidPASS::vf01
int vidPASS::vf01(vidRENDER_ITEM *item)
{
    return item->geom->layout->streams->At(0).name[0] == 0;
}

// @match 007a8170 159 ?vf16@vidPASS@@ vidPASS::vf16
// 0061cce0 is in another /GL module: vf16 keeps the matrix in edx across the call, so
// LTCG knows which registers it uses. The game keeps it out of line (many callers).
__declspec(noinline) void Mat4::SetTranspose(const Mat4 &src)  // HINT: game keeps the transpose out of line
{
    __m128 r0 = _mm_loadu_ps(src.m[0]);
    __m128 r1 = _mm_loadu_ps(src.m[1]);
    __m128 r2 = _mm_loadu_ps(src.m[2]);
    __m128 r3 = _mm_loadu_ps(src.m[3]);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    _mm_storeu_ps(m[0], r0);
    _mm_storeu_ps(m[1], r1);
    _mm_storeu_ps(m[2], r2);
    _mm_storeu_ps(m[3], r3);
}

static inline float ByteToUnit(unsigned char b)
{
    return b * (1.0f / 255.0f);
}

void vidPASS::vf16(vidRENDER_ITEM *item, int, int, int count)
{
    Mat4 *m = static_cast<Mat4 *>(g_vidRenderer->Alloc(count * 4 + 41, 4));
    if (item->flags & 1)
        *m = g_mat4Identity;
    else
        m->SetTranspose(item->matrix ? *item->matrix : item->localMatrix);
    m->m[3][0] = m->m[3][1] = m->m[3][2] = 0.0f;
    m->m[3][3] = ByteToUnit(item->geom ? item->geom->alpha : 255);
    g_vidRenderer->vf46();
}

// ---------------------------------------------------------------------------
// vidPASS: the pass table.

vidPASS *vidPASS::passes[15];

// @match 007a6d30 39 ?DestroyAll@vidPASS@@ vidPASS::DestroyAll
void vidPASS::DestroyAll()
{
    for (int i = 0; i < 15; i++) {
        delete passes[i];
        passes[i] = 0;
    }
}

// @match 007a6da0 58 ?Find@vidPASS@@ vidPASS::Find
vidPASS *vidPASS::Find(vidRENDER_ITEM *item)
{
    vidPASS *found = 0;
    for (int i = 0; i < 15; i++) {
        if (passes[i]->vf01(item)) {
            found = passes[i];
            break;
        }
    }
    return found;
}

// @match 007a63c0 66 ?FindIndex@vidPASS@@ vidPASS::FindIndex
int vidPASS::FindIndex(char type, const char *name)
{
    if (type == 0)
        return -1;
    for (int i = 0; i < 15; i++)
        if (passes[i] != 0 && passes[i]->vf09(type, name))
            return i;
    return -1;
}

// @match 007a7c70 205 ?CountPermutations@vidPASS@@ vidPASS::CountPermutations
int __stdcall vidPASS::CountPermutations(vidDEFINE_PROCESSOR *c, vidDEFINE_MASK mask, int a, int b,
                               const int *ids, int n)
{
    int count = 1 << n;
    int total = 0;
    for (int i = 0; i < count; i++) {
        vidDEFINE_MASK m = mask;
        for (int j = 0; j < n; j++)
            if (i & (1 << j))
                m.Set(ids[j]);
        total += c->Visit(m, a, b);
    }
    return total;
}

// ---------------------------------------------------------------------------
// d3dPASS_BASE.

// @match 007a6a80 29 ??_Gd3dPASS_BASE@@ d3dPASS_BASE::`scalar deleting destructor'
d3dPASS_BASE::~d3dPASS_BASE()
{
}

// @match 007a60c0 6 ?GetName@d3dPASS_BASE@@ d3dPASS_BASE::GetName
const char *d3dPASS_BASE::GetName() { return "base"; }

// @match 007a5480 213 ?AddBaseDefines@@ AddBaseDefines
void AddBaseDefines(vidDEFINE_SET *s)
{
    s->Add(VIDDEF_SDR_BASE_RGB_SRC_TEX, "SDR_BASE_RGB_SRC_TEX", VIDDEF_VS_PS);
    s->Add(VIDDEF_SDR_BASE_RGB_SRC_COLOR_CONST, "SDR_BASE_RGB_SRC_COLOR_CONST", VIDDEF_VS_PS);
    s->Add(VIDDEF_SDR_BASE_RGB_SRC_COLOR_VERTEX, "SDR_BASE_RGB_SRC_COLOR_VERTEX", VIDDEF_VS_PS);
    s->Add(VIDDEF_SDR_BASE_ALPHA_SRC_TEX, "SDR_BASE_ALPHA_SRC_TEX", VIDDEF_VS_PS);
    s->Add(VIDDEF_SDR_BASE_ALPHA_SRC_COLOR_CONST, "SDR_BASE_ALPHA_SRC_COLOR_CONST", VIDDEF_VS_PS);
    s->Add(VIDDEF_SDR_BASE_ALPHA_SRC_COLOR_VERTEX, "SDR_BASE_ALPHA_SRC_COLOR_VERTEX", VIDDEF_VS_PS);
    s->Add(VIDDEF_SDR_BASE_ALPHA_SRC_COMBINE_ADD, "SDR_BASE_ALPHA_SRC_COMBINE_ADD", VIDDEF_PS);
    s->Add(VIDDEF_SDR_BASE_INSTANCED_VERSION, "SDR_BASE_INSTANCED_VERSION", VIDDEF_VS_PS);
}

// @match 007a4ef0 17 ?Init@d3dPASS_BASE@@ d3dPASS_BASE::Init
void d3dPASS_BASE::Init()
{
    vidPASS::Init();
    AddBaseDefines(&defines);
}

// @match 007a5560 148 ?SetBaseColor@@ SetBaseColor
__declspec(noinline) void SetBaseColor(vidPASS_SURFACE *s)  // HINT: game keeps the helper out of line
{
    ColorF c;
    c.SetARGB(s->color);
    c.a *= 1.0f / 255.0f;
    c.r *= 1.0f / 255.0f;
    c.g *= 1.0f / 255.0f;
    c.b *= 1.0f / 255.0f;
    g_vidRenderer->SetVSConsts(1, &c.r, 1);
}

// @match 007a5600 90 ?BindBaseTexture@@ BindBaseTexture
__declspec(noinline) void BindBaseTexture(vidLAYER *layer)  // HINT: game keeps the helper out of line
{
    vidTEXTURE *tex = layer->texture;
    if (tex != 0 && g_vidRenderer->unk_270 == 0) {
        if (g_vidRenderer->unk_274 != 0)
            g_vidTextures->Bind(g_vidTextures->defaultTex2, 2, 0);
        else
            g_vidTextures->Bind(tex, 2, 0);
    } else {
        g_vidTextures->Bind(g_vidTextures->defaultTex, 2, 0);
    }
}

// @match 007a5230 39 ?vf13@d3dPASS_BASE@@ d3dPASS_BASE::vf13
__declspec(noinline) void SetBaseColor(vidPASS_SURFACE *s);     // HINT: game keeps the helper out of line
__declspec(noinline) void BindBaseTexture(vidLAYER *layer);    // HINT: game keeps the helper out of line

void d3dPASS_BASE::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    vidLAYER *layer = &s->layers->items[st->layer];
    SetBaseColor(s);
    BindBaseTexture(layer);
}

// @match 007a4f10 25 ?vf09@d3dPASS_BASE@@ d3dPASS_BASE::vf09
int d3dPASS_BASE::vf09(char type, const char *name)
{
    return type == 1 && name[0] == 0;
}

// @match 007a5400 6 ?vf15@d3dPASS_BASE@@ d3dPASS_BASE::vf15
int d3dPASS_BASE::vf15() { return 50; }

// @match 007a4fa0 7 ?vf20@d3dPASS_BASE@@ d3dPASS_BASE::vf20
void d3dPASS_BASE::vf20(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    vf12(m, s, st);
}

// @match 007a50f0 127 ?vf22@d3dPASS_BASE@@ d3dPASS_BASE::vf22
int d3dPASS_BASE::vf22(vidDEFINE_PROCESSOR *c, int a)
{
    vidDEFINE_MASK mask;
    mask.Reset();
    mask.Set(VIDDEF_SDR_BASE_RGB_SRC_COLOR_CONST);
    mask.Set(VIDDEF_SDR_BASE_ALPHA_SRC_COLOR_CONST);
    int ids[9] = {
        VIDDEF_SDR_COMMON_PP_ALPHA_KILL, VIDDEF_SDR_COMMON_PP_ALPHA_BLEND,
        VIDDEF_SDR_BASE_ALPHA_SRC_TEX, VIDDEF_SDR_BASE_ALPHA_SRC_COLOR_VERTEX,
        VIDDEF_SDR_BASE_ALPHA_SRC_COMBINE_ADD, VIDDEF_SDR_BASE_RGB_SRC_TEX,
        VIDDEF_SDR_BASE_RGB_SRC_COLOR_VERTEX, VIDDEF_SDR_COMMON_VP_SCREEN_SPACE,
        VIDDEF_SDR_COMMON_VERT_WCS
    };
    return CountPermutations(c, mask, a, 0, ids, 9);
}

// @match 007a5410 104 ?GetKeys@d3dPASS_BASE@@ d3dPASS_BASE::GetKeys
void d3dPASS_BASE::GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int)
{
    unsigned __int64 key = 1;
    if (mask.Has(VIDDEF_SDR_COMMON_VP_USE_SKIN))
        key = 0x80c00001;
    if (mask.bits[0] & (1 << VIDDEF_SDR_BASE_RGB_SRC_COLOR_VERTEX | 1 << VIDDEF_SDR_BASE_ALPHA_SRC_COLOR_VERTEX))
        key |= 8;
    if (mask.bits[0] & (1 << VIDDEF_SDR_BASE_RGB_SRC_TEX | 1 << VIDDEF_SDR_BASE_ALPHA_SRC_TEX))
        key |= 0x80;
    keys->Add(key);
    keys->Add(key | 0x200000000);
    keys->Add(0x89);
}

// @match 007a5170 181 ?vf21@d3dPASS_BASE@@ d3dPASS_BASE::vf21
int d3dPASS_BASE::vf21(vidDEFINE_PROCESSOR *c, vidDEFINE_MASK mask, int a, int flags)
{
    if (flags & 1) {
        mask.Clear(VIDDEF_SDR_COMMON_PP_ALPHA_BLEND);
        int n = c->Visit(mask, a, 0);
        mask.Set(VIDDEF_SDR_COMMON_PP_ALPHA_BLEND);
        return n + c->Visit(mask, a, 0);
    }
    return c->Visit(mask, a, 0);
}

// ---------------------------------------------------------------------------
// Harness.

vidRENDER_ITEM *volatile g_vidItem;
volatile char g_vidType;
const char *volatile g_vidName;
vidDEFINE_PROCESSOR *volatile g_vidCounter;
const int *volatile g_vidIds;
volatile int g_vidCount;
vidPASS_SURFACE *volatile g_vidSurface;
vidPASS_STATE *volatile g_vidState;
Mat4 *volatile g_vidMat;

static vidPASS *MakeBasePass()
{
    return new d3dPASS_BASE;
}

vidPASS *(*volatile g_makeBasePass)() = MakeBasePass;

// The game reaches CountPermutations from callers LTCG cannot see (standard convention,
// own and esp,-8 frame); taking its address does the same here.
int (__stdcall *volatile g_countPermutations)(vidDEFINE_PROCESSOR *, vidDEFINE_MASK, int, int, const int *, int) =
    &vidPASS::CountPermutations;

void LTCG_ROOTS_vid_pass_gl()
{
    vidPASS *p = g_makeBasePass();
    p->Init();
    vidPASS::passes[7] = p;
    p->vf13(0, g_vidSurface, g_vidState);       // slot 13 through the vtable
    g_vidMat->SetTranspose(*g_vidMat);          // the game transposes from many places
    vidPASS::Find(g_vidItem);
    vidPASS::FindIndex(g_vidType, g_vidName);
    vidDEFINE_MASK m;
    m.Reset();
    vidPASS::CountPermutations(g_vidCounter, m, g_vidCount, 1, g_vidIds, g_vidCount);
    vidPASS::DestroyAll();
}

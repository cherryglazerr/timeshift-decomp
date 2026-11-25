// The d3dPASS_* passes that derive directly from vidPASS (RTTI): d3dPASS_FOG,
// d3dPASS_DISTORTION, d3dPASS_IMAGE_FILTER, d3dPASS_ADVANCED_HDR and d3dPASS_CUSTOM.
// Built with LTCG, like vid_pass_gl.cpp: the module is /GL (deleting destructors free
// through 007f5290 with the pointer in eax; 007cea90 takes its index in esi). The
// constructors exist only inlined into the pass factory 007a6410 (not attempted).
// Slots that are not reconstructed are stubs in nogl/d3d_pass_stubs.cpp.
#include "../types/d3dPASS_FOG.h"
#include "../types/d3dPASS_DISTORTION.h"
#include "../types/d3dPASS_IMAGE_FILTER.h"
#include "../types/d3dPASS_ADVANCED_HDR.h"
#include "../types/d3dPASS_CUSTOM.h"
#include "../types/FOG_COMBO_ENUM_CALLBACK.h"
#include "../types/vidDEFINE_ID.h"
#include "../types/vidPASS_MATERIAL.h"
#include "../types/vidRENDERER.h"
#include "../types/vidTEXTURE_MGR.h"
#include "../types/ColorF.h"

extern vidRENDERER *g_vidRenderer;              // 010363ec
extern vidTEXTURE_MGR *g_vidTextures;           // 01033a7c

// ---------------------------------------------------------------------------
// d3dPASS_FOG ("fog", pass kind 8).

// @match 007a6aa0 29 ??_Gd3dPASS_FOG@@ d3dPASS_FOG::`scalar deleting destructor'
d3dPASS_FOG::~d3dPASS_FOG()
{
}

// @match 007a60d0 6 ?GetName@d3dPASS_FOG@@ d3dPASS_FOG::GetName
const char *d3dPASS_FOG::GetName() { return "fog"; }

// @match 007a60e0 25 ?vf09@d3dPASS_FOG@@ d3dPASS_FOG::vf09
int d3dPASS_FOG::vf09(char type, const char *name)
{
    return type == 1 && name[0] == 8;
}

// @match 007a5660 271 ?Init@d3dPASS_FOG@@ d3dPASS_FOG::Init
void d3dPASS_FOG::Init()
{
    vidPASS::Init();
    defines.Add(FOG_VIEW, "FOG_VIEW", VIDDEF_VS_PS);
    defines.Add(FOG_USE_TRANSP, "FOG_USE_TRANSP", VIDDEF_VS_PS);
    defines.Add(FOG_VIEW_OUTSIDE, "FOG_VIEW_OUTSIDE", VIDDEF_VS);
    defines.Add(FOG_VIEW_INSIDE, "FOG_VIEW_INSIDE", VIDDEF_VS);
    defines.Add(FOG_VIEW_CONVEX, "FOG_VIEW_CONVEX", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL0, "FOG_VIEW_PL0", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL1, "FOG_VIEW_PL1", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL2, "FOG_VIEW_PL2", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL3, "FOG_VIEW_PL3", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL4, "FOG_VIEW_PL4", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL5, "FOG_VIEW_PL5", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL6, "FOG_VIEW_PL6", VIDDEF_VS);
    defines.Add(FOG_VIEW_PL7, "FOG_VIEW_PL7", VIDDEF_VS);
}

// @match 007a5770 230 ?vf12@d3dPASS_FOG@@ d3dPASS_FOG::vf12
void d3dPASS_FOG::vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    vidPASS::vf12(m, s, st);
    st->layer = s->layers->Find(8, 0, 0);
    st->baseLayer = s->layers->Find(0, 0, 0);
    vidLAYER *layer = &s->layers->items[st->layer];
    vidLAYER *base = &s->layers->items[st->baseLayer];
    st->unk_00 = 2;
    if ((m->flags & 0x8000) && base->texture != 0 && (base->texture->unk_20 & 0x30))
        st->defines.Set(FOG_USE_TRANSP);
    if (layer != 0) {
        vidFOG_PARAMS *fog = layer->fog;
        st->defines.Set(FOG_VIEW);
        if (fog->convex)
            st->defines.Set(FOG_VIEW_CONVEX);
        if (fog->view == 0)
            st->defines.Set(FOG_VIEW_OUTSIDE);
        if (fog->view == 2) {
            st->defines.Set(FOG_VIEW_INSIDE);
            for (int i = 0; i < fog->numPlanes; i++)
                if (fog->planes[i].enabled)
                    st->defines.Set(FOG_VIEW_PL0 + i);
        }
    }
}

// @match 007a5a20 65 ?GetKey@d3dPASS_FOG@@ d3dPASS_FOG::GetKey
unsigned __int64 d3dPASS_FOG::GetKey(vidDEFINE_MASK mask)
{
    unsigned __int64 key = 1;
    if (mask.Has(VIDDEF_SDR_COMMON_VP_USE_SKIN))
        key = 0x80c00001;
    if (mask.Has(VIDDEF_SDR_COMMON_VP_USE_SKIN_COMPOUND))
        key |= 0x800000;
    if (mask.Has(FOG_USE_TRANSP))
        key |= 0x200000080;
    return key;
}

// @match 007a5870 179 ?Visit@FOG_COMBO_ENUM_CALLBACK@@ FOG_COMBO_ENUM_CALLBACK::Visit
int FOG_COMBO_ENUM_CALLBACK::Visit(vidDEFINE_MASK mask, int a, int b)
{
    int n = inner->Visit(mask, a, b);
    if (mask.Has(d3dPASS_FOG::FOG_VIEW_INSIDE)) {
        for (int i = d3dPASS_FOG::FOG_VIEW_PL0; i <= d3dPASS_FOG::FOG_VIEW_PL7; i++) {
            mask.Set(i);
            n += inner->Visit(mask, a, b);
        }
    }
    return n;
}

// @match 007a5930 29 ??_GFOG_COMBO_ENUM_CALLBACK@@ FOG_COMBO_ENUM_CALLBACK::`scalar deleting destructor'
// (generated from the inline virtual destructor)

// (parked) @match 007a5960 180 ?vf22@d3dPASS_FOG@@ d3dPASS_FOG::vf22
int d3dPASS_FOG::vf22(vidDEFINE_PROCESSOR *c, int a)
{
    int ids[8] = {
        VIDDEF_SDR_COMMON_VERT_WCS, VIDDEF_SDR_COMMON_VP_USE_SKIN,
        VIDDEF_SDR_COMMON_VP_USE_SKIN_COMPOUND, FOG_VIEW, FOG_VIEW_INSIDE,
        FOG_VIEW_OUTSIDE, FOG_VIEW_CONVEX, FOG_USE_TRANSP
    };
    FOG_COMBO_ENUM_CALLBACK cb(c);
    vidDEFINE_MASK mask;
    mask.Reset();
    CountPermutations(&cb, mask, a, 0, ids, 8);
    return 0;
}

// ---------------------------------------------------------------------------
// d3dPASS_DISTORTION ("distort", pass kind 16).

// @match 007a6b00 29 ??_Gd3dPASS_DISTORTION@@ d3dPASS_DISTORTION::`scalar deleting destructor'
d3dPASS_DISTORTION::~d3dPASS_DISTORTION()
{
}

// @match 007a62d0 6 ?GetName@d3dPASS_DISTORTION@@ d3dPASS_DISTORTION::GetName
const char *d3dPASS_DISTORTION::GetName() { return "distort"; }

// @match 007a62e0 25 ?vf09@d3dPASS_DISTORTION@@ d3dPASS_DISTORTION::vf09
int d3dPASS_DISTORTION::vf09(char type, const char *name)
{
    return type == 1 && name[0] == 16;
}

// @match 007ce1b0 103 ?Init@d3dPASS_DISTORTION@@ d3dPASS_DISTORTION::Init
void d3dPASS_DISTORTION::Init()
{
    vidPASS::Init();
    defines.Add(DISTORTION_PASS_FILL_DUDV, "DISTORTION_PASS_FILL_DUDV", VIDDEF_VS_PS);
    defines.Add(DISTORTION_PASS_DISTORT_FB, "DISTORTION_PASS_DISTORT_FB", VIDDEF_VS_PS);
    defines.Add(DISTORTION_SCALE_CONST_MUL_VC_ALPHA, "DISTORTION_SCALE_CONST_MUL_VC_ALPHA", VIDDEF_VS);
    defines.Add(DISTORTION_UNCOMPRESSED_NM, "DISTORTION_UNCOMPRESSED_NM", VIDDEF_PS);
}

// @match 007ce220 180 ?vf12@d3dPASS_DISTORTION@@ d3dPASS_DISTORTION::vf12
void d3dPASS_DISTORTION::vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    vidPASS::vf12(m, s, st);
    st->layer = s->layers->Find(16, 0, 0);
    st->baseLayer = s->layers->Find(0, 0, 0);
    vidLAYER *layer = &s->layers->items[st->layer];
    switch (layer->mode) {
    case 0:
        st->defines.Set(DISTORTION_PASS_FILL_DUDV);
        if (layer->texture->info->flags & 1)
            st->defines.Set(DISTORTION_UNCOMPRESSED_NM);
        st->unk_00 = 2;
        st->flags.Clear(0x31);
        st->flags.Set(8);
        break;
    case 1:
        st->defines.Set(DISTORTION_PASS_DISTORT_FB);
        st->unk_00 = 0;
        st->unk_01 = 0;
        st->flags.Clear(0x239);
        break;
    }
    switch (layer->unk_20) {
    case 1:
        if (m == 0 || m->desc->params->unk_1c != 0)
            st->defines.Set(DISTORTION_SCALE_CONST_MUL_VC_ALPHA);
        break;
    }
    st->flags.Clear(0xc0);
}

// @match 007ce620 162 ?vf22@d3dPASS_DISTORTION@@ d3dPASS_DISTORTION::vf22
int d3dPASS_DISTORTION::vf22(vidDEFINE_PROCESSOR *c, int a)
{
    int fillIds[5] = {
        DISTORTION_UNCOMPRESSED_NM, DISTORTION_SCALE_CONST_MUL_VC_ALPHA,
        VIDDEF_SDR_COMMON_VERT_WCS, VIDDEF_SDR_COMMON_VP_USE_SKIN,
        VIDDEF_SDR_COMMON_VP_USE_SKIN_COMPOUND
    };
    vidDEFINE_MASK fill;
    fill.Reset();
    fill.Set(DISTORTION_PASS_FILL_DUDV);
    int n = CountPermutations(c, fill, a, 0, fillIds, 5);
    int fbIds[1] = { VIDDEF_SDR_COMMON_VERT_WCS };
    vidDEFINE_MASK fb;
    fb.Reset();
    fb.Set(DISTORTION_PASS_DISTORT_FB);
    return n + CountPermutations(c, fb, a, 0, fbIds, 1);
}

// @match 007ce6d0 144 ?GetKeys@d3dPASS_DISTORTION@@ d3dPASS_DISTORTION::GetKeys
void d3dPASS_DISTORTION::GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int)
{
    if (mask.Has(DISTORTION_PASS_DISTORT_FB)) {
        keys->Add(0x89);
        return;
    }
    unsigned __int64 key = 0x81;
    if (mask.Has(DISTORTION_SCALE_CONST_MUL_VC_ALPHA))
        key = 0x89;
    if (mask.Has(VIDDEF_SDR_COMMON_VP_USE_SKIN))
        key |= 0x80c00000;
    if (mask.Has(VIDDEF_SDR_COMMON_VP_USE_SKIN_COMPOUND))
        key |= 0x800000;
    keys->Add(key);
    keys->Add(key | 0x200000000);
    keys->Add(key | 0x800a);
}

// ---------------------------------------------------------------------------
// d3dPASS_IMAGE_FILTER ("image_filter", pass kind 17).

// @match 007a6b20 29 ??_Gd3dPASS_IMAGE_FILTER@@ d3dPASS_IMAGE_FILTER::`scalar deleting destructor'
d3dPASS_IMAGE_FILTER::~d3dPASS_IMAGE_FILTER()
{
}

// @match 007a6300 6 ?GetName@d3dPASS_IMAGE_FILTER@@ d3dPASS_IMAGE_FILTER::GetName
const char *d3dPASS_IMAGE_FILTER::GetName() { return "image_filter"; }

// @match 007a6310 25 ?vf09@d3dPASS_IMAGE_FILTER@@ d3dPASS_IMAGE_FILTER::vf09
int d3dPASS_IMAGE_FILTER::vf09(char type, const char *name)
{
    return type == 1 && name[0] == 17;
}

// @match 007ce760 714 ?Init@d3dPASS_IMAGE_FILTER@@ d3dPASS_IMAGE_FILTER::Init
void d3dPASS_IMAGE_FILTER::Init()
{
    vidPASS::Init();
    defines.Add(FMV_PASS, "FMV_PASS", VIDDEF_VS_PS);
    defines.Add(FMV_TEXTURE, "FMV_TEXTURE", VIDDEF_VS_PS);
    defines.Add(TIMECONTROL_PASS, "TIMECONTROL_PASS", VIDDEF_VS_PS);
    defines.Add(TIMECONTROL_PREPASS, "TIMECONTROL_PREPASS", VIDDEF_VS_PS);
    defines.Add(TIMECONTROL_PASS_SLOW, "TIMECONTROL_PASS_SLOW", VIDDEF_VS_PS);
    defines.Add(TIMECONTROL_PASS_STOP, "TIMECONTROL_PASS_STOP", VIDDEF_VS_PS);
    defines.Add(TIMECONTROL_PASS_REVERSE, "TIMECONTROL_PASS_REVERSE", VIDDEF_VS_PS);
    defines.Add(DEATH_PASS_0, "DEATH_PASS_0", VIDDEF_VS_PS);
    defines.Add(DEATH_PASS_1, "DEATH_PASS_1", VIDDEF_VS_PS);
    defines.Add(DAMAGE_PASS_0, "DAMAGE_PASS_0", VIDDEF_VS_PS);
    defines.Add(DAMAGE_PASS_1, "DAMAGE_PASS_1", VIDDEF_VS_PS);
    defines.Add(SATURATION_PASS, "SATURATION_PASS", VIDDEF_VS_PS);
    defines.Add(RADIAL_BLUR_PASS, "RADIAL_BLUR_PASS", VIDDEF_VS_PS);
    defines.Add(PART_BLUR_PASS_0, "PART_BLUR_PASS_0", VIDDEF_VS_PS);
    defines.Add(PART_BLUR_PASS_1, "PART_BLUR_PASS_1", VIDDEF_VS_PS);
    defines.Add(PACK_DEPTH_TO_RGB, "PACK_DEPTH_TO_RGB", VIDDEF_VS_PS);
    defines.Add(MOTION_BLUR, "MOTION_BLUR", VIDDEF_VS_PS);
    defines.Add(DOF, "DOF", VIDDEF_VS_PS);
    defines.Add(DOF_CIN, "DOF_CIN", VIDDEF_VS_PS);
    defines.Add(DOF_DOWNSAMPLE, "DOF_DOWNSAMPLE", VIDDEF_VS_PS);
    defines.Add(DOF_BLUR_PASS_0, "DOF_BLUR_PASS_0", VIDDEF_VS_PS);
    defines.Add(DOF_BLUR_PASS_1, "DOF_BLUR_PASS_1", VIDDEF_VS_PS);
    defines.Add(PART_BLUR_EDGE, "PART_BLUR_EDGE", VIDDEF_VS_PS);
    defines.Add(PAIN_MP, "PAIN_MP", VIDDEF_VS_PS);
}

// @match 007cf5f0 126 ?GetKeys@d3dPASS_IMAGE_FILTER@@ d3dPASS_IMAGE_FILTER::GetKeys
void d3dPASS_IMAGE_FILTER::GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int)
{
    if (mask.Has(FMV_TEXTURE)) {
        keys->Add(0x80);
        keys->Add(0x200000080);
        keys->Add(0x88);
        keys->Add(0x808a);
        keys->Add(0xa00808a);
    } else {
        keys->Add(0x89);
    }
}

// ---------------------------------------------------------------------------
// d3dPASS_ADVANCED_HDR ("adv_hdr", pass kind 20).

// @match 007a6b40 29 ??_Gd3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::`scalar deleting destructor'
d3dPASS_ADVANCED_HDR::~d3dPASS_ADVANCED_HDR()
{
}

// @match 007a62b0 6 ?GetName@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::GetName
const char *d3dPASS_ADVANCED_HDR::GetName() { return "adv_hdr"; }

// @match 007a6290 25 ?vf09@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::vf09
int d3dPASS_ADVANCED_HDR::vf09(char type, const char *name)
{
    return type == 1 && name[0] == 20;
}

// @match 007cdb90 450 ?Init@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::Init
void d3dPASS_ADVANCED_HDR::Init()
{
    vidPASS::Init();
    defines.Add(AHDR_COPY, "AHDR_COPY", VIDDEF_VS_PS);
    defines.Add(AHDR_LUMINANCE, "AHDR_LUMINANCE", VIDDEF_VS_PS);
    defines.Add(AHDR_DOWNSAMPLE_256_64, "AHDR_DOWNSAMPLE_256_64", VIDDEF_VS_PS);
    defines.Add(AHDR_DOWNSAMPLE_64_16, "AHDR_DOWNSAMPLE_64_16", VIDDEF_VS_PS);
    defines.Add(AHDR_DOWNSAMPLE_16_4, "AHDR_DOWNSAMPLE_16_4", VIDDEF_VS_PS);
    defines.Add(AHDR_DOWNSAMPLE_4_1, "AHDR_DOWNSAMPLE_4_1", VIDDEF_VS_PS);
    defines.Add(AHDR_ADAPT, "AHDR_ADAPT", VIDDEF_VS_PS);
    defines.Add(AHDR_MAKE_BLOOM, "AHDR_MAKE_BLOOM", VIDDEF_VS_PS);
    defines.Add(AHDR_FINAL_PASS, "AHDR_FINAL_PASS", VIDDEF_VS_PS);
    defines.Add(AHDR_BLUR_H, "AHDR_BLUR_H", VIDDEF_VS_PS);
    defines.Add(AHDR_BLUR_V, "AHDR_BLUR_V", VIDDEF_VS_PS);
    defines.Add(AHDR_STREAK_0, "AHDR_STREAK_0", VIDDEF_VS_PS);
    defines.Add(AHDR_STREAK_1, "AHDR_STREAK_1", VIDDEF_VS_PS);
    defines.Add(AHDR_DEBUG, "AHDR_DEBUG", VIDDEF_VS_PS);
    defines.Add(AHDR_CHEAP_BLOOM, "AHDR_CHEAP_BLOOM", VIDDEF_VS_PS);
    defines.Add(AHDR_CHEAP_FINAL, "AHDR_CHEAP_FINAL", VIDDEF_VS_PS);
}

// @match 007cdd60 88 ?vf12@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::vf12
void d3dPASS_ADVANCED_HDR::vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    vidPASS::vf12(m, s, st);
    st->layer = s->layers->Find(20, 0, 0);
    st->defines.Set(s->layers->items[st->layer].mode);
    st->flags.Clear(0x2b9);
}

// @match 007a62c0 3 ?vf18@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::vf18
void d3dPASS_ADVANCED_HDR::vf18(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) {}

// @match 007ce110 133 ?vf22@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::vf22
int d3dPASS_ADVANCED_HDR::vf22(vidDEFINE_PROCESSOR *c, int a)
{
    int n = 0;
    for (int i = 0; i < AHDR_COUNT; i++) {
        vidDEFINE_MASK mask;
        mask.Reset();
        mask.Set(VIDDEF_SDR_COMMON_VERT_WCS);
        mask.Set(i);
        n += c->Visit(mask, a, 0);
    }
    return n;
}

// @match 007ce1a0 10 ?GetKey@d3dPASS_ADVANCED_HDR@@ d3dPASS_ADVANCED_HDR::GetKey
unsigned __int64 d3dPASS_ADVANCED_HDR::GetKey(vidDEFINE_MASK) { return 0x89; }

// ---------------------------------------------------------------------------
// d3dPASS_CUSTOM ("fill", pass kind 14).

// @match 007a6c20 29 ??_Gd3dPASS_CUSTOM@@ d3dPASS_CUSTOM::`scalar deleting destructor'
d3dPASS_CUSTOM::~d3dPASS_CUSTOM()
{
}

// @match 007a6240 6 ?GetName@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::GetName
const char *d3dPASS_CUSTOM::GetName() { return "fill"; }

// @match 007a6220 25 ?vf09@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::vf09
int d3dPASS_CUSTOM::vf09(char type, const char *name)
{
    return type == 1 && name[0] == 14;
}

// @match 007cd770 177 ?Init@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::Init
void d3dPASS_CUSTOM::Init()
{
    vidPASS::Init();
    defines.Add(FILL_COLOR, "FILL_COLOR", VIDDEF_VS_PS);
    defines.Add(FILL_DEPTH, "FILL_DEPTH", VIDDEF_VS_PS);
    defines.Add(DEPTH_DOWNSAMPLE, "DEPTH_DOWNSAMPLE", VIDDEF_VS_PS);
    defines.Add(MSAA_REMAP_COLOR, "MSAA_REMAP_COLOR", VIDDEF_VS_PS);
    defines.Add(MSAA_REMAP_DEPTH, "MSAA_REMAP_DEPTH", VIDDEF_VS_PS);
    defines.Add(PS3_GAMMA, "PS3_GAMMA", VIDDEF_VS_PS);
}

// @match 007cd830 148 ?vf12@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::vf12
void d3dPASS_CUSTOM::vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    st->layer = s->layers->Find(14, 0, 0);
    vidLAYER *layer = &s->layers->items[st->layer];
    vidPASS::vf12(m, s, st);
    st->flags.Clear(0xa0);
    for (int i = 0; i < FILL_DEFINE_COUNT; i++)
        if (layer->fillFlags & (1 << i))
            st->defines.Set(i);
}

// @match 007cd8d0 172 ?vf13@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::vf13
void d3dPASS_CUSTOM::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *s, vidPASS_STATE *st)
{
    vidLAYER *layer = &s->layers->items[st->layer];
    ColorF c;
    c.SetARGB(s->color);
    g_vidRenderer->SetVSConsts(0, &c.r, 1);
    g_vidRenderer->SetVSConsts(1, layer->fillColor, 1);
    if (layer->texture)
        g_vidTextures->Bind(layer->texture, 2, 0);
    if (layer->texture2)
        g_vidTextures->Bind(layer->texture2, 3, 0);
}

// @match 007cdb20 106 ?vf22@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::vf22
int d3dPASS_CUSTOM::vf22(vidDEFINE_PROCESSOR *c, int a)
{
    int ids[6] = {
        FILL_COLOR, FILL_DEPTH, DEPTH_DOWNSAMPLE, MSAA_REMAP_COLOR, MSAA_REMAP_DEPTH,
        PS3_GAMMA
    };
    vidDEFINE_MASK mask;
    mask.Reset();
    mask.Set(VIDDEF_SDR_COMMON_VP_SCREEN_SPACE);
    return CountPermutations(c, mask, a, 0, ids, 6);
}

// @match 007cdac0 84 ?GetKeys@d3dPASS_CUSTOM@@ d3dPASS_CUSTOM::GetKeys
void d3dPASS_CUSTOM::GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int)
{
    unsigned __int64 key = 0x81;
    if (mask.Has(VIDDEF_SDR_COMMON_VP_USE_SKIN))
        key = 0x80c00081;
    keys->Add(key);
    keys->Add(key | 8);
    keys->Add(key | 0x200000000);
}

// ---------------------------------------------------------------------------
// Harness.

vidDEFINE_PROCESSOR *volatile g_d3dProc;
vidSHADER_KEYS *volatile g_d3dKeys;
vidPASS_SURFACE *volatile g_d3dSurface;
vidPASS_STATE *volatile g_d3dState;
vidPASS_MATERIAL *volatile g_d3dMaterial;
volatile int g_d3dArg;

static vidPASS *MakeFogPass() { return new d3dPASS_FOG; }
static vidPASS *MakeDistortionPass() { return new d3dPASS_DISTORTION; }
static vidPASS *MakeImageFilterPass() { return new d3dPASS_IMAGE_FILTER; }
static vidPASS *MakeAdvancedHdrPass() { return new d3dPASS_ADVANCED_HDR; }
static vidPASS *MakeCustomPass() { return new d3dPASS_CUSTOM; }

vidPASS *(*volatile g_makeD3dPass[5])() = {
    MakeFogPass, MakeDistortionPass, MakeImageFilterPass, MakeAdvancedHdrPass, MakeCustomPass
};

void LTCG_ROOTS_d3d_pass_gl()
{
    for (int i = 0; i < 5; i++) {
        vidPASS *p = g_makeD3dPass[i]();
        p->Init();
        p->vf12(g_d3dMaterial, g_d3dSurface, g_d3dState);
        p->vf13(g_d3dMaterial, g_d3dSurface, g_d3dState);
        p->vf22(g_d3dProc, g_d3dArg);
        vidDEFINE_MASK m;
        m.Reset();
        p->GetKeys(g_d3dKeys, m, g_d3dArg);
        delete p;
    }
}

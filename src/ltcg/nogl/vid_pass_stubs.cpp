// Link stubs for src/ltcg/vid_pass_gl.cpp, compiled WITHOUT /GL (listed in
// src/ltcg/nogl.txt): vidPASS / d3dPASS_BASE slots not reconstructed yet, so that the
// vtables link. Not part of any comparison.
#include "../../types/d3dPASS_BASE.h"
#include "../../types/vidRENDERER.h"
#include "../../types/vidTEXTURE_MGR.h"
#include "../../types/ColorF.h"

volatile int g_vidStubSink;

// 007a5ec0 (not in data/status.csv; in the game it sits in the vidPASS module). Defined
// outside vid_pass_gl.cpp so that vidDEFINE_SET's constructor builds its array through
// the vector constructor iterator, as the game does.
vidDEFINE::vidDEFINE()
{
    name = 0;
    kind = 0;
}

int vidPASS::vf02(vidRENDER_ITEM *item, int component, vidODQ **out) { *out = 0; return item->flags + component; }
void vidPASS::vf12(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_vidStubSink = 12; }
void vidPASS::vf19(int a, int, int, int, int) { g_vidStubSink = a; }
void d3dPASS_BASE::vf12(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_vidStubSink = 112; }
void d3dPASS_BASE::vf18(vidPASS_MATERIAL *, vidPASS_SURFACE *s, vidPASS_STATE *) { g_vidStubSink = s->flags; }

// Other modules (stand-ins).
void ColorF::SetARGB(unsigned int argb) { r = (float)(argb & 0xff); }               // 005a5cc0
vidRENDERER *g_vidRenderer;                                                     // 010363ec
vidTEXTURE_MGR *g_vidTextures;                                                  // 01033a7c
extern const Mat4 g_mat4Identity = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } } };  // 00ec8188

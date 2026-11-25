// Link stubs for src/ltcg/d3d_pass_gl.cpp, compiled WITHOUT /GL (listed in
// src/ltcg/nogl.txt): d3dPASS_* slots not reconstructed yet, so that the vtables link,
// and vidLAYER_LIST::Find (0093cae0, another module). Not part of any comparison.
#include "../../types/d3dPASS_FOG.h"
#include "../../types/d3dPASS_DISTORTION.h"
#include "../../types/d3dPASS_IMAGE_FILTER.h"
#include "../../types/d3dPASS_ADVANCED_HDR.h"
#include "../../types/d3dPASS_CUSTOM.h"

volatile int g_d3dStubSink;

signed char vidLAYER_LIST::Find(char kind, int a, int b)
{
    return (signed char)(kind + a + b + (items != 0));
}

void d3dPASS_FOG::vf12(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 812; }
void d3dPASS_FOG::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 813; }
void d3dPASS_FOG::vf18(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 818; }
void d3dPASS_DISTORTION::vf12(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1612; }
void d3dPASS_DISTORTION::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1613; }
void d3dPASS_DISTORTION::vf18(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1618; }
void d3dPASS_IMAGE_FILTER::vf12(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1712; }
void d3dPASS_IMAGE_FILTER::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1713; }
void d3dPASS_IMAGE_FILTER::vf18(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1718; }
int d3dPASS_IMAGE_FILTER::vf22(vidDEFINE_PROCESSOR *, int a) { return a; }
void d3dPASS_ADVANCED_HDR::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 2013; }
void d3dPASS_CUSTOM::vf13(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1413; }
void d3dPASS_CUSTOM::vf18(vidPASS_MATERIAL *, vidPASS_SURFACE *, vidPASS_STATE *) { g_d3dStubSink = 1418; }


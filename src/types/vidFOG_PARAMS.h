#ifndef TYPES_VIDFOG_PARAMS_H
#define TYPES_VIDFOG_PARAMS_H
#include "vidFOG_PLANE.h"

// What a fog layer points at (vidLAYER +0x14, d3dPASS_FOG::vf12 007a5770). Name unknown.
struct vidFOG_PARAMS {
    int unk_00[11];                             // +0x00
    int convex;                                 // +0x2c: != 0 selects FOG_VIEW_CONVEX
    int unk_30[12];                             // +0x30
    vidFOG_PLANE *planes;                       // +0x60
    int numPlanes;                              // +0x64
    int unk_68;                                 // +0x68
    int view;                                   // +0x6c: 0 = FOG_VIEW_OUTSIDE, 2 = FOG_VIEW_INSIDE
};

#endif

#ifndef TYPES_VIDVERTEX_LAYOUT_H
#define TYPES_VIDVERTEX_LAYOUT_H
#include "vidSTREAM_TABLE.h"

// Vertex components present in a geometry (vidGEOMETRY +0x98); nonzero = present.
// Component order as vidPASS::vf02 (007a74a0) queries them.
struct vidVERTEX_LAYOUT {
    vidSTREAM_TABLE *streams;                   // +0x00
    int faceIdx;                                // +0x04
    int tex[5];                                 // +0x08
    int color[3];                               // +0x1c
    int vert;                                   // +0x28
    int norm;                                   // +0x2c
    int tangent[5];                             // +0x30
};

#endif

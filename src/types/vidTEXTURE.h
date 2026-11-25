#ifndef TYPES_VIDTEXTURE_H
#define TYPES_VIDTEXTURE_H

#include "vidTEXTURE_INFO.h"

// A texture handle bound through vidTEXTURE_MGR. Layout mostly unknown.
struct vidTEXTURE {
    int unk_00[5];                              // +0x00
    vidTEXTURE_INFO *info;                      // +0x14
    int unk_18[2];                              // +0x18
    unsigned char unk_20;                       // +0x20: d3dPASS_FOG::vf12 tests bits 0x30
};

#endif

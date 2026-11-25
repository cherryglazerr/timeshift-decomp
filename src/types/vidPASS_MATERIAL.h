#ifndef TYPES_VIDPASS_MATERIAL_H
#define TYPES_VIDPASS_MATERIAL_H
#include "vidMATERIAL_DESC.h"

// Argument 1 of vidPASS slots 12, 13, 18 and 20 (may be 0). Name unknown.
struct vidPASS_MATERIAL {
    int unk_00[7];                              // +0x00
    unsigned int flags;                         // +0x1c: bit 15 = transparent (d3dPASS_FOG::vf12)
    int unk_20[2];                              // +0x20
    vidMATERIAL_DESC *desc;                     // +0x28
};

#endif

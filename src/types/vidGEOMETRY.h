#ifndef TYPES_VIDGEOMETRY_H
#define TYPES_VIDGEOMETRY_H
#include "vidVERTEX_LAYOUT.h"

// Geometry of a vidRENDER_ITEM (+0x28). Name unknown.
struct vidGEOMETRY {
    int unk_00[38];                             // +0x00
    vidVERTEX_LAYOUT *layout;                   // +0x98
    int unk_9c[5];                              // +0x9c
    unsigned char unk_b0[2];                    // +0xb0
    unsigned char alpha;                        // +0xb2
};

#endif

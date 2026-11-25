#ifndef TYPES_VIDPASS_SURFACE_H
#define TYPES_VIDPASS_SURFACE_H
#include "vidLAYER_LIST.h"

// Argument 2 of vidPASS slots 12, 13, 18 and 20. Name unknown.
struct vidPASS_SURFACE {
    vidLAYER_LIST *layers;                      // +0x00
    int unk_04[3];                              // +0x04
    unsigned int flags;                         // +0x10
    unsigned int color;                         // +0x14: ARGB
};

#endif

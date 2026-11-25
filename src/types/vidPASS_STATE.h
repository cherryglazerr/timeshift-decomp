#ifndef TYPES_VIDPASS_STATE_H
#define TYPES_VIDPASS_STATE_H
#include "vidDEFINE_MASK.h"

// Argument 3 of vidPASS slots 12, 13, 18 and 20: the render state a pass fills in.
// Name unknown.
struct vidPASS_STATE {
    unsigned char unk_00[3];                    // +0x00
    signed char layer;                          // +0x03: index into vidPASS_SURFACE::layers
    int unk_04[2];                              // +0x04
    vidDEFINE_MASK defines;                     // +0x0c: the shader defines to compile with
    unsigned short flags;                       // +0x1c
};

#endif

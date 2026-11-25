#ifndef TYPES_VIDPASS_STATE_H
#define TYPES_VIDPASS_STATE_H
#include "vidDEFINE_MASK.h"
#include "vidPASS_FLAGS.h"

// Argument 3 of vidPASS slots 12, 13, 18 and 20: the render state a pass fills in.
// Name unknown.
struct vidPASS_STATE {
    unsigned char unk_00;                       // +0x00 (d3dPASS_DISTORTION::vf12 sets 2 or 0)
    unsigned char unk_01;                       // +0x01
    unsigned char unk_02;                       // +0x02
    signed char layer;                          // +0x03: index into vidPASS_SURFACE::layers
    signed char baseLayer;                      // +0x04: the layer of kind 0 (Find(0, 0, 0))
    unsigned char unk_05[3];                    // +0x05
    int unk_08;                                 // +0x08
    vidDEFINE_MASK defines;                     // +0x0c: the shader defines to compile with
    vidPASS_FLAGS flags;                        // +0x1c
};

#endif

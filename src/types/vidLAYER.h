#ifndef TYPES_VIDLAYER_H
#define TYPES_VIDLAYER_H
#include "vidTEXTURE.h"

// One layer (0x90 bytes) of a vidLAYER_LIST.
struct vidLAYER {
    int unk_00[2];                              // +0x00
    vidTEXTURE *texture;                        // +0x08
    int unk_0c[33];                             // +0x0c
};

#endif

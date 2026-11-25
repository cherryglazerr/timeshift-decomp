#ifndef TYPES_VIDLAYER_H
#define TYPES_VIDLAYER_H
#include "vidTEXTURE.h"

// One layer (0x90 bytes) of a vidLAYER_LIST.
struct vidLAYER {
    int unk_00[2];                              // +0x00
    vidTEXTURE *texture;                        // +0x08
    int unk_0c[2];                              // +0x0c
    signed char mode;                           // +0x14: a define id (adv_hdr) / filter (image_filter)
    unsigned char unk_15[3];                    // +0x15
    int unk_18[5];                              // +0x18
    unsigned char fillFlags;                    // +0x2c: d3dPASS_CUSTOM defines 0-5
    unsigned char unk_2d[3];                    // +0x2d
    int unk_30[24];                             // +0x30
};

#endif

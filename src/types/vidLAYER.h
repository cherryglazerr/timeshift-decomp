#ifndef TYPES_VIDLAYER_H
#define TYPES_VIDLAYER_H
#include "vidTEXTURE.h"
#include "vidFOG_PARAMS.h"

// One layer (0x90 bytes) of a vidLAYER_LIST.
struct vidLAYER {
    signed char kind;                           // +0x00: the pass kind (vidLAYER_LIST::Find / Remove)
    unsigned char unk_01[3];                    // +0x01
    int unk_04;                                 // +0x04
    vidTEXTURE *texture;                        // +0x08
    vidTEXTURE *texture2;                       // +0x0c (d3dPASS_CUSTOM::vf13 binds it to stage 3)
    int unk_10;                                 // +0x10
    // From +0x14 the layout depends on the pass kind of the layer.
    union {
        struct {
            signed char mode;                   // +0x14: a define id (adv_hdr) / filter (image_filter) / 0-1 (distort)
            unsigned char unk_15[3];            // +0x15
        };
        vidFOG_PARAMS *fog;                     // +0x14: d3dPASS_FOG layers
    };
    int unk_18;                                 // +0x18
    union {
        float fillColor[4];                     // +0x1c: d3dPASS_CUSTOM layers (pixel shader constant 1)
        struct {
            int unk_1c;                         // +0x1c
            signed char unk_20;                 // +0x20: d3dPASS_DISTORTION tests == 1
            unsigned char unk_21[3];            // +0x21
            int unk_24[2];                      // +0x24
        };
    };
    unsigned char fillFlags;                    // +0x2c: d3dPASS_CUSTOM defines 0-5
    unsigned char unk_2d[3];                    // +0x2d
    int unk_30[24];                             // +0x30
};

#endif

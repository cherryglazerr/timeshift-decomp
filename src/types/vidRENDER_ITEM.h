#ifndef TYPES_VIDRENDER_ITEM_H
#define TYPES_VIDRENDER_ITEM_H
#include "vidGEOMETRY.h"
#include "Mat4.h"
#include "Mat4.h"

// What a pass is asked about in vidPASS slots 1 and 2. Name unknown.
// flags bit 0: identity transform; bit 2: skin weights; bits 2-5: skin indices.
struct vidRENDER_ITEM {
    unsigned char flags;                        // +0x00
    unsigned char unk_01[3];                    // +0x01
    int unk_04[7];                              // +0x04
    Mat4 *matrix;                               // +0x20: 0 = use localMatrix
    int unk_24;                                 // +0x24
    vidGEOMETRY *geom;                          // +0x28
    int unk_2c[4];                              // +0x2c
    Mat4 localMatrix;                           // +0x3c
};

#endif

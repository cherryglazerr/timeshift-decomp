#ifndef TYPES_BOUNDSOWNER_H
#define TYPES_BOUNDSOWNER_H
#include "m3dBOX.h"

// An object holding an m3dBOX at +0x4c (constructor 00984ac0; not polymorphic). Placeholder name,
// class unknown.
struct BoundsOwner {
    int unk_00[7];                              // +0x00
    int unk_1c[4];                              // +0x1c
    int unk_2c[8];                              // +0x2c
    m3dBOX bounds;                              // +0x4c (min = max = g_baseDir after construction)
    short unk_6c;                               // +0x6c
    unsigned char unk_6e;                       // +0x6e unknown
    unsigned char unk_6f;                       // +0x6f unknown
    int unk_70[2];                              // +0x70 unknown
    int unk_78;                                 // +0x78
    int unk_7c;                                 // +0x7c
    short unk_80;                               // +0x80
    short unk_82[3];                            // +0x82 (0 after construction)
    short unk_88[3];                            // +0x88 (1 after construction)
    unsigned char unk_8e;                       // +0x8e
    unsigned char unk_8f;                       // +0x8f unknown
    BoundsOwner();                              // 00984ac0
};

#endif

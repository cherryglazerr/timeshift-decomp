#ifndef TYPES_EMITDESC_H
#define TYPES_EMITDESC_H
#include "Vec3.h"

// What Gen_00dbd03c's spawn slot (007f7c90) takes a particle's settings from. Placeholder name.
struct EmitDesc {
    int unk_00;                                 // +0x00
    unsigned char flags;                        // +0x04 (0x10: has a lifetime, 0x80: particle flag 0x20000)
    unsigned char unk_05;                       // +0x05
    unsigned char unk_06;                       // +0x06
    unsigned char unk_07;                       // +0x07
    int unk_08;                                 // +0x08
    int unk_0c;                                 // +0x0c
    float unk_10;                               // +0x10
    unsigned short unk_14;                      // +0x14
    unsigned short unk_16;                      // +0x16
    int unk_18[3];                              // +0x18
    Vec3 dir;                                   // +0x24
    int unk_30[6];                              // +0x30
    float life;                                 // +0x48
    int unk_4c;                                 // +0x4c
    int unk_50;                                 // +0x50
};

#endif

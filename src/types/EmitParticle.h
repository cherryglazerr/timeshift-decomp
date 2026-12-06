#ifndef TYPES_EMITPARTICLE_H
#define TYPES_EMITPARTICLE_H
#include "Vec3.h"
#include "SharedRef.h"

// The particle Gen_00dbd03c's slot 9 hands out and its spawn slot (007f7c90) fills.
// Placeholder name; members as far as 007f7c90 writes them.
struct EmitParticle {
    int unk_00;                                 // +0x00
    unsigned int flags;                         // +0x04
    Vec3 vel;                                   // +0x08
    int unk_14;                                 // +0x14
    float unk_18;                               // +0x18
    int unk_1c;                                 // +0x1c
    float unk_20;                               // +0x20
    int unk_24[20];                             // +0x24
    float unk_74;                               // +0x74
    Vec3 up;                                    // +0x78
    int unk_84;                                 // +0x84
    int unk_88;                                 // +0x88
    int unk_8c[2];                              // +0x8c
    int unk_94;                                 // +0x94
    int unk_98;                                 // +0x98
    int unk_9c;                                 // +0x9c
    int unk_a0;                                 // +0xa0
    float unk_a4;                               // +0xa4
    SharedRef name;                             // +0xa8
    float invLife;                              // +0xac (life / size base, or -1)
};

#endif

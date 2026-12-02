#ifndef TYPES_PROXENTRY_H
#define TYPES_PROXENTRY_H
#include "Vec3.h"

// An entry (160 bytes) of ProxWorld::entries: a position with a radius
// (Gen_00dad958::vf11 tests an object against it). Placeholder name.
struct ProxEntry {
    int unk_00[17];                             // +0x00 unknown
    Vec3 pos;                                   // +0x44
    int unk_50[6];                              // +0x50 unknown
    float radius;                               // +0x68
    int unk_6c[13];                             // +0x6c unknown
};

#endif

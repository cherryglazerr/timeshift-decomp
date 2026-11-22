#ifndef TYPES_RINGENTRY_H
#define TYPES_RINGENTRY_H
#include "Vec3.h"


// 0x40 bytes (0055a090).
struct RingEntry {
    int unk_00[8];
    Vec3 v;                                     // +0x20
    int unk_2c[5];
};

#endif

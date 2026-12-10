#ifndef TYPES_FIVEPLUS48_H
#define TYPES_FIVEPLUS48_H
#include "Vec3.h"

// Five floats and four vectors, with an explicit assignment (00928cf0: the floats through
// x87, the vectors as dwords; called from 009293e0). Placeholder name.
struct FivePlus48 {
    float f[5];                                 // +0x00
    Vec3 v0;                                    // +0x14
    Vec3 v1;                                    // +0x20
    Vec3 v2;                                    // +0x2c
    Vec3 v3;                                    // +0x38
    FivePlus48 &operator=(const FivePlus48 &o); // 00928cf0
};

#endif

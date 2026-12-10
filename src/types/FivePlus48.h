#ifndef TYPES_FIVEPLUS48_H
#define TYPES_FIVEPLUS48_H
#include "Vec2.h"

// Five floats and 48 bytes of 8-byte pairs, with an explicit assignment (00928cf0: the floats
// through x87, the pairs as dword moves; called from 009293e0). The rest is six Vec2: as one
// struct cl copies it with rep movsd, as four Vec3 / three Vec4 it rebases the source pointer;
// six 8-byte members give the game's 12 dword moves. Placeholder name.
struct FivePlus48 {
    float f[5];                                 // +0x00
    Vec2 v[6];                                  // +0x14
    FivePlus48 &operator=(const FivePlus48 &o); // 00928cf0
};

#endif

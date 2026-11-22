#ifndef TYPES_SEGPAIR_H
#define TYPES_SEGPAIR_H
#include "Vec3.h"


// Two points (24 bytes), copied member by member.
struct SegPair {
    Vec3 a;                                     // +0x00
    Vec3 b;                                     // +0x0c
};

#endif

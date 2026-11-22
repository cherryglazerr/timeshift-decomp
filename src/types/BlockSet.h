#ifndef TYPES_BLOCKSET_H
#define TYPES_BLOCKSET_H
#include "Block28.h"
#include "Vec3.h"


// 00689de0
struct BlockSet {
    Block28 blocks[3];                          // +0x00
    Vec3 pos[3];                                // +0x54
    float t0, t1;                               // +0x78
    void Reset();
};

#endif
